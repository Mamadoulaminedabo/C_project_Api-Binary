
bats=bats/bats-core/bin/bats
CC=gcc
OPTIONS= -std=c99 -DNDEBUG -Wall

# # URLs des fichiers à télécharger
# ZIP_URL1 = https://download.geonames.org/export/dump/cities15000.zip
# ZIP_URL2 = https://download.geonames.org/export/dump/countryInfo.txt

# # Noms des fichiers téléchargés
# ZIP_FILE1 = cities15000.zip
# ZIP_FILE2 = countryInfo.txt

# # Répertoire de base pour les téléchargements
# BASE_DIR = .

# # Cible par défaut qui déclenche toutes les étapes
# all: clean $(ZIP_FILE1) $(ZIP_FILE2) extract1 extract2

# # Télécharge le premier fichier ZIP
# $(ZIP_FILE1):
# 	curl -o $(ZIP_FILE1) $(ZIP_URL1)

# # Télécharge le deuxième fichier
# $(ZIP_FILE2):
# 	curl -o $(ZIP_FILE2) $(ZIP_URL2)

# # Extrait le contenu du premier fichier ZIP
# extract1: $(ZIP_FILE1)
# 	unzip -o $(ZIP_FILE1) -d $(BASE_DIR)
# 	rm -f $(ZIP_FILE1)

# # Extrait le contenu du deuxième fichier (dans ce cas, c'est un fichier .txt, donc pas besoin de décompression)
# extract2: $(ZIP_FILE2)
# 	# Aucune extraction nécessaire pour le fichier texte

# # Nettoie les anciens fichiers téléchargés et extraits
# clean:
# 	@if [ -f $(ZIP_FILE1) ]; then rm -f $(ZIP_FILE1); fi
# 	@if [ -f $(ZIP_FILE2) ]; then rm -f $(ZIP_FILE2); fi
# 	@if [ -f $(BASE_DIR)/cities15000.txt ]; then rm -f $(BASE_DIR)/cities15000.txt; fi
# 	@if [ -f $(BASE_DIR)/countryInfo.txt ]; then rm -f $(BASE_DIR)/countryInfo.txt; fi

# .PHONY: all clean extract1 extract2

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
