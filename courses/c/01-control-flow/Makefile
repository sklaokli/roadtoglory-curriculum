CFLAGS ?= -std=c17 -Wall -Wextra

EXERCISES := ticket-fare number-tickets receipt
PROJECTS := $(EXERCISES) group-booking
PROGRAMS := $(addprefix bin/,$(PROJECTS))
CHECKS := $(addprefix check-,$(PROJECTS))
EXERCISE_SOURCES := src/01-ticket-fare.c src/02-number-tickets.c src/03-receipt.c

.PHONY: all check $(CHECKS) clean

all: $(PROGRAMS)

bin/ticket-fare: src/01-ticket-fare.c tests/run-ticket-fare.c
bin/number-tickets: src/02-number-tickets.c tests/run-number-tickets.c
bin/receipt: src/03-receipt.c tests/run-receipt.c
bin/group-booking: src/04-group-booking.c $(EXERCISE_SOURCES)

$(PROGRAMS): includes/ticket-booth.h | bin
	$(CC) $(CPPFLAGS) -Iincludes $(CFLAGS) $(LDFLAGS) -o $@ $(filter %.c,$^) $(LDLIBS)

bin/check: tests/check.c tests/cases.c includes/test-cases.h | bin
	$(CC) $(CPPFLAGS) -Iincludes $(CFLAGS) $(LDFLAGS) -o $@ tests/check.c tests/cases.c $(LDLIBS)

bin:
	mkdir -p $@

check: $(PROGRAMS) bin/check
	./bin/check

$(CHECKS): check-%: bin/% bin/check
	./bin/check $*

clean:
	$(RM) $(PROGRAMS) bin/check
