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
 * Date : 2024-04-27
 */
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>


int validerArguments(int argc, char *argv[]) {
   if (argc != 2) {
      fprintf(stderr, "Erreur : exactement un argument doit être fourni.\n");
      return EXIT_FAILURE;
   }

   char *finConversion;
   errno = 0;
   long valeurEntree = strtol(argv[1], &finConversion, 10);

   if (errno != 0 || *finConversion != '\0') {
      fprintf(stderr, "Erreur : l'argument doit être un entier compris entre 0 et 1000.\n");
      return EXIT_FAILURE;
   }

   if (valeurEntree < 0 || valeurEntree > 1000) {
      fprintf(stderr, "Erreur : l'argument doit être un entier compris entre 0 et 1000.\n");
      return EXIT_FAILURE;
   }

   return (int)valeurEntree;
}

/**
 * @brief Convertit un entier non signé en binaire et l'affiche.
 *
 * Cette fonction utilise la récursion pour diviser l'entier par 2 et afficher les
 * bits de sa représentation binaire, du bit de poids fort au bit de poids faible.
 *
 * @param entier_lu L'entier à convertir en binaire.
 */
void convertir_entier_en_binaire(unsigned int entier_lu) {
   if (entier_lu > 1) {
      convertir_entier_en_binaire(entier_lu / 2);  // Appel récursif avec la partie entière de la division par 2
   }
   printf("%d", entier_lu % 2);  // Affiche le bit de poids faible
}

/**
 * @brief Point d'entrée du programme.
 *
 * Ce programme attend un argument de la ligne de commande représentant un entier
 * compris entre 0 et 1000. Il convertit cet entier en binaire et affiche le résultat.
 * Si l'argument est manquant ou invalide (hors de la plage [0, 1000] ou non numérique),
 * une erreur est signalée, et le programme retourne EXIT_FAILURE.
 *
 * @param argc Nombre d'arguments passés en ligne de commande.
 * @param argv Tableau de chaînes de caractères contenant les arguments.
 * @return Retourne EXIT_SUCCESS (0) en cas de succès, EXIT_FAILURE (1) en cas d'erreur.
 */
int main(int argc, char *argv[]) {
   int entier = validerArguments(argc, argv);
   if (entier == EXIT_FAILURE) {
      return EXIT_FAILURE;
   }
   convertir_entier_en_binaire(entier);
   printf("\n");
   return EXIT_SUCCESS;
}
