#include <stdio.h>
#include <stdlib.h>

#define MAX_LARGEUR 40
#define USAGE "NAME\n\
    %s - draw a Motzkin path\n\
\n\
SYNOPSIS\n\
    %s STEPS\n\
\n\
DESCRIPTION\n\
    Draws the Motzkin path described by STEPS\n\
    The allowed steps are\n\
      r or R for a (1,0) step\n\
      u or U for a (1,1) step\n\
      d or D for a (1,-1) step\n"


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
void genererSVG(const struct cheminMotzkin *chemin);


int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "error: wrong number of arguments\n");
        fprintf(stderr, USAGE, argv[0], argv[0]);
        return EXIT_FAILURE;
    }
    struct cheminMotzkin chemin;
    if (analyserÉtapes(argv[1], &chemin) != 0) {
        // Erreur déjà affichée
        return EXIT_FAILURE;
    }
    // Générer le SVG (sera implémenté plus tard)
    genererSVG(&chemin);

    return EXIT_SUCCESS;
}

int analyserEtapes(const char *entree, struct cheminMotzkin *chemin, const char *nomProgramme) {
   size_t longueur = strlen(entree);
    if (longueur > LARGEUR_MAXIMALE) {
        fprintf(stderr, "error: the path cannot be wider than %d\n", LARGEUR_MAXIMALE);
        fprintf(stderr, USAGE, nomProgramme, nomProgramme);
        return -1;
    }

    unsigned int hauteurActuelle = 0;      // Hauteur actuelle du chemin
    unsigned int hauteurMaximale = 0;      // Hauteur maximale atteinte

    for (size_t i = 0; i < longueur; i++) {
        enum etape etapeActuelle;
        if (analyserUneEtape(entree[i], &hauteurActuelle, &hauteurMaximale, &etapeActuelle, nomProgramme) != 0) {
            return -1; // Erreur déjà affichée
        }
        chemin->etapes[i] = etapeActuelle;
    }

    if (hauteurActuelle != 0) {
        fprintf(stderr, "error: the path cannot end above the horizontal axis\n");
        fprintf(stderr, USAGE, nomProgramme, nomProgramme);
        return -1;
    }

    chemin->largeur = longueur;
    chemin->hauteur = hauteurMaximale;
    return 0;
}


int analyserUneEtape(char c, unsigned int *hauteur, unsigned int *hauteurMax, enum etape *e, const char *nomProgramme) {
    switch (c) {
        case 'r':
        case 'R':
            *e = droite;
            break;
        case 'u':
        case 'U':
            *e = haut;
            (*hauteur)++;
            if (*hauteur > *hauteurMax)
                *hauteurMax = *hauteur;
            break;
        case 'd':
        case 'D':
            if (*hauteur == 0) {
                fprintf(stderr, "error: the path cannot go below the horizontal axis\n");
                fprintf(stderr, USAGE, nomProgramme, nomProgramme);
                return -1;
            }
            *e = bas;
            (*hauteur)--;
            break;
        default:
            fprintf(stderr, "error: unrecognized step '%c'\n", c);
            fprintf(stderr, USAGE, nomProgramme, nomProgramme);
            exit(EXIT_FAILURE);
    }
    return 0;
}

void genererSVG(const struct cheminMotzkin *chemin) {
    int xPositions[MAX_LARGEUR + 1];
    int yPositions[MAX_LARGEUR + 1];
    int hauteurActuelle = 0;

    xPositions[0] = 0;
    yPositions[0] = 0;

    for (unsigned int i = 0; i < chemin->largeur; i++) {
        xPositions[i + 1] = xPositions[i] + 1;

        switch (chemin->étapes[i]) {
            case DROITE:
                yPositions[i + 1] = yPositions[i];
                break;
            case HAUT:
                hauteurActuelle++;
                yPositions[i + 1] = yPositions[i] + 1;
                break;
            case BAS:
                hauteurActuelle--;
                yPositions[i + 1] = yPositions[i] - 1;
                break;
        }
    }
printf("<svg xmlns=\"http://www.w3.org/2000/svg\" version=\"1.1\">\n");
    printf("<polyline points=\"");
    for (unsigned int i = 0; i <= chemin->largeur; i++) {
        printf("%d,%d ", xPositions[i], yPositions[i]);
    }
    printf("\" style=\"fill:none;stroke:red;stroke-width:2\"/>\n");
    // Dessin des points
    for (unsigned int i = 0; i <= chemin->largeur; i++) {
        printf("<circle cx=\"%d\" cy=\"%d\" r=\"0.1\" fill=\"blue\"/>\n", xPositions[i], yPositions[i]);
    }
    printf("</svg>\n");
}