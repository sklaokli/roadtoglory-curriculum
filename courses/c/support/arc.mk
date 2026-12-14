.DEFAULT_GOAL := all

CFLAGS ?= -std=c17 -Wall -Wextra -Werror
SUPPORT := ../support
HEADERS := $(wildcard include/*.h) $(SUPPORT)/test-runner.h

.PHONY: all test clean fclean

all: test

test: $(PROGRAMS) build/tests
	@bonus=; \
	if test -n "$(BONUS_PROGRAM)" && $(MAKE) --no-print-directory -s "$(BONUS_PROGRAM)"; then \
		bonus=--bonus; \
	fi; \
	./build/tests $$bonus

$(PROGRAMS) $(BONUS_PROGRAM): | bin
	@printf '  LINK %s\n' "$@"
	@$(CC) $(LDFLAGS) -o $@ $^ $(LDLIBS)

build/%.o: src/%.c $(HEADERS) | build
	@printf '  CC   %s\n' "$<"
	@$(CC) $(CPPFLAGS) -Iinclude $(CFLAGS) -c -o $@ $<

build/tests: $(wildcard tests/tests-*.c) $(SUPPORT)/check.c $(HEADERS) | build
	@printf '  LINK %s\n' "$@"
	@$(CC) $(CPPFLAGS) -Iinclude -I$(SUPPORT) $(CFLAGS) $(LDFLAGS) -o $@ $(filter %.c,$^) $(LDLIBS)

bin build:
	@mkdir -p $@

clean:
	$(RM) -r build

fclean: clean
	$(RM) -r bin $(EXTRA_BINARIES)
