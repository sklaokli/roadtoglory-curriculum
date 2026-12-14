PROGRAMS := bin/club-check-in
BONUS_PROGRAM := $(if $(wildcard src/09-bonus-study-clock.c),bin/bonus-study-clock)
TEST_OBJECTS := build/05-head-count.o build/06-activity-total.o build/07-team-size.o

include ../support/arc.mk

bin/club-check-in: build/08-club-check-in.o $(TEST_OBJECTS)
bin/bonus-study-clock: build/09-bonus-study-clock.o
