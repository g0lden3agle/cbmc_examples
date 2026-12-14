# Top-level TDD & Litani/CBMC-Viewer workflow driver for test/cbmc/proofs.
PROOFS_DIR := cbmc/proofs
FAST_PROOFS := blinky_01_init \
               blinky_02_osc_startup \
               blinky_04_led_inductive \
               blinky_05_master_inductive \
               blinky_06_hand_ub_strict
ALL_PROOFS := $(FAST_PROOFS) blinky_03_osc_cycle

PROOF ?= blinky_02_osc_startup
MUTANTS ?=

.PHONY: help fast dashboard audit check trace z3 report mutation clean-mutation clean

help:
	@echo "CBMC TDD Equivalence & Safety Proofs (test/cbmc/proofs)"
	@echo ""
	@echo "Suite targets (Litani + CBMC Viewer HTML dashboard):"
	@echo "  make fast                     Run the 5 fast (~1-2 s) proofs + HTML dashboard"
	@echo "  make dashboard                Run ALL 6 proofs (incl. 220-tick osc cycle) + HTML dashboard"
	@echo "  make audit [MUTANTS='...']    Run ALL 6 proofs + mutation suite embedded on the Litani front page"
	@echo "  make mutation [MUTANTS='...'] Run standalone mutation suite (test/mutation/report/index.html)"
	@echo ""
	@echo "Single-proof TDD targets (default PROOF=$(PROOF)):"
	@echo "  make check  PROOF=<name>      Build goto + run CBMC pass/fail summary in terminal"
	@echo "  make trace  PROOF=<name>      Build goto + dump counterexample --trace in terminal"
	@echo "  make z3     PROOF=<name>      Cross-check single proof with Z3 SMT solver (--z3)"
	@echo "  make report PROOF=<name>      Build single proof's cbmc-viewer HTML report"
	@echo "  make clean                    Remove generated gotos, logs, reports, and litani output"
	@echo ""
	@echo "Available PROOF names:"
	@for p in $(ALL_PROOFS); do echo "  - $$p"; done
	@echo ""
	@echo "Dashboard path: test/cbmc/proofs/output/latest/html/index.html"

fast:
	cd $(PROOFS_DIR) && ./run-cbmc-proofs.py --summarize -p $(FAST_PROOFS)

dashboard:
	cd $(PROOFS_DIR) && ./run-cbmc-proofs.py --summarize

audit:
	@cd $(PROOFS_DIR) && \
	OUT_PREFIX="$$(pwd)/output" && \
	OUT_SYMLINK="$$OUT_PREFIX/latest" && \
	litani init --project "cbmc_examples" \
		--pools expensive:1 \
		--output-prefix "$$OUT_PREFIX" \
		--output-symlink "$$OUT_SYMLINK" && \
	./run-cbmc-proofs.py --no-standalone && \
	litani add-job \
		--command "python3 $$(realpath ../../mutation/run_mutation_tests.py) --front-page-html $(MUTANTS)" \
		--inputs $(foreach p,$(ALL_PROOFS),$(p)/report) \
		--phony-outputs "mutation-audit-complete" \
		--pipeline-name "mutation_tests" \
		--ci-stage report \
		--tags front-page-text \
		--description "mutation_tests: verifying proof sensitivity" && \
	litani run-build --fail-on-pipeline-failure
	@echo "Combined Litani + Mutation dashboard: test/cbmc/proofs/output/latest/html/index.html"

check:
	$(MAKE) -C $(PROOFS_DIR)/$(PROOF) check

trace:
	$(MAKE) -C $(PROOFS_DIR)/$(PROOF) trace

z3:
	$(MAKE) -C $(PROOFS_DIR)/$(PROOF) z3

report:
	$(MAKE) -C $(PROOFS_DIR)/$(PROOF) report

mutation:
	python3 mutation/run_mutation_tests.py $(MUTANTS)
	@echo "Report: test/mutation/report/index.html"

clean-mutation:
	rm -rf mutation/work mutation/report

clean: clean-mutation
	@for p in $(ALL_PROOFS); do \
		$(MAKE) -C $(PROOFS_DIR)/$$p veryclean; \
	done
	rm -rf $(PROOFS_DIR)/output $(PROOFS_DIR)/.litani_cache_dir
