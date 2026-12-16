.DEFAULT_GOAL := all

CFLAGS ?= -std=c17 -Wall -Wextra -Werror
HARNESS ?= $(if $(wildcard ../../support/module.mk),../../support,../../../../../harness/c)
HEADERS := $(wildcard include/*.h) $(HARNESS)/test-runner.h

.PHONY: all compile clean fclean

all:
	@build() { \
		output=$$(LC_ALL=C $(MAKE) --no-print-directory -s "$$@" 2>&1); \
		result=$$?; \
		if test -n "$$output"; then \
			printf '%s\n' "$$output" | sed -E \
				-e '/^make(\[[0-9]+\])?: \*\*\* \[.*\] Error [0-9]+$$/d' \
				-e 's/^make(\[[0-9]+\])?: \*\*\* //'; \
		fi; \
		return $$result; \
	}; \
	status=0; \
	if ! build $(PROGRAMS) build/tests; then \
		printf '  [FAIL] Build failed. Fix the error above and run make again.\n'; \
		if test "$(RTG_STRICT)" = "1"; then exit 1; fi; \
		exit 0; \
	fi; \
	if ./build/tests; then \
		bonus=--no-bonus; \
		if test -n "$(BONUS_PROGRAM)"; then \
			if build "$(BONUS_PROGRAM)"; then \
				if test "$(RTG_REQUIRE_BONUS)" = "1"; then bonus=--bonus-strict; else bonus=--bonus; fi; \
			else \
				printf '  [FAIL] Bonus build failed.\n'; \
				if test "$(RTG_REQUIRE_BONUS)" = "1"; then status=1; fi; \
			fi; \
		elif test "$(RTG_REQUIRE_BONUS)" = "1"; then \
			status=1; \
		fi; \
		if ! ./build/tests $$bonus; then \
			if test "$(RTG_REQUIRE_BONUS)" = "1"; then status=1; \
			else printf '  [FAIL] Bonus test runner stopped unexpectedly.\n'; fi; \
		fi; \
	else \
		result=$$?; \
		status=1; \
		if test $$result -ne 1; then \
			printf '  [FAIL] Required test runner stopped (exit %s).\n' "$$result"; \
		fi; \
	fi; \
	if test "$(RTG_STRICT)" = "1"; then exit $$status; fi; \
	exit 0

compile: $(PROGRAMS) $(BONUS_PROGRAM) build/tests

$(PROGRAMS) $(BONUS_PROGRAM): | bin
	@printf '  LINK %s\n' "$@"
	@$(CC) $(LDFLAGS) -o $@ $^ $(LDLIBS)

build/%.o: src/%.c $(HEADERS) | build
	@printf '  CC   %s\n' "$<"
	@$(CC) $(CPPFLAGS) -Iinclude $(CFLAGS) -c -o $@ $<

build/tests: $(wildcard tests/tests-*.c) $(HARNESS)/test-runner.c $(HEADERS) $(TEST_OBJECTS) | build
	@printf '  LINK %s\n' "$@"
	@$(CC) $(CPPFLAGS) -Iinclude -I$(HARNESS) $(CFLAGS) $(LDFLAGS) -o $@ $(filter %.c %.o,$^) $(LDLIBS)

bin build:
	@mkdir -p $@

clean:
	$(RM) -r build

fclean: clean
	$(RM) -r bin $(EXTRA_BINARIES)
