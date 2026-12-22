# Reproducible build for the research paper (doc/paper/)
# Regenerate tables from frozen JSON results:  make tables
# Build PDF (requires TeX Live / latexmk):     make pdf
# Full build:                                  make all

PYTHON  ?= python3
LATEXMK ?= latexmk
MAIN    := main

.PHONY: all tables pdf clean distclean

all: tables pdf

tables:
	$(PYTHON) scripts/generate_tables.py

pdf: tables
	$(LATEXMK) -pdf -interaction=nonstopmode -halt-on-error $(MAIN).tex

clean:
	rm -f $(MAIN).aux $(MAIN).bbl $(MAIN).blg $(MAIN).fdb_latexmk $(MAIN).fls \
	      $(MAIN).log $(MAIN).out $(MAIN).toc $(MAIN).synctex.gz

distclean: clean
	rm -f $(MAIN).pdf
