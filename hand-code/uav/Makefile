# Static-analysis, MISRA, clang-tidy, and clang-format verification Makefile
# for hand-code/uav (ISO C99). Same gates and flags as hand-code/blinky.

SRCS := uav_ctrl.c uav_estimator.c uav_attitude_ekf.c uav_gps_smoother.c uav_guidance.c uav_autopilot.c uav_math.c
HDRS := uav_estimator.h uav_attitude_ekf.h uav_gps_smoother.h uav_guidance.h uav_autopilot.h uav_math.h \
        uav_types.h uav_tuning.h

# The public interface (uav_ctrl_io.h) is generated into model/uav from the controller design.
IFACE_DIR := ../../model/uav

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
	@echo "hand-code/uav quality & static-analysis targets:"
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
		gcc $(COMMON_WARN) $(GCC_WARN) -I$(IFACE_DIR) -O2 -c $$f -o build/gcc/$${f%.c}.o; \
	done

check-clang:
	@mkdir -p build/clang
	@for f in $(SRCS); do \
		echo "[clang] $$f"; \
		clang $(COMMON_WARN) $(CLANG_WARN) -I$(IFACE_DIR) -O2 -c $$f -o build/clang/$${f%.c}.o; \
	done

check-tidy:
	clang-tidy -checks='$(TIDY_CHECKS)' -header-filter='.*' --warnings-as-errors='*' $(SRCS) -- \
		-std=c99 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -I$(IFACE_DIR)

check-misra:
	@if [ -f "$(MISRA_ADDON)" ]; then \
		cppcheck --std=c99 --enable=style,warning,performance,portability \
			--suppress=missingIncludeSystem \
			--suppress=misra-c2012-8.7:uav_ctrl.c \
			-I. -I$(IFACE_DIR) \
			--addon="$(MISRA_ADDON)" --error-exitcode=1 \
			$(SRCS); \
	else \
		cppcheck --std=c99 --enable=style,warning,performance,portability \
			--suppress=missingIncludeSystem \
			--suppress=misra-c2012-8.7:uav_ctrl.c \
			-I. -I$(IFACE_DIR) \
			--addon=misra --error-exitcode=1 \
			$(SRCS); \
	fi

clean:
	rm -rf build
