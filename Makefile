# Variables
bats=bats/bats-core/bin/bats
CC=gcc
OPTIONS= -std=c99 -DNDEBUG -Wall

# Build
# -----

build : nbinaire mystery geonames motzkin

nbinaire: nbinaire.c
	$(CC) $(OPTIONS) -o $@ $<
	chmod +x $@
	ls -l $@
	file $@

mystery: mystery.c
	$(CC) $(OPTIONS) -o $@ $<
	chmod +x $@
	ls -l $@
	file $@

geonames: geonames.c
	$(CC) $(OPTIONS) -o $@ $<
	chmod +x $@
	ls -l $@
	file $@

motzkin: motzkin.c
	$(CC) $(OPTIONS) -o $@ $<
	chmod +x $@
	ls -l $@
	file $@

# Test
# ----

test: test-nbinaire test-mystery test-geonames

test-nbinaire: nbinaire nbinaire.bats
	@echo "=== Test : nbinaire ==="
	ls -l ./nbinaire
	file ./nbinaire
	$(bats) nbinaire.bats

test-mystery: mystery mystery.bats
	@echo "=== Test : mystery ==="
	ls -l ./mystery
	file ./mystery
	$(bats) mystery.bats

test-geonames: geonames geonames.bats
	@echo "=== Test : geonames ==="
	ls -l ./geonames
	file ./geonames
	$(bats) geonames.bats

# Documentation
# ----