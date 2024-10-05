/**
 * @file geonames.c
 * @brief Affichage des villes les plus peuplées à partir des données Geonames.
 *
 * Ce programme lit des données de pays et de villes à partir de fichiers texte,
 * trie les villes en fonction de leur population, et affiche un tableau des villes
 * les plus peuplées selon le nombre spécifié en argument.
 * 
 * ## Compilation :
 * 
 * ```bash
 * gcc -Wall -Wextra -Werror -o geonames geonames.c
 * ```
 * 
 * ## Exécution :
 * ```bash
 * make
 * ```
 * 
 * ```bash
 * ./geonames <NUMBER OF CITIES>
 * ```
 * 
 * **Exemples :**
 * 
 * Afficher les 10 villes les plus peuplées :
 * 
 * ```bash
 * ./geonames 10
 * ```
 * 
 * Afficher les 50 villes les plus peuplées :
 * 
 * ```bash
 * ./geonames 50
 * ```
 * 
 * ## Notes :
 * 
 * - La commande make doit etre executer pour lancer le telechargement des fichiers`countryInfo.txt` et `cities15000.txt`.
 * - Le nombre de villes doit être un entier entre 1 et 5000.
 * 
 * Les principales fonctionnalités incluent :
 * - Lecture des données des pays depuis le fichier "countryInfo.txt".
 * - Lecture des données des villes depuis le fichier "cities15000.txt".
 * - Traitement et validation des données lues.
 * - Tri des villes par population décroissante.
 * - Affichage formaté des villes les plus peuplées.
 * 
 * Fonctionnalités détaillées :
 * - `lirePays` : Lit et stocke les informations des pays.
 * - `lireVilles` : Lit et stocke les informations des villes en associant chaque ville à son pays.
 * - `trouverPaysParCode` : Recherche un pays par son code dans le tableau des pays.
 * - `quicksort` : Trie les villes par population décroissante en utilisant l'algorithme de tri rapide.
 * - `afficherVilles` : Affiche un tableau formaté des villes les plus peuplées.
 * - `main` : Gère le flux principal du programme, y compris la validation des arguments, le chargement des données, le tri et l'affichage.
 * 
 * Auteur : Mamadou Lamine Dabo
 * Date : 2024-04-10
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define LONG_NOM_PAYS 100
#define LONG_CODE_PAYS 3 // accord
#define LONG_NOM_VILLE 150
#define MAX_VILLES 30000 // accord
#define MAX_PAYS 350
#define MAX_TOKENS 20
#define FORMAT_TITRE "%-6s   %-20.20s %-20.20s %12s\n"
#define FORMAT_COLONNES "%4d     %-20.20s %-20.20s %12u\n"
#define ERROR_MESSAGE "nombre arguments invalide\n\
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

const struct Ville VILLE_BIDON = {"??", -1, {"??", "??"}};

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
int decouperLigne(char *ligne, const char *delim, char *tokens[], int max_tokens);
int partition(struct Ville *villes, int left, int right);
long convertirEnEntier(const char *str);
char *maStrSep(char **stringp, const char *delim);
void afficherVilles(struct Ville *villes, int nombreVillesAAfficher);
void quicksort(struct Ville *villes, int bas, int haut);
void copierChaine(char *dest, const char *src, size_t taille_dest);
FILE* ouvrirFichier(const char *nomFichier, const char *mode);


/**
 * @brief Fonction principale du programme.
 *
 * La fonction `main` est le point d'entrée du programme. Elle effectue les opérations suivantes :
 * - Valide le nombre d'arguments passés en ligne de commande.
 * - Charge les données des pays et des villes en appelant les fonctions `lirePays` et `lireVilles`.
 * - Trie les villes par population décroissante.
 * - Ajuste le nombre de villes à afficher en fonction des données disponibles.
 * - Appelle la fonction `afficherVilles` pour afficher le tableau des villes les plus peuplées.
 *
 * @param argc Nombre d'arguments passés en ligne de commande.
 * @param argv Tableau des arguments passés en ligne de commande.
 * @return int EXIT_SUCCESS si le programme s'exécute correctement, sinon EXIT_FAILURE.
 */
int main(int argc, char *argv[]) {

   int nombreVillesAAfficher; // Déclaration de la variable

   if (validerNombreArguments(argc, argv, &nombreVillesAAfficher) != EXIT_SUCCESS) {
      return EXIT_FAILURE;
   }

    // Validation et conversion du nombre de villes à afficher
   if (validerNombreVilles(argv[1], &nombreVillesAAfficher) != EXIT_SUCCESS) {
      return 2;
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

/**
 * @brief Réplique du comportement de la fonction strsep().
 *
 * Cette fonction extrait le prochain token de la chaîne pointée par *stringp,
 * en utilisant les caractères de la chaîne delim comme délimiteurs.
 * Elle modifie *stringp pour pointer après le délimiteur.
 *
 * @param stringp Double pointeur vers la chaîne source.
 * @param delim Chaîne contenant les caractères délimiteurs.
 * @return Pointeur vers le token extrait, ou NULL si la fin de la chaîne est atteinte.
 */
char *maStrSep(char **stringp, const char *delim) {
    if (stringp == NULL || delim == NULL || *stringp == NULL) {
        return NULL;
    }

    char *start = *stringp;
    char *end = start + strcspn(start, delim);

    if (*end != '\0') {
        *end = '\0';
        *stringp = end + 1;
    } else {
        *stringp = NULL;
    }

    return start;
}

/**
 * @brief Vérifie si le nombre d'arguments est valide.
 * 
 * Cette fonction s'assure que le programme reçoit exactement un argument
 * (en plus du nom du programme).
 * 
 * @param argc Nombre d'arguments passés en ligne de commande.
 * @param argv Tableau des arguments passés en ligne de commande.
 * @param nombreVillesAAfficher Pointeur vers un entier où sera stockée la valeur validée.
 * @return int EXIT_SUCCESS si le nombre d'arguments est valide, 
 *             sinon EXIT_FAILURE.
 */
int validerNombreArguments(int argc, char *argv[], int *nombreVillesAAfficher) {
   if (argc != 2) {
      fprintf(stderr, ERROR_MESSAGE, argv[0]);
      return EXIT_FAILURE;
   }
   // Validation et conversion du nombre de villes à afficher
   return EXIT_SUCCESS;
}

/**
 * @brief Valide le nombre de villes passé en argument.
 * 
 * Cette fonction convertit l'argument en entier et vérifie qu'il est
 * compris entre 1 et 5000.
 * 
 * @param arg Argument passé en ligne de commande représentant le nombre de villes.
 * @param nombreVilles Pointeur vers un entier où sera stockée la valeur validée.
 * @return int EXIT_SUCCESS si la valeur est valide, sinon EXIT_FAILURE.
 */
int validerNombreVilles(char *arg, int *nombreVilles) {
   long valeurEntree = convertirEnEntier(arg);

   if (valeurEntree < 1 || valeurEntree > 5000) {
      printf("nombre de ville invalide\n");
      return EXIT_FAILURE;
   }

   *nombreVilles = (int)valeurEntree;
   return EXIT_SUCCESS;
}

/**
 * @brief Charge les données des pays et des villes.
 * 
 * Cette fonction lit les données des pays et des villes en appelant les
 * fonctions `lirePays` et `lireVilles`. Elle gère les erreurs et retourne
 * EXIT_SUCCESS en cas de succès, sinon EXIT_FAILURE.
 * 
 * @param pays Tableau de structures Pays où les données seront stockées.
 * @param nbPays Pointeur vers un entier où sera stocké le nombre de pays lus.
 * @param villes Tableau de structures Ville où les données seront stockées.
 * @param nbVilles Pointeur vers un entier où sera stocké le nombre de villes lues.
 * @return int EXIT_SUCCESS en cas de succès, sinon EXIT_FAILURE.
 */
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

/**
 * @brief Ouvre un fichier et gère les erreurs d'ouverture.
 * 
 * Cette fonction tente d'ouvrir le fichier spécifié avec le mode donné.
 * Si l'ouverture échoue, elle affiche un message d'erreur et termine le programme.
 * 
 * @param nomFichier Le chemin vers le fichier à ouvrir.
 * @param mode Le mode d'ouverture du fichier (par exemple, "r", "w").
 * @return FILE* Pointeur vers le fichier ouvert.
 */
FILE* ouvrirFichier(const char *nomFichier, const char *mode) {
   FILE *f = fopen(nomFichier, mode);
   if (f == NULL) {
      fprintf(stderr, "Erreur lors de l'ouverture du fichier %s\n", nomFichier);
      exit(EXIT_FAILURE);
   }
   return f;
}

/**
 * @brief Découpe une ligne de texte en tokens en utilisant un délimiteur spécifié.
 *
 * Cette fonction prend une ligne de texte et la découpe en tokens en utilisant les délimiteurs
 * spécifiés. Les tokens sont stockés dans le tableau `tokens`, et la fonction renvoie le nombre
 * de tokens extraits. La fonction s'assure que le tableau de tokens se termine par un pointeur
 * NULL pour faciliter les manipulations ultérieures. Le nombre maximal de tokens est limité
 * par `max_tokens`.
 *
 * @param ligne La ligne de texte à découper.
 * @param delim Une chaîne de caractères représentant les délimiteurs à utiliser (ex : "\t").
 * @param tokens Un tableau de pointeurs où les tokens découpés seront stockés.
 * @param max_tokens La taille maximale du tableau `tokens`, pour éviter les débordements.
 * 
 * @return int Le nombre de tokens extraits de la ligne.
 */
int decouperLigne(char *ligne, const char *delim, char *tokens[], int max_tokens) {
    int i = 0;
    char *ptr = ligne;

    while (i < max_tokens - 1 && ptr != NULL) {
        tokens[i++] = maStrSep(&ptr, delim);
    }
    tokens[i] = NULL; // Terminer le tableau de tokens par NULL
    return i;
}

/**
 * @brief Copie sécurisée d'une chaîne de caractères avec terminaison par '\0'.
 *
 * Cette fonction copie la chaîne source dans la chaîne destination en s'assurant
 * de ne pas dépasser la taille maximale de la destination et en garantissant
 * la terminaison par un caractère nul.
 *
 * @param dest Pointeur vers la chaîne de destination.
 * @param src Pointeur vers la chaîne source.
 * @param taille_dest Taille maximale de la chaîne destination (y compris le '\0').
 */
void copierChaine(char *dest, const char *src, size_t taille_dest) {
   strncpy(dest, src, taille_dest - 1);
   dest[taille_dest - 1] = '\0';
}

/**
 * @brief Valide la présence des champs requis dans les tokens.
 *
 * Cette fonction vérifie que les tokens aux indices spécifiés sont présents et non NULL.
 * Si un champ requis est manquant, elle affiche le message d'erreur correspondant.
 *
 * @param tokens Le tableau des tokens de la ligne.
 * @param nbTokens Le nombre total de tokens.
 * @param indicesRequis Tableau des indices des tokens requis.
 * @param messagesErreur Tableau des messages d'erreur correspondants.
 * @param nombreChamps Le nombre de champs à vérifier.
 * @return int 1 si tous les champs sont présents, 0 sinon.
 */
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

/**
 * @brief Convertit une chaîne de caractères en entier avec gestion des erreurs.
 *
 * Cette fonction convertit une chaîne en entier en utilisant `strtol` et vérifie
 * si la conversion s'est bien passée. En cas d'erreur, elle affiche un message
 * et termine le programme.
 *
 * @param str La chaîne à convertir.
 * @return long L'entier converti.
 */
long convertirEnEntier(const char *str) {
    char *endptr;
    long val = strtol(str, &endptr, 10);

    if (*endptr != '\0') {
        printf("type argument invalide\n");
        exit(3);
    }

    return val;
}

/**
 * @brief Trouve l'indice d'un pays dans le tableau des pays à partir de son code.
 *
 * Cette fonction parcourt le tableau des pays et compare chaque code avec le
 * code fourni en paramètre. Si le pays est trouvé, l'indice est retourné.
 * Si le pays n'est pas trouvé, la fonction retourne -1.
 *
 * @param pays Tableau de pays.
 * @param nbPays Nombre de pays dans le tableau.
 * @param codePays Code du pays recherché.
 * @return L'indice du pays dans le tableau ou -1 si non trouvé.
 */
int trouverPaysParCode(const struct Pays *pays, int nbPays, const char *codePays) {
   for (int i = 0; i < nbPays; i++) {
      if (strcmp(pays[i].code, codePays) == 0) {
         return i;  // Pays trouvé, retourner l'indice
      }
   }
   return -1;  // Pays non trouvé
}

/**
 * @brief Traite une ligne du fichier des pays et remplit une structure Pays.
 *
 * @param ligne La ligne à traiter.
 * @param pays Pointeur vers la structure Pays à remplir.
 * @return int 1 si la ligne a été traitée avec succès, 0 sinon.
 */
int traiterLignePays(char *ligne, struct Pays *pays) {
   char *tokens[MAX_TOKENS];
   const int indicesRequis[] = {CHAMP_CODE_PAYS_PAYS, CHAMP_NOM_PAYS_PAYS};
   const char *messagesErreur[] = {"Code du pays manquant", "Nom du pays manquant"};
   const int nombreChamps = sizeof(indicesRequis) / sizeof(indicesRequis[0]);

  int nbTokens = decouperLigne(ligne, "\t", tokens, MAX_TOKENS);
  if (!validerChamps(tokens, nbTokens, indicesRequis, messagesErreur, nombreChamps)) {
      return 0; // Ligne invalide
   }

   // Copier le code du pays
   copierChaine(pays->code, tokens[CHAMP_CODE_PAYS_PAYS], LONG_CODE_PAYS);

   // Copier le nom du pays
   copierChaine(pays->nom, tokens[CHAMP_NOM_PAYS_PAYS], LONG_NOM_PAYS);

   return 1; // Ligne traitée avec succès
}

/**
 * @brief Lit les données des pays depuis le fichier countryInfo.txt
 *
 * @param pays Tableau où stocker les pays
 * @param nbPays Pointeur sur le nombre de pays lus
 * @return int EXIT_SUCCESS en cas de succès, sinon EXIT_FAILURE.
 */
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

/**
 * @brief Traite une ligne du fichier des villes et remplit une structure Ville.
 *
 * @param ligne La ligne à traiter.
 * @param ville Pointeur vers la structure Ville à remplir.
 * @param pays Tableau des pays disponibles.
 * @param nbPays Nombre de pays dans le tableau.
 * @return int 1 si la ligne a été traitée avec succès, 0 sinon.
 */
int traiterLigneVille(char *ligne, struct Ville *ville, struct Pays *pays, int nbPays) {
   char *tokens[MAX_TOKENS];
   const int indicesRequis[] = {CHAMP_NOM_VILLE, CHAMP_CODE_PAYS_VILLE, CHAMP_POPULATION};
   const char *messagesErreur[] = {"Nom de la ville manquant", "Code du pays manquant", "Population manquante"};
   const int nombreChamps = sizeof(indicesRequis) / sizeof(indicesRequis[0]);

   int nbTokens = decouperLigne(ligne, "\t", tokens, MAX_TOKENS);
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

/**
 * @brief Lit les données des villes depuis le fichier cities15000.txt
 *
 * @param villes Tableau où stocker les villes
 * @param nbVilles Pointeur sur le nombre de villes lues
 * @param pays Tableau des pays disponibles
 * @param nbPays Nombre de pays dans le tableau
 * @return int EXIT_SUCCESS en cas de succès, sinon EXIT_FAILURE.
 */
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

/**
 * @brief Trie un tableau de villes par population décroissante en utilisant l'algorithme quicksort.
 *
 * @param villes Le tableau de villes à trier.
 * @param left L'indice de début du segment à trier.
 * @param right L'indice de fin du segment à trier.
 */
void quicksort(struct Ville *villes, int left, int right) {
   if (left < right) {
      int pivotIndex = partition(villes, left, right);
      quicksort(villes, left, pivotIndex - 1);
      quicksort(villes, pivotIndex + 1, right);
   }
}

/**
 * @brief Partitionne le tableau pour le tri rapide.
 *
 * @param villes Le tableau de villes.
 * @param left L'indice de début.
 * @param right L'indice de fin.
 * @return L'indice du pivot après partitionnement.
 */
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

/**
 * @brief Affiche les villes les plus peuplées.
 * 
 * Cette fonction affiche un tableau formaté des villes les plus peuplées.
 * 
 * @param villes Tableau des structures Ville à afficher.
 * @param nombreVillesAAfficher Nombre de villes à afficher.
 */
void afficherVilles(struct Ville *villes, int nombreVillesAAfficher) {
   printf(FORMAT_TITRE, "Rang", "Nom", "Pays", "Population");
    printf("----     ---                  ----                   ----------\n");
   for (int i = 0; i < nombreVillesAAfficher; i++) {
      printf(FORMAT_COLONNES, i + 1, villes[i].nom, villes[i].pays.nom, villes[i].population);
   }
}
