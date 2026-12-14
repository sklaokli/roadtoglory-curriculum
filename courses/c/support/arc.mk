.DEFAULT_GOAL := all

CFLAGS ?= -std=c17 -Wall -Wextra -Werror
SUPPORT := ../support
HEADERS := $(wildcard include/*.h) $(SUPPORT)/test-runner.h

.PHONY: all clean fclean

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
	if ! build $(PROGRAMS) build/tests; then \
		printf '  [FAIL] Build failed. Fix the error above and run make again.\n'; \
		exit 0; \
	fi; \
	if ./build/tests; then \
		bonus=--no-bonus; \
		if test -n "$(BONUS_PROGRAM)"; then \
			if build "$(BONUS_PROGRAM)"; then bonus=--bonus; \
			else printf '  [FAIL] Bonus build failed.\n'; fi; \
		fi; \
		./build/tests $$bonus || printf '  [FAIL] Bonus test runner stopped unexpectedly.\n'; \
	else \
		result=$$?; \
		if test $$result -ne 1; then \
			printf '  [FAIL] Required test runner stopped (exit %s).\n' "$$result"; \
		fi; \
	fi; \
	exit 0

$(PROGRAMS) $(BONUS_PROGRAM): | bin
	@printf '  LINK %s\n' "$@"
	@$(CC) $(LDFLAGS) -o $@ $^ $(LDLIBS)

build/%.o: src/%.c $(HEADERS) | build
	@printf '  CC   %s\n' "$<"
	@$(CC) $(CPPFLAGS) -Iinclude $(CFLAGS) -c -o $@ $<

build/tests: $(wildcard tests/tests-*.c) $(SUPPORT)/test-runner.c $(HEADERS) $(TEST_OBJECTS) | build
	@printf '  LINK %s\n' "$@"
	@$(CC) $(CPPFLAGS) -Iinclude -I$(SUPPORT) $(CFLAGS) $(LDFLAGS) -o $@ $(filter %.c %.o,$^) $(LDLIBS)

bin build:
	@mkdir -p $@

clean:
	$(RM) -r build

fclean: clean
	$(RM) -r bin $(EXTRA_BINARIES)
