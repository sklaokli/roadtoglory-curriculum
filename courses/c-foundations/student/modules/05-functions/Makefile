PROGRAMS := bin/ticket-booth
BONUS_PROGRAM := $(if $(wildcard src/05-workshop-packs.c),bin/workshop-packs)
TEST_OBJECTS := build/01-fare-function.o build/02-ticket-printer.o build/03-receipt-function.o

HARNESS ?= $(if $(wildcard ../../support/module.mk),../../support,../../../../../harness/c)
include $(HARNESS)/module.mk

bin/ticket-booth: build/04-ticket-booth.o $(TEST_OBJECTS)
bin/workshop-packs: build/05-workshop-packs.o
