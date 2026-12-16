PROGRAMS := bin/ticket-session
BONUS_PROGRAM := $(if $(wildcard src/05-practice-tracker.c),bin/practice-tracker)
TEST_OBJECTS := build/01-number-the-tickets.o build/02-add-sales.o build/03-stop-at-closing.o

HARNESS ?= $(if $(wildcard ../../support/module.mk),../../support,../../../../../harness/c)
include $(HARNESS)/module.mk

bin/ticket-session: build/04-ticket-session.o $(TEST_OBJECTS)
bin/practice-tracker: build/05-practice-tracker.o
