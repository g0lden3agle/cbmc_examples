# Top-level TDD & Litani/CBMC-Viewer workflow driver for test/cbmc/proofs.
PROOFS_DIR := cbmc/proofs
FAST_PROOFS := blinky_01_init \
               blinky_02_osc_startup \
               blinky_04_led_inductive \
               blinky_05_master_inductive \
               blinky_06_hand_ub_strict
ALL_PROOFS := $(FAST_PROOFS) blinky_03_osc_cycle

# UAV equivalence proofs (hand-code/uav vs mbd/uav/generated). Separate from the
# blinky suite: they are the solver benchmark for the dyadic CBMC fork and can
# take a long time (test/cbmc/bench/results.md).
UAV_PROOFS := uav_01_init \
              uav_02_math_blocks \
              uav_03_pi_block \
              uav_04_washout_block \
              uav_05_autoswitch_model \
              uav_10_step_modes \
              uav_11_step_filters \
              uav_12_step_rudder \
              uav_13_step_ekf \
              uav_14_step_gps \
              uav_15_step_lateral \
              uav_16_step_longitudinal \
              uav_20_master_inductive \
              uav_30_hand_ub_strict

# FOC equivalence proofs (hand-code/foc vs mbd/foc/generated), stock cbmc with its default SAT solver (MiniSat);
# override with FOC_CBMC=... FOC_SOLVER_FLAGS=... (see cbmc/proofs/Makefile-foc-defines). foc_10_step_modes,
# foc_10b_step_idq, foc_11_step_invpark_clarke and foc_30_hand_ub_strict are the monolithic benchmarks (out of memory /
# timeout under stock MiniSat); foc_10a..g, foc_11a/b and foc_30a..j decompose them. foc_12..15 are the cone proofs of
# the rest of the step, foc_20a_hand_glue closes the hand-side transcription gap. The model-side closure check
# (cbmc/bench/foc_wired_closure.py, no CBMC) is `make foc-closure`. Run proofs with cbmc/bench/foc_run.sh (2 GB cap).
FOC_PROOFS := foc_01_init \
              foc_02_q31_blocks \
              foc_02b_q31_div \
              foc_02c_q31_trig \
              foc_02d_q31_hypot \
              foc_02e_q31_float \
              foc_02f_q31_float_out \
              foc_02g_q31_mul \
              foc_02h_q31_gain \
              foc_02i_q31_addsat \
              foc_02j_q31_phase \
              foc_02k_mul_uf_facts \
              foc_02l_mul_commutes \
              foc_03_pi_block \
              foc_04_filters \
              foc_10_step_modes \
              foc_10a_step_startup \
              foc_10b_step_idq \
              foc_10c_step_fault \
              foc_10d_step_clarke \
              foc_10e_step_trig \
              foc_10f_step_park \
              foc_10g_step_speed \
              foc_11_step_invpark_clarke \
              foc_11a_step_invpark \
              foc_11b_step_invclarke \
              foc_12a_step_radius \
              foc_12b_step_dloop \
              foc_12c_step_qloop \
              foc_13_step_speedpi \
              foc_14_step_vlim \
              foc_15a_step_buscomp \
              foc_15b_step_minmax \
              foc_15c_step_duty \
              foc_20a_hand_glue \
              foc_30_hand_ub_strict \
              foc_30a_ub_arith \
              foc_30b_ub_tables \
              foc_30c_ub_floats \
              foc_30d_ub_transforms \
              foc_30e_ub_modulation \
              foc_30f_ub_protection \
              foc_30g_ub_pi \
              foc_30h_ub_loops \
              foc_30i_ub_glue \
              foc_30j_ub_products
BENCH_ARGS ?=

PROOF ?= blinky_02_osc_startup
MUTANTS ?=

.PHONY: help fast dashboard audit check trace z3 report mutation clean-mutation clean uav uav-diff uav-bench foc foc-diff foc-closure

help:
	@echo "CBMC TDD Equivalence & Safety Proofs (test/cbmc/proofs)"
	@echo ""
	@echo "Suite targets (Litani + CBMC Viewer HTML dashboard):"
	@echo "  make fast                     Run the 5 fast (~1-2 s) proofs + HTML dashboard"
	@echo "  make dashboard                Run ALL 6 proofs (incl. 220-tick osc cycle) + HTML dashboard"
	@echo "  make audit [MUTANTS='...']    Run ALL 6 proofs + mutation suite embedded on the Litani front page"
	@echo "  make mutation [MUTANTS='...'] Run standalone mutation suite (test/mutation/report/index.html)"
	@echo ""
	@echo "UAV targets (hand-code/uav vs mbd/uav/generated):"
	@echo "  make uav                      Run the UAV proofs + HTML dashboard (slow; see cbmc/bench/results.md)"
	@echo "  make uav-diff [STEPS=n]       Differential fuzz test, X2C library vs hand-code library"
	@echo "  make uav-bench [BENCH_ARGS=]  Solver benchmark (cbmc/bench/run_bench.py --help)"
	@echo ""
	@echo "FOC targets (hand-code/foc vs mbd/foc/generated):"
	@echo "  make foc                      Run the FOC proofs via litani, UNBOUNDED memory: prefer cbmc/bench/foc_run.sh <proof> (2 GB cap); results in cbmc/bench/foc_results_minisat.md"
	@echo "  make foc-diff [STEPS=n]       Differential fuzz test, X2C library vs hand-code library"
	@echo ""
	@echo "Single-proof TDD targets (default PROOF=$(PROOF)):"
	@echo "  make check  PROOF=<name>      Build goto + run CBMC pass/fail summary in terminal"
	@echo "  make trace  PROOF=<name>      Build goto + dump counterexample --trace in terminal"
	@echo "  make z3     PROOF=<name>      Cross-check single proof with Z3 SMT solver (--z3)"
	@echo "  make report PROOF=<name>      Build single proof's cbmc-viewer HTML report"
	@echo "  make clean                    Remove generated gotos, logs, reports, and litani output"
	@echo ""
	@echo "Available PROOF names:"
	@for p in $(ALL_PROOFS) $(UAV_PROOFS) $(FOC_PROOFS); do echo "  - $$p"; done
	@echo ""
	@echo "Dashboard path: test/cbmc/proofs/output/latest/html/index.html"

fast:
	cd $(PROOFS_DIR) && ./run-cbmc-proofs.py --summarize -p $(FAST_PROOFS)

dashboard:
	cd $(PROOFS_DIR) && ./run-cbmc-proofs.py --summarize -p $(ALL_PROOFS)

uav:
	cd $(PROOFS_DIR) && ./run-cbmc-proofs.py --summarize -p $(UAV_PROOFS)

foc:
	cd $(PROOFS_DIR) && ./run-cbmc-proofs.py --summarize -p $(FOC_PROOFS)

uav-diff:
	$(MAKE) -C uav_diff run $(if $(STEPS),STEPS=$(STEPS))

foc-closure:
	cbmc/bench/foc_wired_closure.py

foc-diff:
	$(MAKE) -C foc_diff run $(if $(STEPS),STEPS=$(STEPS))

uav-bench:
	cbmc/bench/run_bench.py $(BENCH_ARGS)

audit:
	@cd $(PROOFS_DIR) && \
	OUT_PREFIX="$$(pwd)/output" && \
	OUT_SYMLINK="$$OUT_PREFIX/latest" && \
	litani init --project "cbmc_examples" \
		--pools expensive:1 \
		--output-prefix "$$OUT_PREFIX" \
		--output-symlink "$$OUT_SYMLINK" && \
	./run-cbmc-proofs.py --no-standalone -p $(ALL_PROOFS) && \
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
	@for p in $(ALL_PROOFS) $(UAV_PROOFS) $(FOC_PROOFS); do \
		$(MAKE) -C $(PROOFS_DIR)/$$p veryclean; \
	done
	$(MAKE) -C uav_diff clean
	rm -rf $(PROOFS_DIR)/output $(PROOFS_DIR)/.litani_cache_dir
