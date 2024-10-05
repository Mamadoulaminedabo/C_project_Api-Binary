#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

#define LONG_NOM_PAYS 100
#define LONG_CODE_PAYS 3 // accord
#define LONG_NOM_VILLE 150
#define MAX_VILLES 30000 // accord
#define MAX_PAYS 350
#define MAX_TOKENS 20
#define FORMAT_TITRE "%6s   %-20.20s %-20.20s %12s\n"
#define FORMAT_COLONNES "%6d   %-20.20s %-20.20s %12u\n"
#define ERROR_MESSAGE "Nombre d'arguments invalide\n\
Usage: %s <NUMBER OF CITIES>\n\n\
Display a table of the n most populous cities on stdout.\n\
The number of cities must not exceed 5000.\n\n\
If no argument is provided, the program prints this help and exits.\n\n\
Program parameters :\n\n\
  NUMBER OF CITIES        Number of cities to print (1..5000)\n"

// Définition des indices pour lirePays
enum {
   CHAMP_CODE_PAYS_PAYS = 0,
   CHAMP_NOM_PAYS_PAYS = 4
};

// Définition des indices pour lireVilles
enum {
   CHAMP_NOM_VILLE = 2,
   CHAMP_CODE_PAYS_VILLE = 8,
   CHAMP_POPULATION = 14
};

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

const struct Ville VILLE_BIDON = {"??", 0, {"??", "??"}};

// Prototypes des fonctions
int validerNombreArguments(int argc, char *argv[], int *nombreVillesAAfficher);
int validerNombreVilles(char *arg, int *nombreVilles);
int lirePays(struct Pays *pays, int *nbPays);
int lireVilles(struct Ville *villes, int *nbVilles, struct Pays *pays, int nbPays);
int traiterLignePays(char *ligne, struct Pays *pays);
int traiterLigneVille(char *ligne, struct Ville *ville, struct Pays *pays, int nbPays);
int validerChamps(char *tokens[], int nbTokens, const int indicesRequis[], const char *messagesErreur[], int nombreChamps);
int trouverPaysParCode(const struct Pays *pays, int nbPays, const char *codePays);
int chargerDonnees(struct Pays *pays, int *nbPays, struct Ville *villes, int *nbVilles);
int split_line(char *ligne, const char *delim, char *tokens[], int max_tokens);
int partition(struct Ville *villes, int left, int right);
long convertirEnEntier(const char *str);
void afficherVilles(struct Ville *villes, int nombreVillesAAfficher);
void quicksort(struct Ville *villes, int bas, int haut);
void copierChaine(char *dest, const char *src, size_t taille_dest);
FILE* ouvrirFichier(const char *nomFichier, const char *mode);



int main(int argc, char *argv[]) {

   int nombreVillesAAfficher; // Déclaration de la variable

   if (validerNombreArguments(argc, argv, &nombreVillesAAfficher) != EXIT_SUCCESS) {
      return EXIT_FAILURE;
   }

   // Lecture des pays
   struct Pays pays[MAX_PAYS];
   struct Ville villes[MAX_VILLES];
   int nbPays = 0, nbVilles = 0;
   if (chargerDonnees(pays, &nbPays, villes, &nbVilles) != EXIT_SUCCESS)
      return EXIT_FAILURE;

   // Tri des villes et ajustement du nombre à afficher
   quicksort(villes, 0, nbVilles - 1);
   if (nombreVillesAAfficher > nbVilles)
      nombreVillesAAfficher = nbVilles;

   // Affichage des villes
   afficherVilles(villes, nombreVillesAAfficher);

   return EXIT_SUCCESS;
}


int validerNombreArguments(int argc, char *argv[], int *nombreVillesAAfficher) {
   if (argc != 2) {
      fprintf(stderr, ERROR_MESSAGE, argv[0]);
      return EXIT_FAILURE;
   }
   // Validation et conversion du nombre de villes à afficher
   if (validerNombreVilles(argv[1], nombreVillesAAfficher) != EXIT_SUCCESS) {
      return EXIT_FAILURE;
   }
   return EXIT_SUCCESS;
}


int validerNombreVilles(char *arg, int *nombreVilles) {
   long valeurEntree = convertirEnEntier(arg);

   if (valeurEntree < 1 || valeurEntree > 5000) {
      printf("Nombre de villes invalide\n");
      return EXIT_FAILURE;
   }

   *nombreVilles = (int)valeurEntree;
   return EXIT_SUCCESS;
}


int chargerDonnees(struct Pays *pays, int *nbPays, struct Ville *villes, int *nbVilles) {
   if (lirePays(pays, nbPays) != EXIT_SUCCESS) {
      fprintf(stderr, "Erreur lors de la lecture des pays.\n");
      return EXIT_FAILURE;
   }
   if (lireVilles(villes, nbVilles, pays, *nbPays) != EXIT_SUCCESS) {
      fprintf(stderr, "Erreur lors de la lecture des villes.\n");
      return EXIT_FAILURE;
   }
   return EXIT_SUCCESS;
}


FILE* ouvrirFichier(const char *nomFichier, const char *mode) {
   FILE *f = fopen(nomFichier, mode);
   if (f == NULL) {
      fprintf(stderr, "Erreur lors de l'ouverture du fichier %s\n", nomFichier);
      exit(EXIT_FAILURE);
   }
   return f;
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


int validerChamps(char *tokens[], int nbTokens, const int indicesRequis[], const char *messagesErreur[], int nombreChamps) {
   for (int i = 0; i < nombreChamps; i++) {
      int index = indicesRequis[i];
      if (nbTokens <= index || tokens[index] == NULL) {
         fprintf(stderr, "Ligne ignorée : %s\n", messagesErreur[i]);
         return 0; // Indique que la validation a échoué
      }
   }
   return 1; // Validation réussie
}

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


int trouverPaysParCode(const struct Pays *pays, int nbPays, const char *codePays) {
   for (int i = 0; i < nbPays; i++) {
      if (strcmp(pays[i].code, codePays) == 0) {
         return i;  // Pays trouvé, retourner l'indice
      }
   }
   return -1;  // Pays non trouvé
}

int traiterLignePays(char *ligne, struct Pays *pays) {
   char *tokens[MAX_TOKENS];
   const int indicesRequis[] = {CHAMP_CODE_PAYS_PAYS, CHAMP_NOM_PAYS_PAYS};
   const char *messagesErreur[] = {"Code du pays manquant", "Nom du pays manquant"};
   const int nombreChamps = sizeof(indicesRequis) / sizeof(indicesRequis[0]);

   int nbTokens = split_line(ligne, "\t", tokens, MAX_TOKENS);
   if (!validerChamps(tokens, nbTokens, indicesRequis, messagesErreur, nombreChamps)) {
      return 0; // Ligne invalide
   }

   // Copier le code du pays
   copierChaine(pays->code, tokens[CHAMP_CODE_PAYS_PAYS], LONG_CODE_PAYS);

   // Copier le nom du pays
   copierChaine(pays->nom, tokens[CHAMP_NOM_PAYS_PAYS], LONG_NOM_PAYS);

   return 1; // Ligne traitée avec succès
}

int lirePays(struct Pays *pays, int *nbPays) {
   FILE *fichierPays = ouvrirFichier("countryInfo.txt", "r");
   char ligne[4096];

   while (fgets(ligne, sizeof(ligne), fichierPays) != NULL && *nbPays < MAX_PAYS) {
      if (ligne[0] != '#' && ligne[0] != '\n') {
         if (traiterLignePays(ligne, &pays[*nbPays])) {
            (*nbPays)++;
         }
      }
   }

   fclose(fichierPays);
   return EXIT_SUCCESS;
}

int traiterLigneVille(char *ligne, struct Ville *ville, struct Pays *pays, int nbPays) {
   char *tokens[MAX_TOKENS];
   const int indicesRequis[] = {CHAMP_NOM_VILLE, CHAMP_CODE_PAYS_VILLE, CHAMP_POPULATION};
   const char *messagesErreur[] = {"Nom de la ville manquant", "Code du pays manquant", "Population manquante"};
   const int nombreChamps = sizeof(indicesRequis) / sizeof(indicesRequis[0]);

   int nbTokens = split_line(ligne, "\t", tokens, MAX_TOKENS);
   if (!validerChamps(tokens, nbTokens, indicesRequis, messagesErreur, nombreChamps)) {
      return 0; // Ligne invalide
   }

   // Copier le nom de la ville
   copierChaine(ville->nom, tokens[CHAMP_NOM_VILLE], LONG_NOM_VILLE);

   // Copier le code du pays
   char codePays[LONG_CODE_PAYS];
   copierChaine(codePays, tokens[CHAMP_CODE_PAYS_VILLE], LONG_CODE_PAYS);

   // Trouver le pays correspondant
   int paysIndex = trouverPaysParCode(pays, nbPays, codePays);
   ville->pays = (paysIndex != -1) ? pays[paysIndex] : PAYS_BIDON;

   // Convertir la population
   ville->population = (unsigned int)convertirEnEntier(tokens[CHAMP_POPULATION]);

   return 1; // Ligne traitée avec succès
}

int lireVilles(struct Ville *villes, int *nbVilles, struct Pays *pays, int nbPays) {
   FILE *fichierVilles = ouvrirFichier("cities15000.txt", "r");
   char ligne[4096];

   while (fgets(ligne, sizeof(ligne), fichierVilles) != NULL && *nbVilles < MAX_VILLES) {
      if (ligne[0] != '#' && ligne[0] != '\n') {
         if (traiterLigneVille(ligne, &villes[*nbVilles], pays, nbPays)) {
            (*nbVilles)++;
         }
      }
   }

   fclose(fichierVilles);
   return EXIT_SUCCESS;
}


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
      if (villes[j].population > pivotValue) { // Tri décroissant
         i++;
         // Échanger villes[i] et villes[j]
         struct Ville temp = villes[i];
         villes[i] = villes[j];
         villes[j] = temp;
      }
   }
   // Échanger villes[i+1] et villes[right]
   struct Ville temp = villes[i + 1];
   villes[i + 1] = villes[right];
   villes[right] = temp;
   return i + 1;
}

void afficherVilles(struct Ville *villes, int nombreVillesAAfficher) {
   printf(FORMAT_TITRE, "Rang", "Nom", "Pays", "Population");
   printf("------   -------------------- -------------------- ------------\n");

   for (int i = 0; i < nombreVillesAAfficher; i++) {
      printf(FORMAT_COLONNES, i + 1, villes[i].nom, villes[i].pays.nom, villes[i].population);
   }
}
