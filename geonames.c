#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <string.h>


#define ERROR_MESSAGE "Nombre d'arguments invalide\n\
Usage: %s <NUMBER OF CITIES>\n\n\
Display a table of the n most populous cities on stdout.\n\
The number of cities must not exceed 5000.\n\n\
If no argument is provided, the program prints this help and exits.\n\n\
Program parameters :\n\n\
  NUMBER OF CITIES        Number of cities to print (1..5000)\n"

#define LONG_NOM_PAYS 100
#define LONG_CODE_PAYS 3
#define LONG_NOM_VILLE 150
#define MAX_VILLES 30000
#define MAX_PAYS 350

struct Pays {
    char code[LONG_CODE_PAYS]; // Code du pays (2 lettres)
    char nom[LONG_NOM_PAYS];   // Nom du pays (ASCII)
};

const struct Pays PAYS_BIDON = {"??", "??"};

struct Ville {
    char nom[LONG_NOM_VILLE]; // Nom de la ville (ASCII)
    unsigned int population;  // Population de la ville
    struct Pays pays;         // Pays de la ville
};

const struct Ville VILLE_BIDON = {"??", -1, {"??", "??"}};

// Prototypes des fonctions
long convertirEnEntier(const char *str);
FILE* ouvrirFichier(const char *nomFichier, const char *mode);
int lirePays(struct Pays *pays, int *nbPays);
int lireVilles(struct Ville *villes, int *nbVilles, struct Pays *pays, int nbPays);
void afficherVilles(struct Ville *villes, int nombreVillesAAfficher);



  // Ajout de la fonction convertirEnEntier
long convertirEnEntier(const char *str) {
    char *endptr;
    errno = 0;
    long val = strtol(str, &endptr, 10);

    if (errno != 0 || *endptr != '\0') {
        printf("Type d'argument invalide\n");
        exit(EXIT_FAILURE);
    }

    return val;
}

FILE* ouvrirFichier(const char *nomFichier, const char *mode) {
    FILE *f = fopen(nomFichier, mode);
    if (f == NULL) {
        fprintf(stderr, "Erreur lors de l'ouverture du fichier %s\n", nomFichier);
        exit(EXIT_FAILURE);
    }
    return f;
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, ERROR_MESSAGE, argv[0]);
        return EXIT_FAILURE;
    }

    long nombreVilles = convertirEnEntier(argv[1]);

    if (nombreVilles < 1 || nombreVilles > 5000) {
        printf("Nombre de villes invalide\n");
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}
