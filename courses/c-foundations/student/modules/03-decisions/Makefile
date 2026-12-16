PROGRAMS := bin/booking-decision
BONUS_PROGRAM := $(if $(wildcard src/05-library-visit.c),bin/library-visit)
TEST_OBJECTS := build/01-fare-band.o build/02-seat-check.o build/03-opening-hours.o

HARNESS ?= $(if $(wildcard ../../support/module.mk),../../support,../../../../../harness/c)
include $(HARNESS)/module.mk

bin/booking-decision: build/04-booking-decision.o $(TEST_OBJECTS)
bin/library-visit: build/05-library-visit.o
