PROGRAMS := bin/club-check-in
BONUS_PROGRAM := $(if $(wildcard src/05-study-clock.c),bin/study-clock)
TEST_OBJECTS := build/01-head-count.o build/02-activity-total.o build/03-team-size.o

include ../support/arc.mk

bin/club-check-in: build/04-club-check-in.o $(TEST_OBJECTS)
bin/study-clock: build/05-study-clock.o
