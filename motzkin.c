#include <stdio.h>
#include <stdlib.h>

#define MAX_LARGEUR 40

enum étape {
    DROITE,
    HAUT,
    BAS
};

struct cheminMotzkin {
    unsigned int largeur;
    unsigned int hauteur;
    enum étape étapes[MAX_LARGEUR];
};

int analyserEtapes(const char *entrée, struct cheminMotzkin *chemin);
void générerSVG(const struct cheminMotzkin *chemin);


int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "error: wrong number of arguments\n");
        afficherUsage(argv[0]);
        return EXIT_FAILURE;
    }
    struct cheminMotzkin chemin;
    if (analyserÉtapes(argv[1], &chemin) != 0) {
        // Erreur déjà affichée
        return EXIT_FAILURE;
    }
    // Générer le SVG (sera implémenté plus tard)
    générerSVG(&chemin);

    return EXIT_SUCCESS;
}

void afficherUsage(const char *nomProgramme) {
    fprintf(stderr, "NAME\n");
    fprintf(stderr, "    %s - draw a Motzkin path\n", nomProgramme);
    fprintf(stderr, "\nSYNOPSIS\n");
    fprintf(stderr, "    %s STEPS\n", nomProgramme);
    fprintf(stderr, "\nDESCRIPTION\n");
    fprintf(stderr, "    Draws the Motzkin path described by STEPS\n");
    fprintf(stderr, "    The allowed steps are\n");
    fprintf(stderr, "      r or R for a (1,0) step\n");
    fprintf(stderr, "      u or U for a (1,1) step\n");
    fprintf(stderr, "      d or D for a (1,-1) step\n");
}

int analyserEtapes(const char *entrée, struct cheminMotzkin *chemin) {
       size_t longueur = strlen(entrée);
    chemin->largeur = longueur;
    chemin->hauteur = 0;

    for (size_t i = 0; i < longueur; i++) {
        char c = entrée[i];
        switch (c) {
            case 'r':
            case 'R':
                chemin->étapes[i] = DROITE;
                break;
            case 'u':
            case 'U':
                chemin->étapes[i] = HAUT;
                break;
            case 'd':
            case 'D':
                chemin->étapes[i] = BAS;
                break;
            default:
                fprintf(stderr, "error: unrecognized step '%c'\n", c);
                afficherUsage("motzkin");
                return -1;
        }
    }
    return 0;
}

void générerSVG(const struct cheminMotzkin *chemin) {
    // Génération du SVG
}