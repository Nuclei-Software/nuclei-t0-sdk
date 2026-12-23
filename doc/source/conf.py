# Configuration file for the Sphinx API documentation builder.
#
# This file only contains a selection of the most common options. For a full
# list see the documentation:
# https://www.sphinx-doc.org/en/master/usage/configuration.html

# -- Path setup --------------------------------------------------------------

# Add the local Sphinx extensions directory to sys.path
import os
import subprocess
import sys

DOC_EXT_DIR = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '_ext'))
T0_SDK_BASE = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..'))
sys.path.insert(0, DOC_EXT_DIR)


def _get_git_commit() -> str:
    """Return the git commit hash the documentation is built from."""
    for var in ('T0_DOC_GIT_COMMIT', 'CI_COMMIT_SHA', 'GITHUB_SHA'):
        value = os.environ.get(var, '').strip()
        if value:
            return value[:12]
    try:
        return subprocess.check_output(
            ['git', '-C', T0_SDK_BASE, 'rev-parse', '--short=12', 'HEAD'],
            stderr=subprocess.DEVNULL,
        ).decode('utf-8').strip()
    except (OSError, subprocess.CalledProcessError):
        return 'unknown'


git_commit = _get_git_commit()


# -- Project information -----------------------------------------------------

project = 'Nuclei T0 SDK'
copyright = '2019-Present, Nuclei'
author = 'Nuclei'

# The short X.Y version
version = '0.9.0-dev'

# The full version, including alpha/beta/rc tags
release = '0.9.0-dev'

rst_prolog = f"""
.. |git_commit| replace:: ``{git_commit}``
"""

# -- General configuration ---------------------------------------------------

extensions = [
    'sphinx_rtd_theme',
    'sphinx.ext.githubpages',
    'driver_api',
]

# List of patterns, relative to source directory, that match files and
# directories to ignore when looking for source files.
exclude_patterns = []

# -- Options for HTML output -------------------------------------------------

# Show build timestamp
html_last_updated_fmt = ""

# The theme to use for HTML and HTML Help pages.
html_theme = 'sphinx_rtd_theme'

# Add any paths that contain custom static files (such as style sheets) here,
# relative to this directory. They are copied after the builtin static files,
# so a file named "default.css" will overwrite the builtin "default.css".
html_static_path = ['_static']

html_theme_options = {
    'navigation_depth': 6
}

# -- Options for LaTeX/PDF output --------------------------------------------

latex_engine = 'pdflatex'
latex_toplevel_sectioning = 'chapter'
latex_show_pagerefs = True
latex_show_urls = 'footnote'

# -- Extension configuration -------------------------------------------------

# Generate the driver API reference from Doxygen comments in the SoC driver
# sources. By default every SoC directory under SoC/ is documented; set
# T0_DOC_API_SOCS=<soc>[,<soc>] to restrict the generated chapters.
driver_api_sdk_base = T0_SDK_BASE
_t0_doc_api_socs = os.environ.get('T0_DOC_API_SOCS', '').strip()
driver_api_socs = [s for s in _t0_doc_api_socs.split(',') if s.strip()] or None
driver_api_soc = os.environ.get('T0_DOC_API_SOC', '')
# GitHub repository used for the Source/Header links in the generated driver pages.
driver_api_github_repo = os.environ.get('T0_DOC_API_GITHUB_REPO', 'https://github.com/Nuclei-Software/nuclei-t0-sdk')
driver_api_github_branch = os.environ.get('T0_DOC_API_GITHUB_BRANCH', 'main')


def setup(app):
    app.add_css_file("css/custom.css")
