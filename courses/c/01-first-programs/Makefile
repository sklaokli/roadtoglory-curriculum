PROGRAMS := bin/club-title bin/room-sign bin/seat-count bin/club-poster
BONUS_PROGRAM := $(if $(wildcard src/05-bonus-game-result.c),bin/bonus-game-result)
EXTRA_BINARIES := club-title

include ../support/arc.mk

bin/club-title: build/01-club-title.o
bin/room-sign: build/02-room-sign.o
bin/seat-count: build/03-seat-count.o
bin/club-poster: build/04-club-poster.o
bin/bonus-game-result: build/05-bonus-game-result.o
