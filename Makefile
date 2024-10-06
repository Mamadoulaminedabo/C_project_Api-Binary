# Variables
# ---------
bats = bats/bats-core/bin/bats
CC = gcc
OPTIONS = -std=c99 -DNDEBUG -Wall -Wextra -Werror

# URLs des fichiers à télécharger
ZIP_URL1 = https://download.geonames.org/export/dump/cities15000.zip
FILE_URL2 = https://download.geonames.org/export/dump/countryInfo.txt

# Noms des fichiers téléchargés
ZIP_FILE1 = cities15000.zip
FILE1 = cities15000.txt
FILE2 = countryInfo.txt

# Répertoire de base pour les téléchargements
BASE_DIR = .

# Programmes à construire
PROGS = nbinaire mystery geonames motzkin

# Fichiers Markdown et HTML pour la documentation
MD_FILES = README.md questions.md solution.md
HTML_DIR = html
HTML_FILES = $(patsubst %.md,$(HTML_DIR)/%.html,$(MD_FILES))
PANDOC = pandoc
CSS = misc/github-pandoc.css

# Cible par défaut
# ----------------
all: download build test clean

# Téléchargement et extraction
# ----------------------------
download: $(FILE1) $(FILE2)

$(ZIP_FILE1):
	@echo "Téléchargement de $(ZIP_FILE1)..."
	curl -s -o $(ZIP_FILE1) $(ZIP_URL1)

$(FILE2):
	@echo "Téléchargement de $(FILE2)..."
	curl -s -o $(FILE2) $(FILE_URL2)

$(FILE1): $(ZIP_FILE1)
	@echo "Extraction de $(ZIP_FILE1)..."
	unzip -o $(ZIP_FILE1) -d $(BASE_DIR)
	@rm -f $(ZIP_FILE1)

# Compilation
# -----------
build: $(PROGS)

nbinaire: nbinaire.c
	$(CC) $(OPTIONS) -o $@ $<

mystery: mystery.c
	$(CC) $(OPTIONS) -o $@ $<

geonames: geonames.c
	$(CC) $(OPTIONS) -o $@ $<

motzkin: motzkin.c
	$(CC) $(OPTIONS) -o $@ $<

# Génération de la documentation HTML
# -----------------------------------
html: $(HTML_FILES)

$(HTML_DIR)/%.html: %.md $(CSS) | $(HTML_DIR)
	$(PANDOC) --standalone --css $(CSS) -o $@ $<

$(HTML_DIR):
	@mkdir -p $(HTML_DIR)

# Tests
# -----
test: test-nbinaire test-mystery test-geonames test-motzkin clean

test-nbinaire: nbinaire nbinaire.bats
	@echo "Exécution des tests pour nbinaire..."
	$(bats) nbinaire.bats

test-mystery: mystery mystery.bats
	@echo "Exécution des tests pour mystery..."
	$(bats) mystery.bats

test-geonames: geonames geonames.bats $(FILE1) $(FILE2)
	@echo "Exécution des tests pour geonames..."
	$(bats) geonames.bats

test-motzkin: motzkin motzkin.bats
	@echo "Exécution des tests pour motzkin..."
	$(bats) motzkin.bats

# Nettoyage
# ---------
clean:
	@echo "Suppression des fichiers compilés et téléchargés..."
	rm -f $(PROGS)
	rm -f $(FILE1) $(FILE2)
	rm -f $(ZIP_FILE1)
	# Supprimez d'autres fichiers ou répertoires si nécessaire

# Phony Targets
# -------------
.PHONY: all download build test clean html test-nbinaire test-mystery test-geonames test-motzkin