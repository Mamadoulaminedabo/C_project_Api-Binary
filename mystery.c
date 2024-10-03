#include <ctype.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

void supprimerEspacesDebut(char **str) {
   while (isspace(**str)) {
      (*str)++;
   }
}

void supprimerEspacesFin(char *str) {
 if (str == NULL) return; // Vérifie si le pointeur est valide

   char *fin = str + strlen(str) - 1;

   // Déplace fin jusqu'à ce qu'il pointe sur un caractère non-espace
   while (fin >= str && isspace(*fin)) {
       fin--;
   }
   *(fin + 1) = '\0'; // Marque la fin de la chaîne
}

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


int main(void) {
   char buffer[4096];

   // Lire les chaînes ligne par ligne et les traiter
   while (fgets(buffer, sizeof(buffer), stdin)) {
      nettoyerChaine(buffer); // Supprimer les espaces
      puts(buffer); // Afficher la chaîne traitée
   }

   return EXIT_FAILURE;
}

