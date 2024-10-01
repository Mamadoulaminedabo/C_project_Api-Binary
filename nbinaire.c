#include <stdio.h>
#include <stdlib.h>
#include <errno.h>

int main(int argc, char *argv[]) {
   // Vérification du nombre d'arguments
   if (argc != 2) {
      fprintf(stderr, "Erreur : exactement un argument doit être fourni.\n");
      return EXIT_FAILURE;
   }

   char *fin_conversion;
   errno = 0;
   long valeur_entree = strtol(argv[1], &fin_conversion, 10);

   // Vérification des erreurs de conversion
   if (errno != 0 || *fin_conversion != '\0') {
      fprintf(stderr, "Erreur : l'argument doit être un entier compris entre 0 et 1000.\n");
      return EXIT_FAILURE;
   }

   // Vérification de la plage de valeurs
   if (valeur_entree < 0 || valeur_entree > 1000) {
      fprintf(stderr, "Erreur : l'argument doit être un entier compris entre 0 et 1000.\n");
      return EXIT_FAILURE;
   }

   unsigned int entier = (unsigned int)valeur_entree;
   printf("%d",entier);
   return EXIT_SUCCESS;
}
