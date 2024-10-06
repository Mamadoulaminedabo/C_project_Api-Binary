/*
 * @file motzkin.c
 * @brief Dessine un chemin de Motzkin sous forme d'image SVG.
 *
 * Ce programme génère un chemin de Motzkin basé sur une chaîne d'étapes fournie en argument
 * et produit une image SVG représentant ce chemin.
 *
 * Compilation :
 *   gcc -Wall -Wextra -o motzkin motzkin.c
 *
 * Utilisation :
 *   ./motzkin STEPS > output.svg
 *
 * Description :
 *   Génère le chemin de Motzkin décrit par STEPS.
 *   Les étapes autorisées sont :
 *     r ou R pour un pas (1,0)
 *     u ou U pour un pas (1,1)
 *     d ou D pour un pas (1,-1)
 *
 * Exemples :
 *   ./motzkin urudd > urudd.svg
 *   ./motzkin uuuuddddrr > uuuuddddrr.svg
 *
 * Gestion des erreurs :
 *   En cas d'entrée invalide, le programme affiche un message d'erreur et l'usage.
 *
 * Auteur : Mamadou Lamine Dabo
 * Date : 2024-05-10
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define LARGEUR_MAXIMALE 40   // Largeur maximale du chemin
#define ECHELLE 100           // Échelle pour le SVG (taille d'un pas)
#define RAYON_POINT 7         // Rayon des points dans le SVG

// La chaîne d'utilisation du programme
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

// Définition des pas possibles
enum etape {
    droite, // Déplacement à droite (1,0)
    haut,   // Déplacement en haut à droite (1,1)
    bas     // Déplacement en bas à droite (1,-1)
};

// Structure représentant un chemin de Motzkin
struct cheminMotzkin {
    unsigned int largeur;                  // Largeur du chemin (nombre de pas)
    unsigned int hauteur;                  // Hauteur maximale du chemin
    enum etape etapes[LARGEUR_MAXIMALE];   // Tableau des pas
};

// Prototypes des fonctions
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

    // Analyse des étapes fournies en argument
    if (analyserEtapes(argv[1], &chemin, argv[0]) != 0) {
        // Les messages d'erreur ont déjà été affichés
        return EXIT_FAILURE;
    }

    // Génération du SVG
    genererSVG(&chemin);

    return EXIT_SUCCESS;
}

/**
 * @brief Analyse la chaîne d'entrée et remplit la structure cheminMotzkin.
 *
 * Cette fonction vérifie la validité de la chaîne d'étapes fournie,
 * met à jour la hauteur maximale atteinte et remplit le tableau des pas.
 *
 * @param entree La chaîne d'entrée des étapes.
 * @param chemin Pointeur vers la structure cheminMotzkin à remplir.
 * @param nomProgramme Le nom du programme (pour l'affichage de l'usage).
 * @return 0 en cas de succès, -1 en cas d'erreur.
 */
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

/**
 * @brief Analyse un seul caractère d'étape et met à jour les hauteurs.
 *
 * Cette fonction détermine le type de pas en fonction du caractère
 * et met à jour la hauteur actuelle et maximale.
 *
 * @param c Le caractère représentant l'étape.
 * @param hauteur Pointeur vers la hauteur actuelle.
 * @param hauteurMax Pointeur vers la hauteur maximale atteinte.
 * @param e Pointeur vers l'énumération de l'étape.
 * @param nomProgramme Le nom du programme (pour l'affichage de l'usage).
 * @return 0 en cas de succès, -1 en cas d'erreur.
 */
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

/**
 * @brief Génère la sortie SVG pour le chemin de Motzkin donné.
 *
 * Cette fonction coordonne la génération du fichier SVG en appelant
 * les fonctions appropriées pour chaque partie du dessin.
 *
 * @param chemin Pointeur vers la structure cheminMotzkin.
 */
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

/**
 * @brief Calcule les positions X et Y pour chaque point du chemin.
 *
 * Cette fonction remplit les tableaux positionsX et positionsY
 * en fonction des étapes du chemin.
 *
 * @param chemin Pointeur vers la structure cheminMotzkin.
 * @param positionsX Tableau des positions X à remplir.
 * @param positionsY Tableau des positions Y à remplir.
 */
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

/**
 * @brief Imprime l'en-tête du fichier SVG.
 *
 * @param largeurSVG Largeur du SVG.
 * @param hauteurSVG Hauteur du SVG.
 */
void imprimerEnTeteSVG(int largeurSVG, int hauteurSVG) {
    printf("<?xml version=\"1.0\"?>\n");
    printf("<svg width=\"%d\" height=\"%d\" viewBox=\"-8 -8 %d %d\" xmlns=\"http://www.w3.org/2000/svg\">\n",
           largeurSVG + 16, hauteurSVG + 16, largeurSVG + 16, hauteurSVG + 16);
}

/**
 * @brief Dessine le fond blanc du SVG.
 *
 * @param largeurSVG Largeur du SVG.
 * @param hauteurSVG Hauteur du SVG.
 */
void dessinerFond(int largeurSVG, int hauteurSVG) {
    printf("  <rect width=\"%d\" height=\"%d\" fill=\"white\"/>\n", largeurSVG, hauteurSVG);
}

/**
 * @brief Dessine la grille de fond du SVG.
 *
 * @param largeurSVG Largeur du SVG.
 * @param hauteurSVG Hauteur du SVG.
 */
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

/**
 * @brief Dessine le chemin de Motzkin.
 *
 * @param chemin Pointeur vers la structure cheminMotzkin.
 * @param positionsX Tableau des positions X.
 * @param positionsY Tableau des positions Y.
 */
void dessinerChemin(const struct cheminMotzkin *chemin, int positionsX[], int positionsY[]) {
    printf("  <g id=\"path\">\n");
    for (unsigned int i = 0; i < chemin->largeur; i++) {
        printf("    <line x1=\"%d\" y1=\"%d\" x2=\"%d\" y2=\"%d\" stroke=\"red\" stroke-width=\"3\"/>\n",
               positionsX[i], positionsY[i], positionsX[i + 1], positionsY[i + 1]);
    }
    printf("  </g>\n");
}

/**
 * @brief Dessine les points du chemin.
 *
 * @param chemin Pointeur vers la structure cheminMotzkin.
 * @param positionsX Tableau des positions X.
 * @param positionsY Tableau des positions Y.
 */
void dessinerPoints(const struct cheminMotzkin *chemin, int positionsX[], int positionsY[]) {
    printf("  <g id=\"points\">\n");
    for (unsigned int i = 0; i <= chemin->largeur; i++) {
        printf("    <circle cx=\"%d\" cy=\"%d\" r=\"%d\" fill=\"blue\"/>\n",
               positionsX[i], positionsY[i], RAYON_POINT);
    }
    printf("  </g>\n");
}

/**
 * @brief Imprime la fin du fichier SVG.
 */
void imprimerPiedSVG() {
    printf("</svg>\n");
}