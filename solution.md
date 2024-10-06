# Solution du travail pratique 1

## Identification

Prénom : Mamadou Lamine

Nom : DABO

Code permanent : DABM02329909

## Vérifications et état du projet

Indiquez tous les éléments qui ont été complétés dans la liste ci-bas en
insérant un `X` entre les crochets. Si un élément n'a pas été complété,
expliquez pourquoi (supprimer ce paragraphe lors de la remise).

* [X] Le nom du dépôt GitLab est exactement `a24-inf3135-tp1`
* [X] L'URL du dépôt GitLab est exactement (remplacer `utilisateur` par votre
  nom identifiant GitLab) `https://gitlab.info.uqam.ca/utilisateur/a24-inf3135-tp1`
* [X] Les utilisateurs `@correcteurs` et `dogny_g` ont accès au projet en mode
  *Developer*
* [X] Le dépôt GitLab est un *fork* de [ce
  dépôt](https://gitlab.info.uqam.ca/inf3135-sdo/a24-inf3135-tp1)
* [X] Le dépôt GitLab est **privé**
* [X] Le dépôt contient au moins un fichier `.gitignore`.
* [X] Le fichier `Makefile` permet de compiler les solutions et de générer la documentation.
* [X] Les sections incomplètes de ce fichier ont été complétées.

## Solution de la question 1 : nbinaire

### a) Compilation et exécution

**Comment compiler le programme :**

```sh
gcc -Wall -Wextra -o nbinaire nbinaire.c
```

Ou en utilisant le `Makefile` fourni :

```sh
make build
```

**Comment l’exécuter :**

```sh
./nbinaire NOMBRE
```

Où `NOMBRE` est un entier compris entre 0 et 1000 inclus.

### b) Description du programme

Le programme `nbinaire` convertit un entier décimal en sa représentation binaire. Il utilise une fonction récursive pour effectuer la conversion et affiche le résultat sur la sortie standard.

**Formats d’entrée et de sortie :**

- **Entrée :** Un entier entre 0 et 1000 passé en argument de la ligne de commande.
- **Sortie :** La représentation binaire de l’entier fourni, sans espaces ni caractères supplémentaires.

**Cas d’erreur gérés :**

- **Nombre d’arguments incorrect :** Si le nombre d’arguments est différent de 1, le programme affiche sur le canal d’erreur standard (stderr) :
  
  ```
  error: Exactly one argument must be provided
  ```

- **Argument invalide :** Si l’argument n’est pas un entier valide ou n’est pas dans l’intervalle [0, 1000], le programme affiche :

  ```
  error: The argument must be an integer between 0 and 1000
  ```

- **Codes de retour :**
  - `EXIT_SUCCESS` (0) en cas de succès.
  - `EXIT_FAILURE` (1) en cas d’erreur.

### c) Qualité du code

Le code source est structuré avec des fonctions bien définies et documentées :

- `int validerArguments(int argc, char *argv[])` : Valide les arguments passés en ligne de commande.
- `void convertirEntier(unsigned int entier)` : Convertit l’entier en binaire et affiche le résultat.

Chaque fonction est accompagnée de commentaires détaillés (docstrings) décrivant les paramètres et les valeurs de retour. Le code est bien indenté et utilise des identifiants pertinents.

### d) Exemples d’utilisation

**Conversion réussie :**

```sh
./nbinaire 10
```

**Sortie :**

```
1010
```

**Conversion de zéro :**

```sh
./nbinaire 0
```

**Sortie :**

```
0
```

**Erreur : pas d’argument fourni**

```sh
./nbinaire
```

**Sortie (stderr) :**

```
error: Exactly one argument must be provided
```

**Erreur : argument invalide**

```sh
./nbinaire 2000
```

**Sortie (stderr) :**

```
error: The argument must be an integer between 0 and 1000
```

**Erreur : argument non numérique**

```sh
./nbinaire abc
```

**Sortie (stderr) :**

```
error: The argument must be an integer between 0 and 1000
```

## Solution de la question 2 : mystery

### a) Description du comportement

Le programme `mystery` lit des lignes de texte depuis l’entrée standard (stdin), supprime les espaces en début et en fin de chaque ligne, puis affiche les lignes sans espaces sur la sortie standard (stdout).

### b) Compilation et exécution

**Comment compiler le programme :**

```sh
gcc -Wall -Wextra -o mystery mystery.c
```

Ou avec le `Makefile` :

```sh
make build
```

**Comment l’exécuter :**


```sh
./mystery < input.txt > output.txt
```
Ou

```sh
./mystery < input.txt
```

Ou en mode interactif :

```sh
./mystery
```

Puis entrez les lignes à traiter, suivies de `Ctrl+D` pour terminer l’entrée.

### c) Tests et exemples d’utilisation

**Test avec une ligne simple :**

```sh
echo "   Bonjour le monde   " | ./mystery
```

**Sortie :**

```
Bonjour le monde
```

**Test avec plusieurs lignes :**

```sh
echo -e "  Ligne 1  \n   Ligne 2   \nLigne 3" | ./mystery
```

**Sortie :**

```
Ligne 1
Ligne 2
Ligne 3
```

**Test avec des lignes vides ou composées uniquement d’espaces :**

```sh
echo -e "     \n  \nTexte\n   " | ./mystery
```

**Sortie :**

```
Texte
```

**Test avec des lignes vides ou composées uniquement de tabulations :**

```sh
echo -e "\t\t\t\t\n  \nTexte\n   " | ./mystery
```

**Sortie :**

```
Texte
```

**Cas d’erreur gérés :**

- Le programme ne génère pas d’erreurs spécifiques pour les entrées vides ou invalides. Il traite chaque ligne lue en supprimant les espaces en début et en fin, y compris pour les lignes vides.

### d) Qualité du code

Le code est organisé en fonctions clairement définies :

- `void supprimerEspacesDebut(char **str)` : Supprime les espaces au début de la chaîne.
- `void supprimerEspacesFin(char *str)` : Supprime les espaces à la fin de la chaîne.
- `void nettoyerChaine(char *str)` : Applique les deux fonctions précédentes pour nettoyer la chaîne.

Chaque fonction est documentée avec des commentaires explicatifs sur les paramètres et le comportement. Le code est bien indenté, aéré et utilise des identifiants clairs.

## Solution de la question 3 : geonames

### a) Documentation et utilisation

**Comment compiler le programme :**

```sh
gcc -Wall -Wextra -o geonames geonames.c
```

Ou avec le `Makefile` :

```sh
make build
```

**Comment l’exécuter :**

Avant d’exécuter le programme, il faut télécharger les fichiers de données nécessaires en exécutant :

```sh
make download
```

Cette commande télécharge les fichiers `countryInfo.txt` et `cities15000.txt` requis pour le programme.

Puis, exécutez le programme avec :

```sh
./geonames NOMBRE_DE_VILLES
```

Où `NOMBRE_DE_VILLES` est un entier entre 1 et 5000.

### b) Description du programme

Le programme `geonames` affiche les villes les plus peuplées du monde en utilisant les données fournies par GeoNames.

**Formats d’entrée et de sortie :**

- **Entrée :** Un entier entre 1 et 5000 en argument de ligne de commande.
- **Sortie :** Un tableau formaté des villes les plus peuplées, avec leur rang, nom, pays et population.

**Cas d’erreur gérés :**

- **Nombre d’arguments incorrect :** Si le nombre d’arguments est différent de 1, le programme affiche :

  ```
  nombre arguments invalide
  Usage: ./geonames <NUMBER OF CITIES>

  Display a table of the n most populous cities on stdout.
  The number of cities must not exceed 5000.

  If no argument is provided, the program prints this help and exits.

  Program parameters :

    NUMBER OF CITIES        Number of cities to print (1..5000)
  ```

- **Argument invalide ou hors des limites :** Si l’argument n’est pas un entier dans l’intervalle [1, 5000], le programme affiche :

  ```
  nombre de ville invalide
  ```

- **Argument non numérique :** Si l’argument n’est pas un entier valide, le programme affiche :

  ```
  type argument invalide
  ```

- **Codes de retour :**
  - `EXIT_SUCCESS` (0) en cas de succès.
  - `EXIT_FAILURE` (1) pour une erreur générale.
  - `2` pour un nombre de villes invalide.
  - `3` pour un type d’argument invalide.

### c) Qualité du code

Le code est bien structuré avec des fonctions spécifiques pour chaque tâche :

- `int lirePays(struct Pays *pays, int *nbPays)` : Lit les données des pays à partir du fichier `countryInfo.txt`.
- `int lireVilles(struct Ville *villes, int *nbVilles, struct Pays *pays, int nbPays)` : Lit les données des villes à partir du fichier `cities15000.txt`.
- `void quicksort(struct Ville *villes, int left, int right)` : Trie les villes par population décroissante en utilisant l’algorithme de tri rapide.
- `void afficherVilles(struct Ville *villes, int nombreVillesAAfficher)` : Affiche les villes formatées selon le nombre spécifié.

Chaque fonction est documentée avec des commentaires explicatifs sur les paramètres, les valeurs de retour et le comportement. Le code est bien indenté, aéré et utilise des identifiants significatifs.

### d) Exemples d’utilisation

**Afficher les 10 villes les plus peuplées :**

```sh
./geonames 10
```

**Sortie :**

```
Rang     Nom                  Pays                   Population
----     ---                  ----                   ----------
   1     Shanghai             China                    22315474
   2     Beijing              China                    18960744
   3     Shenzhen             China                    17494398
   4     Guangzhou            China                    16096724
   5     Kinshasa             Democratic Republic      16000000
   6     Lagos                Nigeria                  15388000
   7     Istanbul             Turkey                   14804116
   8     Chengdu              China                    13568357
   9     Mumbai               India                    12691836
  10     Sao Paulo            Brazil                   12400232
```

**Erreur : nombre d’arguments incorrect**

```sh
./geonames
```

**Sortie (stderr) :**

```
nombre arguments invalide
Usage: ./geonames <NUMBER OF CITIES>

Display a table of the n most populous cities on stdout.
The number of cities must not exceed 5000.

If no argument is provided, the program prints this help and exits.

Program parameters :

  NUMBER OF CITIES        Number of cities to print (1..5000)
```

**Erreur : argument invalide**

```sh
./geonames -5
```

**Sortie (stderr) :**

```
nombre de ville invalide
```

**Erreur : argument non numérique**

```sh
./geonames abc
```

**Sortie (stderr) :**

```
type argument invalide
```

## Solution de la question 4 : motzkin

### a) Documentation du programme

**Comment compiler le programme :**

```sh
gcc -Wall -Wextra -o motzkin motzkin.c
```

Ou avec le `Makefile` :

```sh
make build
```

**Comment l’exécuter :**

```sh
./motzkin STEPS > STEPS.svg
```

Où `STEPS` est une chaîne composée des caractères `u`, `d`, et `r`.

### b) Description du programme

Le programme `motzkin` génère une représentation graphique (en format SVG) d’un chemin de Motzkin défini par une séquence d’étapes.

**Formats d’entrée et de sortie :**

- **Entrée :** Une chaîne d’étapes (`u`, `d`, `r`) passée en argument de ligne de commande.
  - `u` ou `U` : Pas montant (1,1).
  - `d` ou `D` : Pas descendant (1,-1).
  - `r` ou `R` : Pas horizontal (1,0).
- **Sortie :** Un fichier SVG représentant le chemin décrit par les étapes fournies.

**Cas d’erreur gérés :**

- **Nombre d’arguments incorrect :** Si le nombre d’arguments est différent de 1, le programme affiche :

  ```
  error: wrong number of arguments
  NAME
      ./motzkin - draw a Motzkin path

  SYNOPSIS
      ./motzkin STEPS

  DESCRIPTION
      Draws the Motzkin path described by STEPS
      The allowed steps are
        r or R for a (1,0) step
        u or U for a (1,1) step
        d or D for a (1,-1) step
  ```

- **Caractère invalide dans la chaîne d’étapes :** Si un caractère non reconnu est présent, le programme affiche :

  ```
  error: unrecognized step 'x'
  NAME
      ./motzkin - draw a Motzkin path

  SYNOPSIS
      ./motzkin STEPS

  DESCRIPTION
      Draws the Motzkin path described by STEPS
      The allowed steps are
        r or R for a (1,0) step
        u or U for a (1,1) step
        d or D for a (1,-1) step
  ```

- **Chemin passant sous l’axe horizontal :** Si le chemin descend en dessous de l’axe horizontal, le programme affiche :

  ```
  error: the path cannot go below the horizontal axis
  NAME
      ./motzkin - draw a Motzkin path

  SYNOPSIS
      ./motzkin STEPS

  DESCRIPTION
      Draws the Motzkin path described by STEPS
      The allowed steps are
        r or R for a (1,0) step
        u or U for a (1,1) step
        d or D for a (1,-1) step
  ```

- **Chemin ne terminant pas sur l’axe horizontal :** Si le chemin ne revient pas à la hauteur zéro à la fin, le programme affiche :

  ```
  error: the path cannot end above the horizontal axis
  NAME
      ./motzkin - draw a Motzkin path

  SYNOPSIS
      ./motzkin STEPS

  DESCRIPTION
      Draws the Motzkin path described by STEPS
      The allowed steps are
        r or R for a (1,0) step
        u or U for a (1,1) step
        d or D for a (1,-1) step
  ```

- **Chemin trop long :** Si la chaîne contient plus de 40 étapes, le programme affiche :

  ```
  error: the path cannot be wider than 40
  NAME
      ./motzkin - draw a Motzkin path

  SYNOPSIS
      ./motzkin STEPS

  DESCRIPTION
      Draws the Motzkin path described by STEPS
      The allowed steps are
        r or R for a (1,0) step
        u or U for a (1,1) step
        d or D for a (1,-1) step
  ```

### c) Qualité du code

Le programme est divisé en fonctions spécifiques pour améliorer la lisibilité et la maintenance :

- `int analyserEtapes(const char *entree, struct cheminMotzkin *chemin, const char *nomProgramme)` : Analyse la chaîne d’entrée et remplit la structure du chemin.
- `void genererSVG(const struct cheminMotzkin *chemin)` : Génère le fichier SVG en appelant les fonctions de dessin appropriées.
- **Fonctions de dessin :** `dessinerGrille`, `dessinerChemin`, `dessinerPoints`, etc.

Chaque fonction est documentée avec des commentaires expliquant les paramètres, les valeurs de retour et le comportement attendu. Le code est bien indenté, utilise des identifiants clairs et évite les valeurs magiques en utilisant des constantes définies.

### d) Exemples d’utilisation

**Générer un chemin simple :**

```sh
./motzkin urudd > urudd.svg
```

Le fichier `urudd.svg` contient le dessin du chemin correspondant.

**Générer un chemin plus complexe :**

```sh
./motzkin uuuuddddrr > uuuuddddrr.svg
```

Le fichier `uuuuddddrr.svg` contient le dessin du chemin correspondant.

**Erreur : caractère invalide**

```sh
./motzkin uxrd
```

**Sortie (stderr) :**

```
error: unrecognized step 'x'
NAME
    ./motzkin - draw a Motzkin path

SYNOPSIS
    ./motzkin STEPS

DESCRIPTION
    Draws the Motzkin path described by STEPS
    The allowed steps are
      r or R for a (1,0) step
      u or U for a (1,1) step
      d or D for a (1,-1) step
```

**Erreur : chemin passant sous l’axe horizontal**

```sh
./motzkin ddur
```

**Sortie (stderr) :**

```
error: the path cannot go below the horizontal axis
NAME
    ./motzkin - draw a Motzkin path

SYNOPSIS
    ./motzkin STEPS

DESCRIPTION
    Draws the Motzkin path described by STEPS
    The allowed steps are
      r or R for a (1,0) step
      u or U for a (1,1) step
      d or D for a (1,-1) step
```

## Conclusion

Les programmes développés répondent aux spécifications du travail pratique et respectent les bonnes pratiques de programmation. La documentation fournie pour chaque programme est claire et complète, expliquant comment compiler, exécuter, les formats d’entrée et de sortie, ainsi que les cas d’erreur gérés. Des exemples d’utilisation sont également fournis pour illustrer le fonctionnement des programmes.

Tous les 4 tests Bats passent pour les quatre programmes, confirmant leur bon fonctionnement selon les spécifications.

**Remarque :** Le code source complet n’a pas été inclus dans ce document afin de se concentrer sur les éléments demandés : compilation, exécution, formats d’entrées/sorties, cas d’erreur et exemples d’utilisation. Les fonctions clés ont été mentionnées pour illustrer la structure et la qualité du code.


## Sources

- [strtol - C Reference](https://devdocs.io/c/string/byte/strtol)
- [memmove - C Reference](https://devdocs.io/c/string/byte/memmove)
- [EXIT status - C Reference](https://en.cppreference.com/w/c/program/EXIT_status)
- [isspace - Cctype Reference](https://koor.fr/C/cctype/isspace.wp)
- [Reading from stdin with fgets - Stack Overflow](https://stackoverflow.com/questions/3919009/how-to-read-from-stdin-with-fgets)
- [Increment a pointer address and pointer value - Stack Overflow](https://stackoverflow.com/questions/8208021/how-to-increment-a-pointer-address-and-pointers-value)
- [What is size_t in C - Stack Overflow](https://stackoverflow.com/questions/2550774/what-is-size-t-in-c)
- [Structures in C - Zeste de Savoir](https://zestedesavoir.com/tutoriels/755/le-langage-c-1/1043_aggregats-memoire-et-fichiers/4279_structures/)
- [GeoNames Web Services](https://www.geonames.org/export/web-services.html)
- [strcspn - Cplusplus Reference](https://cplusplus.com/reference/cstring/strcspn/)
- [fopen - Cstdio Reference](https://koor.fr/C/cstdio/fopen.wp)
- [strcmp - C Programming Library](https://www.programiz.com/c-programming/library-function/string.h/strcmp)
- [Segmentation Fault - Stack Overflow](https://stackoverflow.com/questions/2346806/what-is-a-segmentation-fault)
- [Bats Assert GitHub Repository](https://github.com/bats-core/bats-assert)
- [Calling wget from make - Unix Stack Exchange](https://unix.stackexchange.com/questions/247445/calling-wget-from-make-based-on-a-pattern)
