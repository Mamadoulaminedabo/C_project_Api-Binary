/**
 * @file int_to_binary.c
 * @brief Conversion d'un nombre entier en représentation binaire.
 *
 * Ce programme prend un entier en entrée via la ligne de commande et le convertit
 * en sa représentation binaire en utilisant la méthode de division par 2.
 * La conversion est réalisée de manière récursive, en affichant les bits un par un
 * dans le bon ordre (binaire).
 * 
 * Ce programme accepte un entier compris entre 0 et 1000. Si l'argument donné ne
 * respecte pas cette contrainte ou si le format n'est pas correct, une erreur est 
 * affichée, et le programme se termine avec un code d'échec.
 *
 * Auteur : Mamadou Lamine Dabo
 * Date : 2024-01-10
 */

#include <stdio.h>
#include <stdlib.h>
#include <errno.h>

#define EXIT_FUNCTION -1

// Prototypes des fonctions
int validerArguments(int argc, char *argv[]);
void convertirEntier(unsigned int entier);

/**
 * @brief Valide les arguments passés en ligne de commande.
 *
 * Cette fonction vérifie qu'un seul argument est fourni et qu'il est compris
 * entre 0 et 1000. Si l'argument n'est pas valide, une erreur est affichée
 * et le programme retourne EXIT_FAILURE.
 *
 * @param argc Le nombre d'arguments passés en ligne de commande.
 * @param argv Le tableau contenant les arguments.
 * @return Retourne l'entier lu en cas de succès, ou EXIT_FAILURE en cas d'erreur.
 */
int validerArguments(int argc, char *argv[]) {
   if (argc != 2) {
      fprintf(stderr, "error: Exactly one argument must be provided.\n");
      return EXIT_FUNCTION;
   }

   char *finConversion;
   errno = 0;
   long valeurEntree= strtol(argv[1], &finConversion, 10);

   if (errno != 0 || *finConversion != '\0') {
      fprintf(stderr, "error: The argument must be an integer between 0 and 1000.\n");
      return EXIT_FUNCTION;
   }

   if (valeurEntree < 0 || valeurEntree > 1000) {
      fprintf(stderr, "error: The argument must be an integer between 0 and 1000.\n");
      return EXIT_FUNCTION;
   }

   return (int)valeurEntree;
}

/**
 * @brief Convertit un entier en binaire et affiche la valeur binaire.
 *
 * Cette fonction utilise la récursion pour convertir l'entier en sa représentation
 * binaire et afficher le résultat en binaire.
 *
 * @param entier L'entier à convertir en binaire.
 */
void convertirEntier(unsigned int entier) {
   if (entier > 1) {
      convertirEntier(entier / 2);
   }
   printf("%d", entier % 2);
}

/**
 * @brief Point d'entrée du programme.
 * 
 * @param argc Nombre d'arguments passés en ligne de commande.
 * @param argv Tableau de chaînes de caractères contenant les arguments.
 * @return Retourne EXIT_SUCCESS (0) en cas de succès, EXIT_FAILURE (1) en cas d'erreur.
 */

int main(int argc, char *argv[]) {
   int entier = validerArguments(argc, argv);
   if (entier == EXIT_FUNCTION) {
      return EXIT_FAILURE;
   }

   convertirEntier((unsigned int) entier);
   printf("\n");
   return 0;
}
