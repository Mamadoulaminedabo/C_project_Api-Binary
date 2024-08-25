
bats=bats/bats-core/bin/bats
CC=gcc
OPTIONS= -std=c99 -DNDEBUG -Wall

# Build
# -----

build : nbinaire mystery geonames motzkin

nbinaire: nbinaire.c
	$(CC) $(OPTIONS) -o $@ $<

mystery: mystery.c
	$(CC) $(OPTIONS) -o $@ $<

geonames: geonames.c
	$(CC) $(OPTIONS) -o $@ $<

motzkin: motzkin.c
	$(CC) $(OPTIONS) -o $@ $<

# Test
# ----

test: test-nbinaire test-mystery test-geonames test-motzkin

test-nbinaire: nbinaire nbinaire.bats
	$(bats) nbinaire.bats

test-mystery: mystery mystery.bats
	$(bats) mystery.bats

test-geonames: geonames geonames.bats
	$(bats) geonames.bats
	
test-motdedyck: motzkin motzkin.bats
	$(bats) motzkin.bats
	

	
# Documentation
# ----
