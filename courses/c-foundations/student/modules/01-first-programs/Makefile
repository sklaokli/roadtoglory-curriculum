PROGRAMS := bin/club-title bin/room-sign bin/seat-count bin/club-poster
BONUS_PROGRAM := $(if $(wildcard src/05-game-result.c),bin/game-result)
EXTRA_BINARIES := club-title

HARNESS ?= $(if $(wildcard ../../support/module.mk),../../support,../../../../../harness/c)
include $(HARNESS)/module.mk

bin/club-title: build/01-club-title.o
bin/room-sign: build/02-room-sign.o
bin/seat-count: build/03-seat-count.o
bin/club-poster: build/04-club-poster.o
bin/game-result: build/05-game-result.o
