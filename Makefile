bats=bats/bats-core/bin/bats
CC=gcc
OPTIONS= -std=c99 -DNDEBUG -Wall

ZIP_URL = https://download.geonames.org/export/dump/cities15000.zip
ZIP_URL1= https://download.geonames.org/export/dump/countryInfo.txt
ZIP_FILE = cities15000.zip
ZIP_FILE = countryInfo.zip
BASE_DIR = .

# Cible par défaut qui déclenche toutes les étapes
all: clean $(ZIP_FILE) extract

# Télécharge le fichier ZIP après avoir supprimé l'ancien fichier s'il existe
$(ZIP_FILE):
	# Note : Utilise 'curl' à la place de 'wget' si 'wget' n'est pas installé
	curl -o $(ZIP_FILE) $(ZIP_URL)

# Extrait le contenu du fichier ZIP
extract: $(ZIP_FILE)
	unzip -o $(ZIP_FILE) -d $(BASE_DIR)
	rm -f $(ZIP_FILE)

# Nettoie les fichiers téléchargés et extraits
clean:
	@if [ -f $(ZIP_FILE) ]; then rm -f $(ZIP_FILE); fi
	@if [ -f $(BASE_DIR)/cities15000.txt ]; then rm -f $(BASE_DIR)/cities15000.txt; fi

.PHONY: all clean extract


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

test: test-nbinaire test-mystery test-geonames

test-nbinaire: nbinaire nbinaire.bats
	$(bats) nbinaire.bats

test-mystery: mystery mystery.bats
	$(bats) mystery.bats

test-geonames: geonames geonames.bats
	$(bats) geonames.bats
	
	
# Documentation
# ----
