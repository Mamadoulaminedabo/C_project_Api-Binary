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

int analyserEtapes(const char *entree, struct cheminMotzkin *chemin, const char *nomProgramme);
int analyserUneEtape(char c, unsigned int *hauteur, unsigned int *hauteurMax, enum etape *e, const char *nomProgramme);
void genererSVG(const struct cheminMotzkin *chemin);
void calculerPositions(const struct cheminMotzkin *chemin, int positionsX[], int positionsY[]);
void imprimerEnTeteSVG(int largeurSVG, int hauteurSVG);
void dessinerFond(int largeurSVG, int hauteurSVG);
void dessinerGrille(int largeurSVG, int hauteurSVG);
void dessinerChemin(const struct cheminMotzkin *chemin, int positionsX[], int positionsY[]);
void dessinerPoints(const struct cheminMotzkin *chemin, int positionsX[], int positionsY[]);
void imprimerPiedSVG();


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
    int positionsX[LARGEUR_MAXIMALE + 1];
    int positionsY[LARGEUR_MAXIMALE + 1];

    calculerPositions(chemin, positionsX, positionsY);

    int largeurSVG = chemin->largeur * ECHELLE;
    int hauteurSVG = (chemin->hauteur + 1) * ECHELLE;

    imprimerEnTeteSVG(largeurSVG, hauteurSVG);
    dessinerFond(largeurSVG, hauteurSVG); // Ajout du fond blanc
    dessinerGrille(largeurSVG, hauteurSVG);
    dessinerChemin(chemin, positionsX, positionsY);
    dessinerPoints(chemin, positionsX, positionsY);
    imprimerPiedSVG();
}

 
void calculerPositions(const struct cheminMotzkin *chemin, int positionsX[], int positionsY[]) {
    int hauteurActuelle = 0; // Hauteur actuelle du chemin

    positionsX[0] = 0;
    positionsY[0] = (chemin->hauteur - hauteurActuelle) * ECHELLE;

    for (unsigned int i = 0; i < chemin->largeur; i++) {
        positionsX[i + 1] = positionsX[i] + ECHELLE;

        switch (chemin->etapes[i]) {
            case droite:
                break;
            case haut:
                hauteurActuelle++;
                break;
            case bas:
                hauteurActuelle--;
                break;
        }

        positionsY[i + 1] = (chemin->hauteur - hauteurActuelle) * ECHELLE;
    }
}

void imprimerEnTeteSVG(int largeurSVG, int hauteurSVG) {
    printf("<?xml version=\"1.0\"?>\n");
    printf("<svg width=\"%d\" height=\"%d\" viewBox=\"-8 -8 %d %d\" xmlns=\"http://www.w3.org/2000/svg\">\n",
           largeurSVG + 16, hauteurSVG + 16, largeurSVG + 16, hauteurSVG + 16);
}

void dessinerFond(int largeurSVG, int hauteurSVG) {
    printf("  <rect width=\"%d\" height=\"%d\" fill=\"white\"/>\n", largeurSVG, hauteurSVG);
}


void dessinerGrille(int largeurSVG, int hauteurSVG) {
    printf("  <g id=\"grid\">\n");
    for (int y = 0; y <= hauteurSVG; y += ECHELLE) {
        printf("    <line x1=\"0\" y1=\"%d\" x2=\"%d\" y2=\"%d\" stroke=\"lightgray\" stroke-width=\"1\"/>\n",
               y, largeurSVG, y);
    }
    for (int x = 0; x <= largeurSVG; x += ECHELLE) {
        printf("    <line x1=\"%d\" y1=\"0\" x2=\"%d\" y2=\"%d\" stroke=\"lightgray\" stroke-width=\"1\"/>\n",
               x, x, hauteurSVG);
    }
    printf("  </g>\n");
}


void dessinerChemin(const struct cheminMotzkin *chemin, int positionsX[], int positionsY[]) {
    printf("  <g id=\"path\">\n");
    for (unsigned int i = 0; i < chemin->largeur; i++) {
        printf("    <line x1=\"%d\" y1=\"%d\" x2=\"%d\" y2=\"%d\" stroke=\"red\" stroke-width=\"3\"/>\n",
               positionsX[i], positionsY[i], positionsX[i + 1], positionsY[i + 1]);
    }
    printf("  </g>\n");
}

void dessinerPoints(const struct cheminMotzkin *chemin, int positionsX[], int positionsY[]) {
    printf("  <g id=\"points\">\n");
    for (unsigned int i = 0; i <= chemin->largeur; i++) {
        printf("    <circle cx=\"%d\" cy=\"%d\" r=\"%d\" fill=\"blue\"/>\n",
               positionsX[i], positionsY[i], RAYON_POINT);
    }
    printf("  </g>\n");
}

void imprimerPiedSVG() {
    printf("</svg>\n");
}