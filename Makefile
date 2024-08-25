
bats=bats/bats-core/bin/bats
CC=gcc


# Build
# -----

build : nbinaire mystery geonames motzkin

nbinaire: nbinaire.c
	$(CC) -o $@ $<

mystery: mystery.c
	$(CC) -o $@ $<

geonames: geonames.c
	$(CC) -o $@ $<

motzkin: motzkin.c
	$(CC) -o $@ $<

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
