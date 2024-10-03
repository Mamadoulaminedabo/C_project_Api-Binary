/**
 * @file mystery.c
 * @brief Suppression des espaces au début et à la fin des chaînes de caractères.
 *
 * Ce programme lit des lignes de texte depuis l'entrée standard (stdin), supprime les espaces
 * au début et à la fin de chaque ligne, puis affiche les lignes nettoyées.
 * 
 * Les principales fonctionnalités incluent :
 * - Suppression des espaces au début d'une chaîne de caractères.
 * - Suppression des espaces à la fin d'une chaîne de caractères.
 * - Nettoyage complet d'une chaîne en supprimant les espaces en début et en fin.
 * 
 * Fonctionnalités détaillées :
 * - `supprimerEspacesDebut` : Déplace le pointeur le long de la chaîne pour ignorer les espaces
 *   au début.
 * - `supprimerEspacesFin` : Parcourt la chaîne depuis la fin pour ignorer les espaces à la fin
 *   et ajuste le caractère de fin de chaîne.
 * - `nettoyerChaine` : Combine les deux fonctions précédentes pour nettoyer complètement une chaîne.
 * 
 * Auteur : Mamadou Lamine Dabo
 * Date : 2024-03-10
 */
#include <ctype.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

/**
 * @brief Supprime les espaces au début d'une chaîne de caractères.
 * 
 * Cette fonction se déplace le long de la chaîne en ignorant les espaces
 * au début. Elle met à jour le pointeur pour pointer vers le premier
 * caractère non-espace.
 *
 * @param str Un double pointeur vers une chaîne de caractères. Le pointeur
 *            sera déplacé vers le premier caractère non-espace.
 */
void supprimerEspacesDebut(char **str) {
    while (isspace(**str)) {
        (*str)++;
    }
}

/**
 * @brief Supprime les espaces à la fin d'une chaîne de caractères.
 * 
 * Cette fonction se déplace depuis la fin de la chaîne de caractères en
 * remontant vers le début jusqu'à trouver le premier caractère non-espace.
 * Elle ajuste la chaîne en ajoutant un caractère de fin '\0' après le dernier
 * caractère non-espace.
 *
 * @param str Un pointeur vers la chaîne de caractères à traiter.
 */
void supprimerEspacesFin(char *str) {
    if (str == NULL) return; // Vérifie si le pointeur est valide

    size_t len = strlen(str);
    if (len == 0) return; // Gère les chaînes vides

    char *fin = str + len - 1;

    // Déplace fin jusqu'à ce qu'il pointe sur un caractère non-espace
    while (fin >= str && isspace(*fin)) {
        fin--;
    }
    *(fin + 1) = '\0'; // Marque la fin de la chaîne sans espaces
}

/**
 * @brief Nettoie une chaîne en supprimant les espaces au début et à la fin.
 * 
 * Cette fonction appelle les fonctions pour supprimer les espaces au début
 * et à la fin d'une chaîne de caractères. Si des espaces sont supprimés au
 * début, elle décale la chaîne pour aligner le texte.
 *
 * @param str Un pointeur vers la chaîne de caractères à traiter.
 */
void nettoyerChaine(char *str) {
    char *debut = str;

    // Supprimer les espaces au début
    supprimerEspacesDebut(&debut);

    // Si la chaîne a été décalée, on la réajuste
    if (debut != str) {
        memmove(str, debut, strlen(debut) + 1); // Décale la chaîne à gauche
    }

    // Supprimer les espaces à la fin
    supprimerEspacesFin(str);
}

/**
 * @brief Point d'entrée du programme.
 *  
 * @return Retourne EXIT_SUCCESS (0) en cas de succès.
 */
int main(void) {
    char buffer[4096];

    // Lire les chaînes ligne par ligne et les traiter
    while (fgets(buffer, sizeof(buffer), stdin)) {
        nettoyerChaine(buffer); // Supprimer les espaces
        puts(buffer); // Afficher la chaîne traitée
    }

    return EXIT_SUCCESS; // Indique un succès
}