# Minimal makefile for Sphinx API documentation
#

# You can set these variables from the command line, and also
# from the environment for the first two.
SPHINXOPTS    ?=
PYTHON        ?= python3
SPHINXBUILD   ?= $(PYTHON) -m sphinx.cmd.build
SOURCEDIR     = source
BUILDDIR      = build

.PHONY: all html latexpdf api_pdf clean

all: html

html:
	@$(SPHINXBUILD) -M html "$(SOURCEDIR)" "$(BUILDDIR)" $(SPHINXOPTS) $(O)

latexpdf:
	@$(SPHINXBUILD) -M latexpdf "$(SOURCEDIR)" "$(BUILDDIR)" $(SPHINXOPTS) $(O)

api_pdf:
	$(PYTHON) _ext/driver_api.py --pdf $(BUILDDIR)/t0-sdk_api_reference.pdf --soc $(if $(T0_DOC_API_SOC),$(T0_DOC_API_SOC),t0_core0)

clean:
	$(PYTHON) -c "import shutil, pathlib; [shutil.rmtree(p, ignore_errors=True) for p in (pathlib.Path('$(BUILDDIR)'), pathlib.Path('$(SOURCEDIR)') / 'api')]"
