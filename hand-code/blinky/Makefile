# Static-analysis, MISRA, clang-tidy, and clang-format verification Makefile
# for hand-code/blinky (ISO C99).

SRCS := blinky.c q15_trig.c
HDRS := blinky.h q15_trig.h

COMMON_WARN := -std=c99 \
               -Wall \
               -Wextra \
               -Wpedantic \
               -Wconversion \
               -Wsign-conversion \
               -Wdouble-promotion \
               -Wfloat-equal \
               -Wnull-dereference \
               -Wformat=2 \
               -Wstrict-aliasing=2 \
               -Wshadow \
               -Wswitch-enum \
               -Wundef \
               -Wcast-align \
               -Wwrite-strings \
               -Wstrict-prototypes \
               -Wmissing-prototypes \
               -Wold-style-definition \
               -Wvla \
               -Werror

GCC_WARN := -Wformat-overflow=2 \
            -Wformat-truncation=2 \
            -fanalyzer \
            -Wlogical-op \
            -Wduplicated-cond \
            -Wduplicated-branches \
            -Wjump-misses-init \
            -Wtrampolines

CLANG_WARN := -Wunreachable-code \
              -Wloop-analysis \
              -Wcomma \
              -Widiomatic-parentheses \
              -Wshift-sign-overflow

TIDY_CHECKS := -*,cert-*,bugprone-*,clang-analyzer-*,misc-*,-misc-include-cleaner,readability-isolate-declaration,readability-braces-around-statements

MISRA_ADDON ?= $(HOME)/cppcheck_example/misra.json

.PHONY: all help check check-gcc check-clang check-tidy check-misra check-format format clean

all: check

help:
	@echo "hand-code/blinky quality & static-analysis targets:"
	@echo "  make check         Run all gates (format, gcc, clang, clang-tidy, MISRA)"
	@echo "  make check-format  Verify Microsoft clang-format compliance"
	@echo "  make format        Apply clang-format --style=Microsoft in place"
	@echo "  make check-gcc     Compile ISO C99 with strict GCC warnings + -fanalyzer"
	@echo "  make check-clang   Compile ISO C99 with strict Clang warnings"
	@echo "  make check-tidy    Run clang-tidy (CERT, bugprone, analyzer, misc, readability)"
	@echo "  make check-misra   Run cppcheck MISRA C:2012 addon"
	@echo "  make clean         Remove build/"

check: check-format check-gcc check-clang check-tidy check-misra

format:
	clang-format -i --style=Microsoft $(SRCS) $(HDRS)

check-format:
	clang-format --style=Microsoft --dry-run --Werror $(SRCS) $(HDRS)

check-gcc:
	@mkdir -p build/gcc
	@for f in $(SRCS); do \
		echo "[gcc] $$f"; \
		gcc $(COMMON_WARN) $(GCC_WARN) -O2 -c $$f -o build/gcc/$${f%.c}.o; \
	done

check-clang:
	@mkdir -p build/clang
	@for f in $(SRCS); do \
		echo "[clang] $$f"; \
		clang $(COMMON_WARN) $(CLANG_WARN) -O2 -c $$f -o build/clang/$${f%.c}.o; \
	done

check-tidy:
	clang-tidy -checks='$(TIDY_CHECKS)' -header-filter='.*' --warnings-as-errors='*' $(SRCS) -- \
		-std=c99 -Wall -Wextra -Wpedantic -Wconversion -Wshadow

check-misra:
	@if [ -f "$(MISRA_ADDON)" ]; then \
		cppcheck --std=c99 --enable=style,warning,performance,portability \
			--suppress=missingIncludeSystem \
			--suppress=misra-c2012-8.7:../../model/blinky/controller_port_hand.c \
			-I. -I../../model/blinky \
			--addon="$(MISRA_ADDON)" --error-exitcode=1 \
			$(SRCS) ../../model/blinky/controller_port_hand.c; \
	else \
		cppcheck --std=c99 --enable=style,warning,performance,portability \
			--suppress=missingIncludeSystem \
			--suppress=misra-c2012-8.7:../../model/blinky/controller_port_hand.c \
			-I. -I../../model/blinky \
			--addon=misra --error-exitcode=1 \
			$(SRCS) ../../model/blinky/controller_port_hand.c; \
	fi

clean:
	rm -rf build
