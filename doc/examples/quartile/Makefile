CC       := gcc
CFLAGS   := -g -Wall -Wextra -D'__CPROVER_assume(cond)=assert(cond)'
CBMC     := cbmc
GOTO_CC  := goto-cc

# Optional ABI override: e.g. `make ABI=uno verify-passing`
# --16 (--LP32) gives 16-bit int / 32-bit long (closest CBMC has to AVR; pointers stay 32-bit)
ABI      ?= host
ifeq ($(ABI),uno)
CBMC_FLAGS += --16
endif

SRCS     := test_quartile.c quartile.c
REF_SRCS := test_quartile.c quartile_refactor.c

PASSING_TESTS := \
	test_traditional_unit_test_1st_quartile \
	test_constrained_uninitialized_unit_test_1st_quartile \
	test_constrained_uninitialized_unit_test_2nd_quartile \
	test_constrained_uninitialized_unit_test_3rd_quartile \
	test_constrained_uninitialized_unit_test_4th_quartile \
	test_constrained_uninitialized_unit_test_out_of_bounds \
	test_no_gaps_in_test_cases

.DEFAULT_GOAL := help

.PHONY: help build run verify verify-refactor verify-passing trace cover equiv clean

help: ## Show available targets
	@echo "CBMC Quartile Examples - Available Targets:"
	@echo "  (Optional: pass ABI=uno to use CBMC --16 / 16-bit int mode)"
	@echo ""
	@grep -E '^[a-zA-Z_-]+:.*?## .*$$' $(MAKEFILE_LIST) | \
		awk 'BEGIN {FS = ":.*?## "}; {printf "  make %-16s %s\n", $$1, $$2}'

build: ## Compile test_quartile with gcc -g (for gdb/local runs)
	$(CC) $(CFLAGS) $(SRCS) -o test_quartile

run: build ## Build and run test_quartile natively
	./test_quartile

verify: ## Run CBMC on all tests in main (includes intentional failing test)
	$(CBMC) $(CBMC_FLAGS) $(SRCS)

verify-refactor: ## Run CBMC on refactored quartile_refactor.c
	$(CBMC) $(CBMC_FLAGS) $(REF_SRCS)

verify-passing: ## Run CBMC individually on each passing test via --function
	@for fn in $(PASSING_TESTS); do \
		echo "=== Verifying $$fn ==="; \
		$(CBMC) $(CBMC_FLAGS) $(SRCS) --function $$fn || exit 1; \
	done

trace: ## Run CBMC with --trace on the intentionally failing uninitialized test
	$(CBMC) $(CBMC_FLAGS) $(SRCS) --function test_uninitialized_unit_test_1st_quartile --trace

cover: ## Check location coverage with CBMC (--cover location)
	$(CBMC) $(CBMC_FLAGS) $(SRCS) --cover location

equiv: ## Prove quartile.c and quartile_refactor.c are equivalent for all int x
	$(GOTO_CC) -c -Dquartile=quartile_orig quartile.c -o quartile_orig.goto
	$(GOTO_CC) -c -Dquartile=quartile_new quartile_refactor.c -o quartile_new.goto
	$(CBMC) $(CBMC_FLAGS) equiv_quartile.c quartile_orig.goto quartile_new.goto

clean: ## Remove compiled binaries and .goto files
	rm -f test_quartile *.goto *.smt2
