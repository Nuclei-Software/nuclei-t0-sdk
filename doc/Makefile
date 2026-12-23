# Minimal makefile for Sphinx API documentation
#

# You can set these variables from the command line, and also
# from the environment for the first two.
SPHINXOPTS    ?=
PYTHON        ?= python3
SPHINXBUILD   ?= $(PYTHON) -m sphinx.cmd.build
SOURCEDIR     = source
BUILDDIR      = build
HTTPSERVER   ?= ../tools/scripts/nsdk_cli/httpserver.py

.PHONY: all html latexpdf api_pdf preview clean

all: html

html:
	@$(SPHINXBUILD) -M html "$(SOURCEDIR)" "$(BUILDDIR)" $(SPHINXOPTS) $(O)

latexpdf:
	@$(SPHINXBUILD) -M latexpdf "$(SOURCEDIR)" "$(BUILDDIR)" $(SPHINXOPTS) $(O)

api_pdf:
	$(PYTHON) _ext/driver_api.py --pdf $(BUILDDIR)/t0-sdk_api_reference.pdf --soc $(if $(T0_DOC_API_SOC),$(T0_DOC_API_SOC),t0_core0)

preview:
	$(PYTHON) $(HTTPSERVER) -d $(BUILDDIR)/html

clean:
	rm -rf "$(BUILDDIR)" "$(SOURCEDIR)/api"
