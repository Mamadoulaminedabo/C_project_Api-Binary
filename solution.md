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

## Solution de la question 1

a) Compilation et exécution

Comment compiler le programme :

```bash
gcc -Wall -Wextra -o nbinaire nbinaire.c
```
Ou en utilisant le Makefile fourni :

```bash
make build
```
Comment l’exécuter :

```bash
./nbinaire NOMBRE
```
où NOMBRE est un entier compris entre 0 et 1000 inclus.

b) Description du programme

Le programme nbinaire convertit un entier décimal en sa représentation binaire. Il utilise une fonction récursive pour effectuer la conversion et affiche le résultat sur la sortie standard.

Formats d’entrées et de sorties :

  • Entrée : Un entier entre 0 et 1000 passé en argument de la ligne de commande.
  • Sortie : La représentation binaire de l’entier fourni, sans espaces ni caractères supplémentaires.

Cas d’erreur gérés :

  • Si le nombre d’arguments est différent de 1, le programme affiche une erreur sur le canal standard d’erreur (stderr) :

```bash
error: Exactly one argument must be provided
```

  • Si l’argument fourni n’est pas un entier valide ou n’est pas dans l’intervalle [0, 1000], le programme affiche :

```bash
error: The argument must be an integer between 0 and 1000
```

  • Codes de retour :
  • EXIT_SUCCESS (0) en cas de succès.
  • EXIT_FAILURE (1) en cas d’erreur.

c) Qualité du code

Le code source est structuré avec des fonctions bien définies et documentées :

> [!Fonctions]
> int validerArguments(int argc, char *argv[]) : Valide les arguments passés en ligne de commande.
> void convertirEntier(unsigned int entier) : Convertit l’entier en binaire et affiche le résultat.

Chaque fonction est accompagnée de commentaires détaillés (docstrings) décrivant les paramètres et les valeurs de retour.

d) Exemples d’utilisation

Conversion réussie :

```bash
./nbinaire 10
```

Sortie :

```bash
1010
```
Conversion de zéro :

```bash
./nbinaire 0
```

Sortie :

```bash
0
```

Erreur : pas d’argument fourni

```bash
./nbinaire
```

Sortie (stderr) :

```bash
error: Exactly one argument must be provided
```
Erreur : argument invalide

```bash
./nbinaire 2000
```
Sortie (stderr) :

```bash
error: The argument must be an integer between 0 and 1000
```

Erreur : argument non numérique

```bash
./nbinaire abc
```

### Sortie (stderr) :

```bash
error: The argument must be an integer between 0 and 1000
```

## Solution de la question 2

À compléter.

## Solution de la question 3

À compléter.

## Solution de la question 4

À compléter.
