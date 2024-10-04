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

int split_line(char *ligne, const char *delim, char *tokens[], int max_tokens) {
    int i = 0;
    char *ptr = ligne;

    while (i < max_tokens - 1 && (tokens[i] = strsep(&ptr, delim)) != NULL) {
        i++;
    }
    tokens[i] = NULL; // Terminer le tableau de tokens par NULL
    return i;
}

void copierChaine(char *dest, const char *src, size_t taille_dest) {
    strncpy(dest, src, taille_dest - 1);
    dest[taille_dest - 1] = '\0';
}

int lirePays(struct Pays *pays, int *nbPays) {
    FILE *fichierPays = ouvrirFichier("countryInfo.txt", "r");
    char ligne[4096];

    while (fgets(ligne, sizeof(ligne), fichierPays) != NULL && *nbPays < MAX_PAYS) {
        if (ligne[0] != '#' && ligne[0] != '\n') {
            char *tokens[MAX_TOKENS];
            int nbTokens = split_line(ligne, "\t", tokens, MAX_TOKENS);
            if (nbTokens > 4) {
                copierChaine(pays[*nbPays].code, tokens[0], LONG_CODE_PAYS);
                copierChaine(pays[*nbPays].nom, tokens[4], LONG_NOM_PAYS);
                (*nbPays)++;
            }
        }
    }

    fclose(fichierPays);
    return EXIT_SUCCESS;
}

int trouverPaysParCode(const struct Pays *pays, int nbPays, const char *codePays) {
    for (int i = 0; i < nbPays; i++) {
        if (strcmp(pays[i].code, codePays) == 0) {
            return i;  // Pays trouvé, retourner l'indice
        }
    }
    return -1;  // Pays non trouvé
}

int lireVilles(struct Ville *villes, int *nbVilles, struct Pays *pays, int nbPays) {
    FILE *fichierVilles = ouvrirFichier("cities15000.txt", "r");
    char ligne[4096];

    while (fgets(ligne, sizeof(ligne), fichierVilles) != NULL && *nbVilles < MAX_VILLES) {
        if (ligne[0] != '#' && ligne[0] != '\n') {
            char *tokens[MAX_TOKENS];
            int nbTokens = split_line(ligne, "\t", tokens, MAX_TOKENS);
            if (nbTokens > 14) {
                copierChaine(villes[*nbVilles].nom, tokens[2], LONG_NOM_VILLE);
                char codePays[LONG_CODE_PAYS];
                copierChaine(codePays, tokens[8], LONG_CODE_PAYS);
                int paysIndex = trouverPaysParCode(pays, nbPays, codePays);
                villes[*nbVilles].pays = (paysIndex != -1) ? pays[paysIndex] : PAYS_BIDON;
                villes[*nbVilles].population = (unsigned int) strtoul(tokens[14], NULL, 10);
                (*nbVilles)++;
            }
        }
    }

    fclose(fichierVilles);
    return EXIT_SUCCESS;
}


// partitionner(tableau T, entier premier, entier dernier, entier pivot)
//     échanger T[pivot] et T[dernier]  // échange le pivot avec le dernier du tableau , le pivot devient le dernier du tableau
//     j := premier
//     pour i de premier à dernier - 1 // la boucle se termine quand i = (dernier élément du tableau).
//         si T[i] <= T[dernier] alors
//             échanger T[i] et T[j]
//             j := j + 1
//     échanger T[dernier] et T[j]
//     renvoyer j

// tri_rapide(tableau T, entier premier, entier dernier)
//         si premier < dernier alors
//             pivot := choix_pivot(T, premier, dernier)
//             pivot := partitionner(T, premier, dernier, pivot)
//             tri_rapide(T, premier, pivot-1)
//             tri_rapide(T, pivot+1, dernier)

void quicksort(struct Ville *villes, int left, int right) {
    if (left < right) {
        int pivotIndex = partition(villes, left, right);
        quicksort(villes, left, pivotIndex - 1);
        quicksort(villes, pivotIndex + 1, right);
    }
}

int partition(struct Ville *villes, int left, int right) {
    unsigned int pivotValue = villes[right].population;
    int i = left - 1;

    for (int j = left; j < right; j++) {
        if (villes[j].population > pivotValue) {
            i++;
            struct Ville temp = villes[i];
            villes[i] = villes[j];
            villes[j] = temp;
        }
    }
    struct Ville temp = villes[i + 1];
    villes[i + 1] = villes[right];
    villes[right] = temp;
    return i + 1;
}