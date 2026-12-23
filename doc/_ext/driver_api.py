"""Generate the driver API reference from Doxygen comments in the SDK tree.

The extension stages automatically generated RST pages for the Sphinx manual
(HTML/LaTeX) and also provides a small CLI to render the same API data to a
standalone PDF file using fpdf2.

Sources scanned (default SoC ``t0_core0``):

* ``SoC/<soc>/Common/Include/t0_*.h``
  documented structs/enums, macros and function prototypes
* ``SoC/<soc>/Common/Source/Drivers/*.c``
  documented function definitions
"""

from __future__ import annotations

import argparse
import re
import shutil
from dataclasses import dataclass, field
from pathlib import Path
from typing import Dict, Iterable, List, NamedTuple, Optional, Tuple

from sphinx.application import Sphinx


# GitHub repository used to build clickable source/header links in the RST
# pages. Overridden by the Sphinx config values driver_api_github_repo and
# driver_api_github_branch (see doc/source/conf.py).
GITHUB_REPO_URL = "https://github.com/Nuclei-Software/nuclei-t0-sdk"
GITHUB_BRANCH = "main"


# ---------------------------------------------------------------------------
# Doxygen comment parsing
# ---------------------------------------------------------------------------

_TAG_RE = re.compile(r"^@(\w+)\b\s*(.*)$")
_DOC_BLOCK_RE = re.compile(r"/\*(?:\*|!)(?!<)[\s\S]*?\*/")


# One documented parameter: ``(name, description, options)``.
# ``options`` holds ``@arg`` entries of a Doxygen ``@param``. Each entry is a
# single-line (text, description) pair, e.g.
#   @param  sel Choose sensor
#     @arg MODE_A: sensor A
#     @arg MODE_B: sensor B
ParamInfo = NamedTuple("ParamInfo", [("name", str), ("desc", str),
                                     ("options", List[Tuple[str, str]])])
# One @retval entry: (value, description).
RetvalInfo = Tuple[str, str]
# ``(value, description)`` item of the bulleted lists shown for ``@arg``.
ArgItem = Tuple[str, str]


def _split_arg_entry(text: str) -> ArgItem:
    """Split a Doxygen @arg body into a (value, description) pair."""
    m = re.match(r"^(\S+?)\s*:\s*(.*)$", text)
    if m:
        return m.group(1), m.group(2).strip()
    parts = text.split(None, 1)
    if len(parts) == 2:
        return parts[0], parts[1].strip()
    return text.strip(), ""


@dataclass
class DocInfo:
    brief: str = ""
    details: str = ""
    params: List[ParamInfo] = field(default_factory=list)
    returns: str = ""
    retvals: List[Tuple[str, str]] = field(default_factory=list)
    notes: List[str] = field(default_factory=list)


def _clean_text(text: str) -> str:
    text = text.replace("\ufeff", "")
    text = re.sub(r"@(?:ref|p|c|b|e)\s+", "", text)
    text = re.sub(r"\s+", " ", text)
    return text.strip()


def _parse_doc_block(block: str) -> DocInfo:
    body = block[3:-2]
    lines = body.splitlines()
    info = DocInfo()

    brief_parts: List[str] = []
    detail_parts: List[str] = []
    return_parts: List[str] = []
    notes_parts: List[List[str]] = []
    params_out: List[List[object]] = []   # [name, desc_parts, options]
    current_kind = "details"
    active_param = False
    active_option = False

    for raw_line in lines:
        line = raw_line.strip()
        if line.startswith("*"):
            line = line[1:].strip()
        if not line:
            continue
        if line.startswith("@"):
            m = _TAG_RE.match(line)
            if not m:
                if current_kind == "brief":
                    brief_parts.append(line)
                elif current_kind == "param" and active_param:
                    params_out[-1].append(line)
                elif current_kind == "return":
                    return_parts.append(line)
                elif current_kind == "note":
                    notes_parts[-1].append(line)
                else:
                    detail_parts.append(line)
                continue
            tag = m.group(1).lower()
            rest = m.group(2).strip()
            if tag == "brief":
                current_kind = "brief"
                active_param = False
                if rest:
                    brief_parts.append(rest)
            elif tag in ("param", "parame"):
                if rest.startswith("["):
                    rest = re.sub(r"^\[[^\]]*\]\s*", "", rest)
                pm = re.match(r"^(\w+)\s*(.*)$", rest)
                if pm:
                    name, desc = pm.group(1), pm.group(2).strip()
                else:
                    parts = rest.split()
                    name = parts[0] if parts else ""
                    desc = rest[len(name):].strip()
                if desc.startswith(":"):
                    desc = desc[1:].strip()
                params_out.append([name, desc, []])
                current_kind = "param"
                active_param = True
                active_option = False
            elif tag == "arg":
                if current_kind == "param" and params_out:
                    if rest:
                        params_out[-1][2].append(_split_arg_entry(rest))
                        active_option = True
                elif current_kind == "note" and notes_parts:
                    notes_parts[-1].append(rest)
                elif current_kind == "return":
                    return_parts.append(rest)
                elif current_kind != "param":
                    detail_parts.append(rest)
            elif tag == "return":
                current_kind = "return"
                active_param = False
                if rest:
                    return_parts.append(rest)
            elif tag == "retval":
                rm = re.match(r"^(\S+)\s*(.*)$", rest)
                if rm:
                    val, desc = rm.group(1), rm.group(2).strip()
                else:
                    val, desc = rest, ""
                info.retvals.append((val, desc))
                current_kind = "retval"
                active_param = False
            elif tag == "note":
                notes_parts.append([rest] if rest else [])
                current_kind = "note"
                active_param = False
            elif tag in ("file", "defgroup", "addtogroup", "ingroup", "fn", "var"):
                current_kind = "ignore"
                active_param = False
            else:
                current_kind = "details"
                active_param = False
                if rest:
                    detail_parts.append(rest)
        else:
            if current_kind == "ignore":
                continue
            if current_kind == "brief":
                brief_parts.append(line)
            elif current_kind == "param" and active_param and params_out:
                if active_option and params_out[-1][2]:
                    opt = params_out[-1][2][-1]
                    params_out[-1][2][-1] = (opt[0], _join_lines([opt[1], line]))
                else:
                    params_out[-1][1] = _join_lines([params_out[-1][1], line])
            elif current_kind == "return":
                return_parts.append(line)
            elif current_kind == "retval" and info.retvals:
                info.retvals[-1] = (info.retvals[-1][0], _join_lines([info.retvals[-1][1], line]))
            elif current_kind == "note" and notes_parts:
                notes_parts[-1].append(line)
            else:
                detail_parts.append(line)

    info.params = [
        ParamInfo(n, _clean_text(d), [(_clean_text(v), _clean_text(desc))
                                      for v, desc in opts])
        for n, d, opts in params_out
    ]
    info.brief = _clean_text(_join_lines(brief_parts))
    info.details = _clean_text(_join_lines(detail_parts))
    info.returns = _clean_text(_join_lines(return_parts))
    info.retvals = [(v, _clean_text(d)) for v, d in info.retvals]
    info.notes = [_clean_text(_join_lines(n)) for n in notes_parts if _clean_text(_join_lines(n))]
    if not info.brief and info.details:
        info.brief, info.details = info.details, ""
    return info


def _join_lines(parts: Iterable[str]) -> str:
    parts = [p.strip() for p in parts if p and p.strip()]
    if not parts:
        return ""
    out = parts[0]
    for part in parts[1:]:
        if out.endswith("-"):
            out += part
        else:
            out += " " + part
    return out


# ---------------------------------------------------------------------------
# C source/header scanning helpers
# ---------------------------------------------------------------------------

def _mask_code(text: str, strip_preproc: bool = True) -> str:
    """Return a same-length copy of *text* with comments/strings/preprocessor
    lines blanked out (newlines preserved)."""
    chars = list(text)
    n = len(text)
    i = 0

    def blank(start: int, end: int) -> None:
        for k in range(start, end):
            if chars[k] != "\n":
                chars[k] = " "

    line_start = 0
    while i < n:
        c = text[i]
        if c == "\n":
            line_start = i + 1
            i += 1
            continue
        if text.startswith("//", i):
            j = text.find("\n", i)
            if j < 0:
                j = n
            blank(i, j)
            i = j
            continue
        if text.startswith("/*", i):
            j = text.find("*/", i + 2)
            j = n if j < 0 else j + 2
            blank(i, j)
            i = j
            continue
        if c in ("'", '"'):
            quote = c
            j = i + 1
            while j < n:
                if text[j] == "\\":
                    j += 2
                    continue
                if text[j] == quote:
                    j += 1
                    break
                j += 1
            blank(i, j)
            i = j
            continue
        if strip_preproc and c == "#" and not text[line_start:i].strip():
            j = i
            while j < n:
                e = text.find("\n", j)
                if e < 0:
                    e = n
                    break
                k = e - 1
                while k >= j and text[k] == "\r":
                    k -= 1
                if k >= j and text[k] == "\\":
                    j = e + 1
                    continue
                j = e
                break
            blank(i, j)
            i = j
            line_start = j + 1 if j < n else j
            continue
        i += 1
    return "".join(chars)


@dataclass
class FunctionInfo:
    name: str
    ret: str
    params: str
    static: bool
    doc: Optional[DocInfo]
    source: str = ""


@dataclass
class MemberInfo:
    name: str
    type: str
    desc: str
    value: str = ""


@dataclass
class TypeInfo:
    kind: str
    name: str
    doc: Optional[DocInfo]
    members: List[MemberInfo]


@dataclass
class MacroInfo:
    name: str
    params: str
    doc: Optional[DocInfo]


@dataclass
class ModuleInfo:
    name: str
    source: str
    headers: List[str] = field(default_factory=list)
    functions: List[FunctionInfo] = field(default_factory=list)
    types: List[TypeInfo] = field(default_factory=list)
    macros: List[MacroInfo] = field(default_factory=list)


def _doc_blocks(text: str) -> List[Tuple[int, int, str]]:
    return [(m.start(), m.end(), m.group(0)) for m in _DOC_BLOCK_RE.finditer(text)]


def _gap_has_only_comments_and_preproc(gap: str) -> bool:
    # Remove non-doc block comments, line comments, preprocessor directives.
    gap = re.sub(r"/\*(?!/).*?\*/", " ", gap, flags=re.S)
    gap = re.sub(r"//[^\n]*", " ", gap)
    lines = gap.splitlines()
    cleaned = []
    in_cont = False
    for line in lines:
        s = line.strip()
        if in_cont:
            in_cont = line.rstrip().endswith("\\")
            continue
        if s.startswith("#"):
            in_cont = line.rstrip().endswith("\\")
            continue
        cleaned.append(line)
    return not "".join(cleaned).strip()


def _find_preceding_doc(text: str, pos: int, blocks: List[Tuple[int, int, str]]) -> Optional[DocInfo]:
    candidate = None
    for start, end, block in blocks:
        if end <= pos:
            candidate = (start, end, block)
        else:
            break
    if candidate is None:
        return None
    start, end, block = candidate
    if "@file" in block:
        return None
    if not _gap_has_only_comments_and_preproc(text[end:pos]):
        return None
    return _parse_doc_block(block)


def _strip_function_qualifiers(text: str) -> Tuple[str, bool]:
    # Remove compiler attributes
    text = re.sub(r"__attribute__\s*\(\([\s\S]*?\)\)", " ", text)
    tokens = text.split()
    is_static = False
    kept = []
    qualifiers = {
        "static", "inline", "__inline", "__inline__", "extern",
        "__STATIC_INLINE", "__STATIC_FORCEINLINE", "__STATIC_ALWAYS_INLINE",
        "__WEAK", "WEAK", "__weak", "__NO_RETURN", "__USED",
    }
    for tok in tokens:
        if tok in qualifiers:
            if tok == "static":
                is_static = True
            continue
        kept.append(tok)
    return " ".join(kept), is_static


_FUNC_KEYWORDS = {
    "if", "for", "while", "switch", "return", "sizeof", "void", "int", "char",
    "short", "long", "float", "double", "unsigned", "signed", "struct",
    "union", "enum", "typedef", "const", "volatile",
}


def _parse_function_header(segment: str) -> Optional[Tuple[str, str, str, bool]]:
    """Parse a function declaration/definition header.

    *segment* is comment-stripped/preprocessed-masked text. Returns
    ``(return_type, name, params, is_static)`` or ``None``.
    """
    s = " ".join(segment.split())
    if not s or not s.endswith(")"):
        return None
    if s.startswith("typedef"):
        return None
    # reject compound/initializer fragments such as
    # `struct xxx { ... } __attribute__((packed));`
    if "{" in s or "}" in s:
        return None
    # Find matching paranthesis of the parameter list
    # First '(' not inside brackets
    open_idx = -1
    depth_sq = 0
    for idx, ch in enumerate(s):
        if ch == "[":
            depth_sq += 1
        elif ch == "]":
            depth_sq = max(0, depth_sq - 1)
        elif ch == "(" and depth_sq == 0:
            open_idx = idx
            break
    if open_idx < 0:
        return None
    depth = 0
    close_idx = -1
    for idx in range(open_idx, len(s)):
        if s[idx] == "(":
            depth += 1
        elif s[idx] == ")":
            depth -= 1
            if depth == 0:
                close_idx = idx
                break
    if close_idx < 0:
        return None
    if s[close_idx + 1:].strip():
        return None
    prefix = s[:open_idx].strip()
    params = s[open_idx + 1:close_idx].strip()
    nm = re.search(r"([A-Za-z_]\w*)$", prefix)
    if not nm:
        return None
    name = nm.group(1)
    if name in _FUNC_KEYWORDS or name.startswith("__"):
        return None
    ret = prefix[:nm.start()].strip()
    if not ret:
        return None
    # reject function pointer variables like `void (*name)(...)`
    if "(*" in prefix or "(*" in params:
        # function pointers may legitimately appear as parameter types; only
        # reject when the function name itself follows '(*'
        if re.search(r"\(\s*\*", prefix):
            return None
    if "=" in s[:open_idx]:
        return None
    ret_clean, is_static = _strip_function_qualifiers(ret)
    ret_clean = " ".join(ret_clean.split())
    if not ret_clean:
        return None
    # normalise spacing in pointer stars: 'char * foo' -> 'char *foo'
    ret_clean = re.sub(r"\s+\*", " *", ret_clean)
    params = _clean_signature_params(params)
    return ret_clean, name, params, is_static


def _clean_signature_params(params: str) -> str:
    p = " ".join(params.split())
    # put space after comma, no space before comma
    p = re.sub(r"\s*,\s*", ", ", p)
    p = re.sub(r"\s+\*", " *", p)
    p = re.sub(r"\*\s+", "*", p)
    return p.strip()


def _top_level_statements(raw: str, masked: str) -> List[Tuple[str, int, int, str]]:
    """Split *raw* into top-level statements/functions.

    Returns list of ``(kind, start, end, text)`` where kind is ``func`` or
    ``decl``; ``text`` is comment-stripped normalised text.
    """
    n = len(raw)
    out: List[Tuple[str, int, int, str]] = []
    i = 0
    stmt_start = 0
    while i < n:
        c = masked[i]
        if c == ";":
            seg = masked[stmt_start:i]
            out.append(("decl", stmt_start, i + 1, seg))
            i += 1
            stmt_start = i
            continue
        if c == "{":
            seg = masked[stmt_start:i]
            seg_compact = " ".join(seg.split())
            # transparent extern "C" { block (string literal already blanked)
            if re.fullmatch(r"extern\s*", seg_compact):
                i += 1
                stmt_start = i
                continue
            # find matching closing brace
            depth = 0
            j = i
            while j < n:
                if masked[j] == "{":
                    depth += 1
                elif masked[j] == "}":
                    depth -= 1
                    if depth == 0:
                        break
                j += 1
            close = j if j < n else n - 1
            if "=" not in seg and "(" in seg_safe(seg):
                func = _parse_function_header(seg)
                if func is not None:
                    out.append(("func", stmt_start, close + 1, seg))
                    i = close + 1
                    stmt_start = i
                    continue
            # skip block body (typedef/struct or initializer); the trailing ';'
            # will complete the statement
            i = close + 1
            continue
        if c == "}":
            # closing brace of a transparent extern "C" block
            i += 1
            stmt_start = i
            continue
        i += 1
    return out


def seg_safe(seg: str) -> str:
    return seg


def _parse_declarations(raw: str) -> Tuple[List[Tuple[FunctionInfo, int]], List[Tuple[TypeInfo, int]], List[Tuple[str, int]]]:
    raw = raw.replace("\ufeff", " ")
    masked = _mask_code(raw, strip_preproc=True)
    blocks = _doc_blocks(raw)
    functions: List[Tuple[FunctionInfo, int]] = []
    types: List[Tuple[TypeInfo, int]] = []
    proto_starts: List[Tuple[str, int]] = []

    for kind, start, end, seg in _top_level_statements(raw, masked):
        # first non-whitespace/comment position in raw segment
        sub = masked[start:end]
        first_rel = next((idx for idx, ch in enumerate(sub) if not ch.isspace()), 0)
        decl_pos = start + first_rel
        if kind == "func":
            parsed = _parse_function_header(seg)
            if parsed is None:
                continue
            ret, name, params, is_static = parsed
            doc = _find_preceding_doc(raw, decl_pos, blocks)
            functions.append((FunctionInfo(name, ret, params, is_static, doc, source="c"), decl_pos))
            continue

        # declaration statement: could be a prototype or a typedef
        s = " ".join(seg.split())
        if not s:
            continue
        if s.startswith("typedef"):
            tinfo = _parse_typedef_statement(raw, masked, start, end)
            if tinfo is not None:
                doc = _find_preceding_doc(raw, decl_pos, blocks)
                tinfo.doc = doc
                if doc is not None:
                    types.append((tinfo, decl_pos))
            continue
        # Function prototype?
        if "(" in s:
            proto = _parse_prototype(seg)
            if proto is not None:
                ret, name, params, is_static = proto
                doc = _find_preceding_doc(raw, decl_pos, blocks)
                functions.append((FunctionInfo(name, ret, params, is_static, doc, source="h"), decl_pos))
                proto_starts.append((name, decl_pos))

    return functions, types, proto_starts


def _parse_prototype(segment: str) -> Optional[Tuple[str, str, str, bool]]:
    s = " ".join(segment.split()).rstrip(";").strip()
    if not s or "(" not in s:
        return None
    if s.startswith("typedef"):
        return None
    if "=" in s.split("(", 1)[0]:
        return None
    return _parse_function_header(s)


def _split_body_statements(raw_body: str, masked_body: str, sep: str) -> List[Tuple[int, int]]:
    spans: List[Tuple[int, int]] = []
    depth_paren = 0
    depth_bracket = 0
    start = 0
    for idx, ch in enumerate(masked_body):
        if ch == "(":
            depth_paren += 1
        elif ch == ")":
            depth_paren = max(0, depth_paren - 1)
        elif ch == "[":
            depth_bracket += 1
        elif ch == "]":
            depth_bracket = max(0, depth_bracket - 1)
        elif ch == sep and depth_paren == 0 and depth_bracket == 0:
            spans.append((start, idx))
            start = idx + 1
    spans.append((start, len(raw_body)))
    return spans


def _extract_comment_spans(text: str) -> List[Tuple[int, int, str]]:
    return [(m.start(), m.end(), m.group(0)) for m in re.finditer(r"/\*[\s\S]*?\*/|//[^\n]*", text)]


def _comment_text(comment: str) -> str:
    if comment.startswith("/*!<") or comment.startswith("/**<"):
        body = comment[4:-2]
        return _clean_text(body)
    if comment.startswith("/**") or comment.startswith("/*!"):
        info = _parse_doc_block(comment)
        return _join_lines([info.brief, info.details])
    if comment.startswith("/*"):
        body = comment[2:-2]
    elif comment.startswith("//"):
        body = comment[2:]
    else:
        body = comment
    body = re.sub(r"^\s*\*+\s?", "", body, flags=re.M)
    return _clean_text(body)


def _parse_typedef_statement(raw: str, masked: str, start: int, end: int) -> Optional[TypeInfo]:
    segment = masked[start:end]
    open_brace = segment.find("{")
    if open_brace < 0:
        return None
    close_brace = segment.rfind("}")
    if close_brace < 0 or close_brace < open_brace:
        return None
    prefix = segment[:open_brace]
    if "struct" in prefix.split():
        kind = "struct"
    elif "enum" in prefix.split():
        kind = "enum"
    else:
        return None
    tail = segment[close_brace + 1:end].strip().strip(";").strip()
    tail = re.sub(r"__attribute__\s*\(\([\s\S]*?\)\)", " ", tail)
    tail = " ".join(tail.split())
    if not tail:
        return None
    name = tail.split()[-1]
    if not re.fullmatch(r"[A-Za-z_]\w*", name):
        return None
    body_start = start + open_brace + 1
    body_end = start + close_brace
    raw_body = raw[body_start:body_end]
    masked_no_comments = _mask_code(raw_body, strip_preproc=True)
    members: List[MemberInfo] = []
    comment_spans = _extract_comment_spans(raw_body)
    sep = ";" if kind == "struct" else ","
    spans = _split_body_statements(raw_body, masked_no_comments, sep)
    # Determine leading/trailing ownership of comments for each segment.
    seg_infos = []
    for a, b in spans:
        seg_masked = masked_no_comments[a:b]
        first_code = next((idx for idx, ch in enumerate(seg_masked) if not ch.isspace()), len(seg_masked))
        seg_infos.append((a, b, a + first_code))
    for idx, (a, b) in enumerate(spans):
        code_pos = seg_infos[idx][2]
        # comments before first code token in this segment belong to previous
        # member (they appear after the previous ';' or ',')
        leading_prev = []
        own_comments = []
        for ca, cb, ctext in comment_spans:
            if ca < a or ca >= b:
                continue
            if ca < code_pos and idx > 0:
                leading_prev.append((ca, cb, ctext))
            else:
                own_comments.append((ca, cb, ctext))
        if leading_prev and idx - 1 < len(members) and members:
            prev_desc = " ".join(_comment_text(raw_body[ca:cb]) for ca, cb, _ in leading_prev)
            prev_desc = _clean_text(prev_desc)
            if prev_desc:
                old = members[-1]
                members[-1] = MemberInfo(old.name, old.type,
                                         _join_lines([old.desc, prev_desc]),
                                         old.value)
        desc_parts = [_comment_text(raw_body[ca:cb]) for ca, cb, _ in own_comments]
        desc = _clean_text(" ".join(p for p in desc_parts if p))
        decl = masked_no_comments[a:b]
        decl = " ".join(decl.split())
        if not decl:
            continue
        if kind == "struct":
            decl = re.sub(r"__attribute__\s*\(\([\s\S]*?\)\)", " ", decl)
            decl = " ".join(decl.split())
            members.extend(_parse_struct_decl(decl, desc))
        else:
            if "=" in decl:
                nm, val = decl.split("=", 1)
            else:
                nm, val = decl, ""
            nm = nm.strip()
            val = " ".join(val.split())
            if not re.fullmatch(r"[A-Za-z_]\w*", nm):
                continue
            members.append(MemberInfo(nm, "", desc, val))
    # Trailing comment of the last member (after the final ';'/',' up to close brace)
    if spans:
        last_b = spans[-1][1]
        tail_comments = [(ca, cb, ctext) for ca, cb, ctext in comment_spans if ca >= last_b]
        # also comments inside the last segment after its code were already handled
        # only append trailing tail comments if not already captured
        if tail_comments and members:
            tail_desc = _clean_text(" ".join(_comment_text(raw_body[ca:cb]) for ca, cb, _ in tail_comments))
            if tail_desc and tail_desc not in members[-1].desc:
                old = members[-1]
                members[-1] = MemberInfo(old.name, old.type,
                                         _join_lines([old.desc, tail_desc]), old.value)
    return TypeInfo(kind, name, None, members)


def _parse_struct_decl(decl: str, desc: str) -> List[MemberInfo]:
    # function pointer member: `ret (*name)(args)`
    fp = re.search(r"\(\s*\*\s*([A-Za-z_]\w*)\s*\)", decl)
    if fp:
        name = fp.group(1)
        typ = decl
        return [MemberInfo(name, typ, desc)]
    # split simple comma-separated declarators (not inside parens/brackets)
    parts: List[str] = []
    depth = 0
    cur = ""
    for ch in decl:
        if ch in "([":
            depth += 1
        elif ch in ")]":
            depth = max(0, depth - 1)
        if ch == "," and depth == 0:
            parts.append(cur)
            cur = ""
        else:
            cur += ch
    parts.append(cur)
    first = parts[0].strip()
    m = re.match(r"^(.+?)\b([A-Za-z_]\w*)(\s*\[[^\]]*\])?\s*(:.*)?$", first)
    if not m:
        return [MemberInfo(first.split()[-1] if first.split() else "", first, desc)]
    typ = " ".join(m.group(1).split())
    name = m.group(2)
    suffix = (m.group(3) or "")
    bitfield = (m.group(4) or "").strip()
    if bitfield:
        typ = f"{typ} {bitfield}"
    out = [MemberInfo(name + suffix, typ, desc)]
    for extra in parts[1:]:
        e = extra.strip()
        if not e:
            continue
        em = re.match(r"^([A-Za-z_]\w*)(\s*\[[^\]]*\])?\s*(:.*)?$", e)
        if em:
            out.append(MemberInfo(em.group(1) + (em.group(2) or ""), typ, desc))
    return out


# ---------------------------------------------------------------------------
# Building the model
# ---------------------------------------------------------------------------

def _collect_macros(header_path: Path, header_text: str) -> List[MacroInfo]:
    macros: List[MacroInfo] = []
    define_pattern = re.compile(r"\s*#\s*define\s+([A-Za-z_]\w*)(\([^)]*\))?")
    for start, end, block in _doc_blocks(header_text):
        m = define_pattern.match(header_text, end)
        if not m:
            continue
        name, params = m.group(1), m.group(2) or ""
        if name.startswith("IS_") or name.startswith("__") or name == "assert_param":
            continue
        if "@file" in block:
            continue
        doc = _parse_doc_block(block)
        if not doc.brief and not doc.details:
            continue
        macros.append(MacroInfo(name, params, doc))
    return macros


def _header_stem(path: Path) -> str:
    return path.stem


def _find_driver_for_header(header_protos: List[Tuple[FunctionInfo, int]], drivers: Dict[str, str]) -> Optional[str]:
    names = [f.name for f, _ in header_protos if not f.static and not f.name.startswith("__")]
    if not names:
        return None
    for mod, c_text in drivers.items():
        for name in names:
            if re.search(r"\b" + re.escape(name) + r"\s*\(", c_text):
                return mod
    return None


def collect_api_modules(sdk_base: Path, soc: str = "t0_core0") -> List[ModuleInfo]:
    soc_dir = sdk_base / "SoC" / soc
    drivers_dir = soc_dir / "Common" / "Source" / "Drivers"
    include_dir = soc_dir / "Common" / "Include"
    if not drivers_dir.is_dir() or not include_dir.is_dir():
        raise FileNotFoundError(f"Driver directories not found under {soc_dir}")

    c_files = sorted(drivers_dir.glob("*.c"))
    drivers_text: Dict[str, str] = {}
    modules: Dict[str, ModuleInfo] = {}
    for c_path in c_files:
        stem = c_path.stem
        modules[stem] = ModuleInfo(stem, str(c_path.relative_to(sdk_base)).replace("\\", "/"))
        drivers_text[stem] = c_path.read_text(encoding="utf-8", errors="ignore")

    header_files = sorted(include_dir.glob("t0_*.h"))
    header_texts: Dict[str, str] = {}
    header_proto_cache: Dict[str, List[FunctionInfo]] = {}
    for h_path in header_files:
        stem = _header_stem(h_path)
        text = h_path.read_text(encoding="utf-8", errors="ignore")
        header_texts[stem] = text
        protos, types, _ = _parse_declarations(text)
        header_proto_cache[stem] = protos

    # Group functions/types/macros into module pages
    for h_path in header_files:
        stem = _header_stem(h_path)
        target: Optional[str] = None
        if stem in modules:
            target = stem
        else:
            target = _find_driver_for_header(header_proto_cache.get(stem, []), drivers_text)
        if target is None:
            continue
        mod = modules[target]
        rel_header = str(h_path.relative_to(sdk_base)).replace("\\", "/")
        if rel_header not in mod.headers:
            mod.headers.append(rel_header)

        header_funcs = header_proto_cache.get(stem, [])
        for fn, _ in header_funcs:
            if fn.static:
                continue
            mod.functions.append(fn)
        _, types, _ = _parse_declarations(header_texts[stem])
        mod.types.extend(t for t, _ in types)
        mod.macros.extend(_collect_macros(h_path, header_texts[stem]))

    # Parse .c functions and merge with header prototypes
    for c_path in c_files:
        mod = modules[c_path.stem]
        c_text = drivers_text[c_path.stem]
        c_funcs, _, _ = _parse_declarations(c_text)
        by_name: Dict[str, FunctionInfo] = {}
        order: List[str] = []
        # start with header prototypes (documented or not)
        for fn in mod.functions:
            if fn.name not in by_name:
                by_name[fn.name] = FunctionInfo(fn.name, fn.ret, fn.params, fn.static, fn.doc, "h")
                order.append(fn.name)
            else:
                if by_name[fn.name].doc is None and fn.doc is not None:
                    by_name[fn.name] = FunctionInfo(fn.name, by_name[fn.name].ret, by_name[fn.name].params,
                                                    by_name[fn.name].static, fn.doc, "h")
        # merge .c definitions (signature/doc authoritative)
        c_order: List[str] = []
        for fn, _ in c_funcs:
            if fn.static:
                continue
            existing = by_name.get(fn.name)
            doc = fn.doc if fn.doc is not None else (existing.doc if existing else None)
            merged = FunctionInfo(fn.name, fn.ret, fn.params, fn.static, doc, "c")
            if existing is not None:
                by_name[fn.name] = merged
            else:
                by_name[fn.name] = merged
                order.append(fn.name)
        # drop undocumented header prototypes? keep documented ones and all
        # implemented ones; drop entries with no doc and not defined in .c
        defined_c = {fn.name for fn, _ in c_funcs if not fn.static}
        final_funcs = []
        seen = set()
        for name in order:
            if name in seen:
                continue
            fn = by_name[name]
            if fn.name in defined_c or fn.doc is not None:
                final_funcs.append(fn)
                seen.add(name)
        # preserve .c order for implemented functions, header-only order afterwards
        c_names_in_order = []
        for fn, _ in c_funcs:
            if fn.name in by_name and not fn.static and fn.name not in c_names_in_order:
                c_names_in_order.append(fn.name)
        ordered = [by_name[n] for n in c_names_in_order if n in {f.name for f in final_funcs} and n in by_name]
        ordered_names = {f.name for f in ordered}
        ordered.extend(f for f in final_funcs if f.name not in ordered_names)
        mod.functions = ordered

    # Sort types/macros/functions for deterministic output; macros global dedupe
    seen_macros = set()
    result: List[ModuleInfo] = []
    for stem in sorted(modules):
        mod = modules[stem]
        # de-duplicate types by name
        seen_types = set()
        types_unique = []
        for t in mod.types:
            if t.name in seen_types:
                continue
            seen_types.add(t.name)
            types_unique.append(t)
        mod.types = sorted(types_unique, key=lambda t: t.name.lower())
        macros_unique = []
        for m in mod.macros:
            if m.name in seen_macros:
                continue
            seen_macros.add(m.name)
            macros_unique.append(m)
        mod.macros = sorted(macros_unique, key=lambda m: m.name.lower())
        # de-duplicate functions by name
        fseen = set()
        funcs_unique = []
        for f in mod.functions:
            if f.name in fseen:
                continue
            fseen.add(f.name)
            funcs_unique.append(f)
        mod.functions = funcs_unique
        result.append(mod)
    return result


# ---------------------------------------------------------------------------
# RST generation (Sphinx / HTML / LaTeX)
# ---------------------------------------------------------------------------

_RST_SPECIALS = set("\\`*_|")


def _esc(text: str) -> str:
    text = _clean_text(text)
    out = []
    for ch in text:
        if ch in _RST_SPECIALS:
            out.append("\\" + ch)
        else:
            out.append(ch)
    return "".join(out)


def _code(text: str) -> str:
    text = _clean_text(text)
    if "``" in text:
        text = text.replace("``", "`")
    return f"``{text}``"


def _doc_text(doc: Optional[DocInfo]) -> str:
    if doc is None:
        return ""
    return _join_lines([doc.brief, doc.details])


def _render_function_rst(fn: FunctionInfo) -> List[str]:
    params = fn.params if fn.params else "void"
    sig = f"{fn.ret} {fn.name}({params})"
    lines = [f".. c:function:: {sig}", ""]
    doc = fn.doc
    if doc:
        if doc.brief:
            lines.append(f"   {_esc(doc.brief)}")
        if doc.details:
            lines.append("")
            lines.append(f"   {_esc(doc.details)}")
        if doc.params:
            lines.extend(["", "   **Parameters**", ""])
            for param in doc.params:
                if param.desc:
                    lines.append(f"   * {_code(param.name)} -- {_esc(param.desc)}")
                else:
                    lines.append(f"   * {_code(param.name)}")
                if param.options:
                    lines.append("")
                    for opt_val, opt_desc in param.options:
                        if opt_desc:
                            lines.append(f"     * {_code(opt_val)} -- {_esc(opt_desc)}")
                        else:
                            lines.append(f"     * {_code(opt_val)}")
                    lines.append("")
        if doc.returns or doc.retvals:
            lines.extend(["", "   **Returns**", ""])
            if doc.returns:
                lines.append(f"   {_esc(doc.returns)}")
                if doc.retvals:
                    lines.append("")
            for val, desc in doc.retvals:
                if desc:
                    lines.append(f"   * {_code(val)} -- {_esc(desc)}")
                else:
                    lines.append(f"   * {_code(val)}")
        if doc.notes:
            lines.extend(["", "   **Notes**", ""])
            for note in doc.notes:
                lines.append(f"   * {_esc(note)}")
    else:
        lines.append("   No description available in driver comments.")
    lines.append("")
    return lines


def _render_type_rst(t: TypeInfo) -> List[str]:
    lines = [f".. c:type:: {t.name}", ""]
    doc = t.doc
    if doc and _doc_text(doc):
        lines.append(f"   {_esc(_doc_text(doc))}")
        lines.append("")
    if t.kind == "struct":
        if t.members:
            lines.extend(["   **Members**", ""])
            for mem in t.members:
                decl = _clean_text(f"{mem.type} {mem.name}")
                if mem.desc:
                    lines.append(f"   * {_code(decl)} -- {_esc(mem.desc)}")
                else:
                    lines.append(f"   * {_code(decl)}")
            lines.append("")
        else:
            lines.append("   No documented members.")
            lines.append("")
    else:  # enum
        lines.append("   **Values**")
        lines.append("")
        for mem in t.members:
            if mem.value:
                prefix = f"{_code(mem.name)} (= {_code(mem.value)})"
            else:
                prefix = _code(mem.name)
            if mem.desc:
                lines.append(f"   * {prefix} -- {_esc(mem.desc)}")
            else:
                lines.append(f"   * {prefix}")
        lines.append("")
    return lines


def _render_macro_rst(m: MacroInfo) -> List[str]:
    lines = [f".. c:macro:: {m.name}", ""]
    text = _doc_text(m.doc)
    if text:
        lines.append(f"   {_esc(text)}")
    else:
        lines.append("   No description available in driver comments.")
    lines.append("")
    return lines


def discover_socs(sdk_base: Path) -> List[str]:
    """Return all SoC directories that provide driver sources/headers."""
    soc_root = sdk_base / "SoC"
    if not soc_root.is_dir():
        return []
    socs = []
    for d in sorted(soc_root.iterdir()):
        if not d.is_dir():
            continue
        if (d / "Common" / "Source" / "Drivers").is_dir() and (d / "Common" / "Include").is_dir():
            socs.append(d.name)
    return socs


def _module_display_name(name: str) -> str:
    """Display name of a driver module without the redundant ``t0_`` prefix."""
    return name[3:] if name.startswith("t0_") else name


def _github_link(path: str, kind: str = "blob") -> str:
    if not GITHUB_REPO_URL:
        return _code(path)
    url = f"{GITHUB_REPO_URL.rstrip('/')}/{kind}/{GITHUB_BRANCH}/{path}"
    return f"`{path} <{url}>`__"


def _write_soc_rst(sdk_base: Path, out_dir: Path, soc: str) -> List[ModuleInfo]:
    modules = collect_api_modules(sdk_base, soc)
    soc_dir = out_dir / soc
    soc_dir.mkdir(parents=True, exist_ok=True)

    n_funcs = sum(len(m.functions) for m in modules)
    n_types = sum(len(m.types) for m in modules)
    n_macros = sum(len(m.macros) for m in modules)
    src_dir = f"SoC/{soc}/Common/Source/Drivers"
    inc_dir = f"SoC/{soc}/Common/Include"

    index_lines = [
        f".. _driver_api_{soc}:",
        "",
        f"{soc} Driver API",
        "=" * (len(soc) + len(" Driver API")),
        "",
        f"Driver API reference for the ``{soc}`` SoC. The pages in this chapter are",
        "generated from the Doxygen comments in the SoC driver sources and headers,",
        "covering register-level macros, data types and driver functions.",
        "",
        f"* Sources: {_github_link(src_dir, 'tree')}",
        f"* Headers: {_github_link(inc_dir, 'tree')}",
        f"* Modules: {len(modules)} driver modules, {n_funcs} functions, "
        f"{n_types} data types, {n_macros} macros",
        "",
        ".. toctree::",
        "   :maxdepth: 1",
        "",
    ]

    for mod in modules:
        page = soc_dir / f"{mod.name}.rst"
        label = re.sub(r"\W", "_", mod.name)
        title = _module_display_name(mod.name)
        lines = [
            f".. _driver_api_{soc}_{label}:",
            "",
            title,
            "=" * len(title),
            "",
            f"* Source: {_github_link(mod.source)}",
        ]
        for h in mod.headers:
            lines.append(f"* Header: {_github_link(h)}")
        lines.append("")
        if not mod.macros and not mod.types and not mod.functions:
            lines.append("No documented APIs were found for this module.")
            lines.append("")
        if mod.macros:
            lines.extend(["Macros", "------", ""])
            for m in mod.macros:
                lines.extend(_render_macro_rst(m))
        if mod.types:
            lines.extend(["Data Types", "----------", ""])
            for t in mod.types:
                lines.extend(_render_type_rst(t))
        if mod.functions:
            lines.extend(["Functions", "---------", ""])
            for fn in mod.functions:
                lines.extend(_render_function_rst(fn))
        page.write_text("\n".join(lines) + "\n", encoding="utf-8")
        index_lines.append(f"   {mod.name}")

    (soc_dir / "index.rst").write_text("\n".join(index_lines) + "\n", encoding="utf-8")
    return modules


def write_api_rst(sdk_base: Path, out_dir: Path, soc: Optional[str] = None) -> Dict[str, List[ModuleInfo]]:
    """Generate driver API RST pages.

    When *soc* is ``None`` (or ``"all"``), every SoC under ``SoC/`` is
    documented in its own subdirectory and listed on the top-level index.
    When *soc* is a specific SoC name, only that SoC is documented.
    """
    if soc is None or soc == "all":
        socs = discover_socs(sdk_base)
    else:
        socs = [soc]

    if out_dir.exists():
        shutil.rmtree(out_dir)
    out_dir.mkdir(parents=True, exist_ok=True)

    result: Dict[str, List[ModuleInfo]] = {}
    index_lines = [
        ".. _driver_api:",
        "",
        "Driver API Reference",
        "====================",
        "",
        "The t0-sdk driver API reference documents the register-level driver",
        "interfaces exposed by each SoC shipped in this SDK. For every SoC, the",
        "macros, data types and functions are extracted from the Doxygen comments",
        "in its driver sources and headers. Select a SoC below to browse its",
        "reference:",
        "",
        ".. toctree::",
        "   :maxdepth: 1",
        "",
    ]
    for s in socs:
        result[s] = _write_soc_rst(sdk_base, Path(str(out_dir)), s)
        index_lines.append(f"   {s}/index")

    (out_dir / "index.rst").write_text("\n".join(index_lines) + "\n", encoding="utf-8")
    return result


# ---------------------------------------------------------------------------
# PDF generation (fpdf2)
# ---------------------------------------------------------------------------

def _pdf_safe(text: str) -> str:
    replacements = {
        "\u2018": "'", "\u2019": "'", "\u201c": '"', "\u201d": '"',
        "\u2013": "-", "\u2014": "-", "\u2026": "...", "\u00b5": "u",
        "\ufeff": "", "\u00a0": " ",
    }
    for k, v in replacements.items():
        text = text.replace(k, v)
    return text.encode("latin-1", "replace").decode("latin-1")


def write_api_pdf(sdk_base: Path, out_pdf: Path, soc: str = "t0_core0") -> None:
    try:
        from fpdf import FPDF
    except ImportError as exc:  # pragma: no cover
        import sys

        raise RuntimeError(
            "fpdf2 is required to build the API PDF (pip install fpdf2); "
            f"current interpreter: {sys.executable}"
        ) from exc

    modules = collect_api_modules(sdk_base, soc)
    out_pdf.parent.mkdir(parents=True, exist_ok=True)

    class ApiPDF(FPDF):
        def footer(self) -> None:
            self.set_y(-12)
            self.set_font("Helvetica", "I", 8)
            self.cell(0, 5, _pdf_safe(f"t0-sdk Driver API Reference - page {self.page_no()}"), align="C")

    pdf = ApiPDF(orientation="P", unit="mm", format="A4")
    pdf.set_auto_page_break(auto=True, margin=15)
    pdf.set_margins(15, 15, 15)
    pdf.set_title(_pdf_safe(f"t0-sdk Driver API Reference ({soc})"))
    pdf.set_author("Nuclei")

    # Title page
    pdf.add_page()
    pdf.ln(40)
    pdf.set_font("Helvetica", "B", 24)
    pdf.multi_cell(0, 12, "t0-sdk Driver API Reference", align="C")
    pdf.ln(4)
    pdf.set_font("Helvetica", "", 12)
    pdf.multi_cell(0, 7, _pdf_safe(f"SoC: {soc}"), align="C")
    pdf.ln(10)
    pdf.set_font("Helvetica", "", 10)
    pdf.multi_cell(
        0, 5,
        _pdf_safe(
            "Generated from the Doxygen comments in "
            f"SoC/{soc}/Common/Source/Drivers/*.c and SoC/{soc}/Common/Include/t0_*.h."
        ),
        align="C",
    )
    pdf.ln(4)
    n_funcs = sum(len(m.functions) for m in modules)
    n_types = sum(len(m.types) for m in modules)
    n_macros = sum(len(m.macros) for m in modules)
    pdf.multi_cell(
        0, 5,
        _pdf_safe(f"Modules: {len(modules)}   Functions: {n_funcs}   "
                  f"Data types: {n_types}   Macros: {n_macros}"),
        align="C",
    )
    pdf.ln(10)
    pdf.set_font("Helvetica", "", 9)
    pdf.multi_cell(
        0, 5,
        _pdf_safe("Module index: " + ", ".join(_module_display_name(m.name) for m in modules)),
        align="L",
    )

    def heading(text: str, level: int = 1) -> None:
        pdf.ln(3 if level > 1 else 0)
        if level == 1:
            pdf.set_font("Helvetica", "B", 17)
            pdf.set_text_color(0, 51, 102)
            pdf.multi_cell(0, 9, _pdf_safe(text))
            pdf.set_text_color(0, 0, 0)
            pdf.ln(1)
        elif level == 2:
            pdf.set_font("Helvetica", "B", 12)
            pdf.set_text_color(0, 51, 102)
            pdf.multi_cell(0, 6, _pdf_safe(text))
            pdf.set_text_color(0, 0, 0)
            pdf.ln(1)
        else:
            pdf.set_font("Helvetica", "B", 10)
            pdf.multi_cell(0, 5, _pdf_safe(text))

    def body(text: str, indent: float = 0.0, bold: bool = False, italic: bool = False, size: float = 8.5) -> None:
        if not text:
            return
        pdf.set_x(pdf.l_margin + indent)
        pdf.set_font("Helvetica", "BI" if bold and italic else "B" if bold else "I" if italic else "", size)
        pdf.multi_cell(pdf.w - pdf.l_margin - pdf.r_margin - indent, 4.5, _pdf_safe(text))

    def bullet(label: str, text: str, indent: float = 3.0) -> None:
        pdf.set_x(pdf.l_margin + indent)
        start_y = pdf.get_y()
        pdf.set_font("Courier", "", 8)
        label_w = pdf.get_string_width(_pdf_safe(label)) + 4
        pdf.cell(label_w, 4.5, _pdf_safe(label))
        pdf.set_font("Helvetica", "", 8.5)
        x = pdf.get_x()
        pdf.multi_cell(pdf.w - pdf.r_margin - x, 4.5, _pdf_safe(text) if text else "")
        if pdf.get_y() <= start_y:
            pdf.ln(4.5)

    def signature(sig: str) -> None:
        pdf.ln(1)
        pdf.set_font("Courier", "B", 8.5)
        pdf.multi_cell(0, 4.5, _pdf_safe(sig))
        pdf.set_font("Helvetica", "", 8.5)

    for mod in modules:
        pdf.add_page()
        heading(_module_display_name(mod.name), 1)
        body(f"Source: {mod.source}", italic=True, size=8)
        for h in mod.headers:
            body(f"Header: {h}", italic=True, size=8)
        if not (mod.macros or mod.types or mod.functions):
            body("No documented APIs were found for this module.")
        if mod.macros:
            heading("Macros", 2)
            for m in mod.macros:
                signature(m.name + m.params)
                text = _doc_text(m.doc)
                if text:
                    body(text, indent=3)
        if mod.types:
            heading("Data Types", 2)
            for t in mod.types:
                signature(f"{t.kind} {t.name}")
                text = _doc_text(t.doc)
                if text:
                    body(text, indent=3)
                for mem in t.members:
                    if t.kind == "struct":
                        label = _clean_text(f"{mem.type} {mem.name}")
                        bullet(label, mem.desc)
                    else:
                        label = mem.name + (f" = {mem.value}" if mem.value else "")
                        bullet(label, mem.desc)
        if mod.functions:
            heading("Functions", 2)
            for fn in mod.functions:
                params = fn.params if fn.params else "void"
                signature(f"{fn.ret} {fn.name}({params})")
                doc = fn.doc
                if not doc:
                    body("No description available in driver comments.", italic=True, size=8, indent=3)
                    continue
                if doc.brief:
                    body(doc.brief, indent=3, size=8.5)
                if doc.details:
                    body(doc.details, indent=3, size=8.5)
                if doc.params:
                    body("Parameters:", indent=3, bold=True, size=8)
                    for param in doc.params:
                        bullet(param.name, param.desc, indent=5)
                        for opt_val, opt_desc in param.options:
                            bullet(opt_val, opt_desc, indent=10)
                if doc.returns or doc.retvals:
                    body("Returns:", indent=3, bold=True, size=8)
                    if doc.returns:
                        body(doc.returns, indent=5, size=8.5)
                    for val, desc in doc.retvals:
                        bullet(val, desc, indent=5)
                if doc.notes:
                    body("Notes:", indent=3, bold=True, size=8)
                    for note in doc.notes:
                        bullet("-", note, indent=5)

    pdf.output(str(out_pdf))


# ---------------------------------------------------------------------------
# Sphinx extension entry points
# ---------------------------------------------------------------------------

def _sync_api(app: Sphinx) -> None:
    global GITHUB_REPO_URL, GITHUB_BRANCH
    GITHUB_REPO_URL = app.config.driver_api_github_repo or ""
    GITHUB_BRANCH = app.config.driver_api_github_branch or "main"
    sdk_base = Path(app.config.driver_api_sdk_base).resolve()
    socs = app.config.driver_api_socs
    if socs is None:
        soc = app.config.driver_api_soc
        socs = [s for s in soc.split(",") if s.strip()] if soc else None
    out_dir = Path(app.srcdir).resolve() / "api"
    try:
        if socs and len(socs) == 1:
            write_api_rst(sdk_base, out_dir, socs[0])
        else:
            write_api_rst(sdk_base, out_dir, None)
    except FileNotFoundError as exc:
        app.warn(str(exc))


def setup(app: Sphinx) -> Dict[str, object]:
    app.add_config_value("driver_api_sdk_base", "", "env")
    app.add_config_value("driver_api_socs", None, "env")
    app.add_config_value("driver_api_soc", "t0_core0", "env")
    app.add_config_value("driver_api_github_repo", GITHUB_REPO_URL, "env")
    app.add_config_value("driver_api_github_branch", GITHUB_BRANCH, "env")
    app.connect("builder-inited", _sync_api)
    return {
        "version": "0.1.0",
        "parallel_read_safe": True,
        "parallel_write_safe": True,
    }


def _cli() -> None:
    parser = argparse.ArgumentParser(description="Generate driver API documentation")
    parser.add_argument("--pdf", metavar="OUTPUT.pdf", help="generate the API PDF")
    parser.add_argument("--rst", metavar="OUTPUT_DIR", help="generate API RST pages")
    parser.add_argument("--soc", default=None, help="SoC configuration (default: all SoCs under SoC/)")
    parser.add_argument("--sdk-base", default=None, help="SDK root (default: inferred from script path)")
    args = parser.parse_args()
    script_dir = Path(__file__).resolve().parent
    sdk_base = Path(args.sdk_base).resolve() if args.sdk_base else script_dir.parents[1]
    if not args.pdf and not args.rst:
        parser.error("specify --pdf or --rst")
    if args.rst:
        write_api_rst(sdk_base, Path(args.rst).resolve(), args.soc)
    if args.pdf:
        pdf_soc = args.soc or (discover_socs(sdk_base) or ["t0_core0"])[0]
        write_api_pdf(sdk_base, Path(args.pdf).resolve(), pdf_soc)


if __name__ == "__main__":
    _cli()
