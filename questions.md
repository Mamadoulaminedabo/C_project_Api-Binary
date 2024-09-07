# Questions

## Question 1: Nombre binaire (10 points)

Un nombre décimal est un nombre de base 10 car il va de 0 à 9, il y a 10 chiffres au 
total, entre 0 et 9. Toute combinaison de chiffres correspond à un nombre décimal tel que 
23, 445, 132, 0, 2, etc.

Le nombre binaire est un nombre de base 2, car 0 ou 1. Toute combinaison de 0 et 1 
correspond à un nombre binaire tel que 1001, 101, 11111, 101010, etc.

Proposez un programme C dont l'exécutable est nommé `nbinaire`, qui prend
comme unique argument un nombre entier `N`, où `0 <= N <= 1000` et qui affiche
sur `stdout` le nombre binaire correspondant. Le programme retourne alors `0` pour
indiquer qu'il s'est terminé correctement.

Dans le cas où le nombre d'arguments fourni n'est pas correct, ou dans le cas
où l'argument fourni n'est ni un nombre, ni un entier entre `0` et `1000`, la
valeur `1` est retournée, puis un message d'erreur est affiché sur `stderr`
expliquant le problème.

Voici quelques exemples du comportement attendu en cas de succès:

```sh
$ ./nbinaire 0
0
$ ./nbinaire 5
101
$ ./nbinaire 20
10100
$ echo $?
0
```

Et en cas d'erreur:

```sh
$ ./nbinaire; echo $?
error: exactly one argument must be provided
1
$ ./nbinaire ab; echo $?
error: the argument must be an integer between 0 and 1000.
1
$ ./nbinaire -1; echo $?
error: the argument must be an integer between 0 and 1000.
1
```

Les éléments suivants seront évalués dans cette question.

a) (4 points) Le programme compile sans avertissement. Il s'exécute selon les
contraintes décrites plus haut. L'affichage se fait sur le bon canal selon la
situation (utilisation correcte ou erronées). Les bons codes d'erreur sont
retournés.

b) (2 point) Le code source du programme est soigné et lisible. Il est bien
indenté, bien aéré, utilise des identifiants pertinents et est bien factorisé.
Les fonctions sont documentées à l'aide de *docstrings* décrivant les
paramètres d'entrée et les valeurs de retour.

c) (2 points) Les *commits* faits pour résoudre cette question sont atomiques,
avec des messages soignés et représentatifs des modifications apportées.

d) (2 points) La description du fonctionnement du programme dans `solution.md`
explique clairement comment compiler et exécuter le programme. Des exemples
d'exécution sont fournis à l'appui autant pour les utilisations correctes que
les utilisations erronées.

## Question 2: Code mystérieux (15 points)

Considérez le fichier [`mystery.c`](mystery.c), qui contient le code source
d'un programme écrit en C. Supposons qu'on le compile en un exécutable nommé
`mystery`.

1) Décrivez en une phrase ce que fait le programme `mystery`. Formulez votre
   réponse de façon précise.
   
2) Complétez le fichier [`mystery.bats`](mystery.bats) avec des tests qui
   illustrent le fonctionnement du programme. Assurez-vous de couvrir une bonne
   diversité de scénarios (nombre d'arguments passés au programme, entrée ou
   non dans chacune des boucles `while` du programme, cas limites).
   Assurez-vous que la réponse en 1) est cohérente avec vos tests.
   
3) Réécrivez (factorisez/refactorisez) le programme afin qu'il soit plus robuste, plus facile à
   comprendre, en renommant les fonctions et les variables utilisées, en
   divisant la fonction `mystery` en plusieurs petites fonctions, en ajoutant
   des *docstrings* qui expliquent les paramètres des fonctions, etc.
   Assurez-vous que les tests réussissent encore, quitte à en ajouter au
   besoin. Attention! le comportement du programme doit demeurer exactement le
   même qu'avant la réécriture du code.

Les éléments suivants seront évalués dans cette question.

a) (3 points) La description du comportement du programme est correcte, précise
et complète.

b) (7 points) Les tests proposés couvrent les principaux scénarios
d'utilisation, autant correcte que erronée. Il y a peu de redondance entre les
différents tests. Leur présentation est soignée.

c) (3 points) La réécriture du programme respecte le comportement original. En
particulier, il compile toujours sans erreur et sans avertissement. De plus, il
est mieux structuré: avec une meilleure décomposition de la fonction
principale, avec des identifiants mieux nommés. Le style du code est plus
propre.

d) (2 points) Les *commits* faits pour résoudre cette question sont atomiques,
avec des messages soignés et représentatifs des modifications apportées.

## Question 3: Geonames (35 points)

Le projet [GeoNames](http://www.geonames.org/) propose gratuitement des données géographiques sous la license [CreativeCommons](http://creativecommons.org/licenses/by/3.0/). Celles-ci peuvent être téléchargées en cliquant [ici](http://download.geonames.org/export/dump/). Elles sont utilisées dans de nombreuses applications et promeuvent par la même occasion la philosophie de [l'Open data](https://fr.wikipedia.org/wiki/Open_data), qui devient de plus en plus répandue.

Votre travail consistera à utiliser certaines des données fournies pour afficher la liste des villes ayant la plus grande population sur notre planète (enfin, en supposant que la base de données est fidèle à la réalité).  Plus précisément, vous devez créer un exécutable nommé `geonames` de telle sorte que si on entre par exemple la commande

```
./geonames 10
```
alors votre programme affiche un tableau des 10 villes les plus populeuses comme suit (notez que le résultat peut différer légèrement s'il y a des mises à jour de la base de données) :

```
   Rang   Nom                    Pays                   Population
   ----   ---                    ----                   ----------
      1   Shanghai               China                    22315474
      2   Buenos Aires           Argentina                13076300
      3   Mumbai                 India                    12691836
      4   Mexico City            Mexico                   12294193
      5   Beijing                China                    11716620
      6   Karachi                Pakistan                 11624219
      7   Istanbul               Turkey                   11174257
      8   Tianjin                China                    11090314
      9   Guangzhou              China                    11071424
     10   Delhi                  India                    10927986
```

Évidemment, si on utilise un nombre `n` plutôt que 10, alors ce sont les `n` villes les plus populeuses qui sont affichées. Afin de simplifier le travail, nous supposerons que `n` n'est pas trop grand (au plus 5000).

Il est également important que l'affichage soit bien présenté. Les colonnes devraient être alignées et il ne devrait pas y avoir de décalage dû à des colonnes trop longues. Par conséquent, Vous devez obligatoirement utiliser les constantes `FORMAT_TITRE` et `FORMAT_COLONNES` dans les options de format de la fonction `printf` pour reproduire le même affichage (nécéssaire pour les tests).

Pour faciliter la correction, `stdin` sera redirigé vers un fichier avec le même contenu.

```
./geonames < test.txt
```


### Suggestions et indices

Bien qu'il y ait plusieurs façons de réaliser ce travail, je vous suggère de vous concentrer sur les deux fichiers suivants :

- `countryInfo.txt`, qui contient les informations principales sur les pays. Vous pouvez entre autres établir la correspondance entre les codes des pays et leur nom (`CA` pour `Canada`, `US` pour `United States`, etc.).
    **Remarque** : afin de minimiser les problèmes d'encodages, utiliser le nom ASCII du pays plutôt que son nom en UTF8.
- ``cities15000.txt``, qui dresse la liste des villes et lieu ayant au moins 15000 habitants. Ici aussi, il est préférable d'utiliser le nom ASCII.

**Attention** : vous ne pouvez pas supposer que les fichiers `countryInfo.txt` et `cities15000.txt` sont toujours les mêmes, mais seulement le contenu des colonnes ! Autrement dit, vous devez charger dynamiquement le contenu de ces fichiers dans votre programme.

Lorsque vous avez chargé en mémoire (dans un tableau) la totalité des villes et des pays, alors vous devriez trier les villes en ordre **décroissant** de leur population à l'aide de l'algorithme de **tri rapide**, que vous devez implémenter (si vous utilisez du code déjà existant, citez vos sources). Puis il ne vous reste plus qu'à afficher les `n` premières villes, où `n` est un argument passé en paramètre à votre fonction `main`.

Je vous suggère les types suivants :

```
   struct Pays {
       char nom[LONG_NOM_PAYS];   // Le nom ASCII
       char code[LONG_CODE_PAYS]; // Le code de deux lettres
   };
   const struct Pays PAYS_BIDON = {"??", "??"};
   
   struct Ville {
       char nom[LONG_NOM_VILLE]; // Le nom ASCII
       long population;          // La population
       struct Pays pays;         // Le pays de la ville
   };
   const struct Ville VILLE_BIDON = {"??", -1, {"??", "??"}};
```
Les constantes ``PAYS_BIDON`` et ``VILLE_BIDON`` peuvent être utilisées pour représenter des pays et des villes non initialisées ou invalides. Vous êtes libre d'utiliser d'autres types de donnés si vous le souhaitez.


**Remarque** : comme l'allocation dynamique n'est pas vue dans les 5 premières semaines, toutes vos chaînes de caractères auront une longueur maximale fixe, précisée par une constante.

### Détails additionnels et exigences

Lorsqu'un utilisateur entre la commande

```
   ./geonames <nombre de villes>
```

vous devez vous assurer que le paramètre passé est un entier entre 1 et 5000. Si ce n'est pas le cas, un message d'erreur  doit être affiché et un code d'erreur identifiant l'erreur doit être retourné par la fonction `main`.


Les messages d’erreur à afficher sont les suivants :

* **"nombre arguments invalide"** Si l'utilisateur oublie le paramètre ou en met en trop. Le manuel d'utilisation doit être affiché sur la sortie standard à la suite de ce message:

```text
$ ./geonames
nombre d'arguments invalide
Usage: ./geonames <NUMBER OF CITIES>

Display a table of the n most populous cities on stdout. 
The number of cities must not exceed 5000.

If no argument is provided, the program prints this help and exit.

Program parameters :

  NUMBER OF CITIES        Number de cities to print (1..500)
                           
```

* **"nombre de ville invalide"** si le nombre de ville est plus petit que 1 et plus grand que 5000 ;

* **"type argument invalide"** si un caractère ou une chaîne de caractères alphanumérique est passé à la fonction main.

Notez que ces messages d’erreur ne doivent comporter aucun **accent**, doivent être ecrits en minuscules et sans espace au début et à la fin : bref, ils doivent être orthographiés exactement comme décrit plus haut, car vos programmes seront vérifiés de façon automatique.



Afin d'éviter des pénalités, il est important de respecter les contraintes suivantes :

- Vous devez utiliser un **unique** fichier source nommé ``geonames.c``;
- Le nom de votre **exécutable** doit être ``geonames``;
- Les **prototypes** de toutes les fonctions doivent être déclarés en en-tête avant d'être implémentés;
- **Aucune variable globale** (à l'exception des constantes);
- **Aucune bibliothèque (librairie)** autre que ``stdio``, ``string`` et ``stdlib`` n'est permise;
- Il est interdit de **copier intégralement** des bouts de code provenant d'autres sources, même en mentionnant leur source (en revanche, vous pouvez vous **inspirer** d'autre code en citant sa provenance).
- **Aucune allocation dynamique** n'est permise (fonctions ``malloc``, ``calloc`` et ``free``);
- Il est obligatoire de **ne pas versionner avec Git** les fichiers inutiles ou trop volumineux, tels que :

  * les fichiers avec l'extension ``.o``;
  * le fichier exécutable ``geonames``;
  * les données provenant du projet [GeoNames](http://www.geonames.org/)(autant les archives ``.zip`` que les données non compressées).

Advenant le non-respect d'une ou plusieurs de ces contraintes, des pénalités **pouvant aller jusqu'à l'attribution de la note 0** pourraient être appliquées.

Les éléments suivants seront évalués dans cette question.

a) (3 points) La documentation du fonctionnement du programme (comment le
compiler, comment l'exécuter, avec des exemples d'utilisation) est claire et
complète.

b) (25 points) Le programme compile sans erreur et sans avertissement. Il a le
comportement attendu autant dans les cas d'utilisation correcte que lorsqu'il y
a des erreurs.

c) (5 points) Le style du programme est soigné. Le code est bien indenté et
bien aéré, les identifiants sont bien choisis. La solution est bien divisée en
petites fonctions, qui effectuent un traitement spécifique. Toutes les
fonctions sont documentées avec une *docstring* expliquant les paramètres et
les valeurs de retour. Le code contient peu ou pas de valeurs magiques.

d) (2 points) Les *commits* faits pour résoudre cette question sont atomiques,
avec des messages soignés et représentatifs des modifications apportées.


## Question 4: Dessiner des chemins de Motzkin en SVG (35 points)

En combinatoire, un *chemin de Motzkin* est un chemin de longueur `n` qu'on
peut tracer sur une grille et qui respecte les contraintes suivantes:

* Seulement 3 déplacements sont permis: en direction *nord-est* `(1,1)`, en
  direction *est* `(1,0)` et en direction *sud-est* `(1,-1)`;
* Le chemin doit commencer au point `(0,0)`;
* Le chemin doit terminer au point `(n,0)`;
* Le chemin ne peut jamais passer sous le segment qui relie les points `(0,0)`
  et `(n,0)`.

Par exemple, l'ensemble de tous les chemins de Motzkin de longueur `4` est
illustré ci-bas (tiré de la [page de Wikipedia sur les nombres de
Motzkin](https://en.wikipedia.org/wiki/Motzkin_number)):

![Les 9 chemins de Motzkin de longueur
4](https://upload.wikimedia.org/wikipedia/commons/thumb/b/b7/Motzkin4.svg/1280px-Motzkin4.svg.png)

Dans cette question, vous devez écrire un programme nommé `motzkin` qui prend
en argument un mot de Motzkin et qui génère une image SVG du chemin de Motzkin
correspondant. Plus spécifiquement, votre programme sera invoqué à l'aide de la
syntaxe

```sh
$ ./motzkin LETTRES
```

où `LETTRES` est une suite de lettres choisies parmi l'ensemble `{u,d,r}` et
devra produire sur `stdout` un fichier SVG représentant le mot de Motzkin dont
les déplacements sont interprétés comme suit:

* `u` (*up*): déplacement en direction *nord-est*;
* `d` (*down*): déplacement en direction *sud-est*;
* `r` (*right*): déplacement en direction *est*.

Par exemple, votre programme devrait produire un fichier similaire à
[`urudd.svg`](urudd.svg) si vous entrez la commande suivante:

```sh
$ ./motzkin urudd > urudd.svg
```

![Le chemin de Motzkin `misc/urudd`](misc/urudd.svg)

Un deuxième exemple:

```sh
$ ./motzkin uuuuddddrr > uuuuddddrr.svg
```

permet de produire l'image [`uuuuddddrr.svg`](uuuuddddrr.svg).

Par ailleurs, contrairement à la question 3, vous devez valider les cas erronés
dans ce programme. Plus spécifiquement, les cas d'erreur suivants doivent être
considérés:

* Si le programme n'a pas d'argument fourni, le programme doit afficher sur
  `stderr` le message `"error: wrong number of arguments"`, afficher le manuel
  d'utilisation et arrêter son exécution;
* Si le mot passé utilise une lettre invalide telle que `a` (différente de `u`,
  `d` et `r`), alors le programme doit afficher sur `stderr` le message "error:
  unrecognized step a", afficher le manuel d'utilisation et arrêter son
  exécution;
* Si le mot de Motzkin est invalide (parce qu'il passe sous le segment `(0,0) -
  (n,0)` ou parce qu'il ne termine pas en `(n,0)`), un message d'erreur en
  conséquence (`"error: the path cannot go below the horizontal axis"`,
  `"error: the path cannot end above the horizontal axis"`) doit être affiché,
  suivi du manuel d'utilisation, puis le programme doit arrêter son exécution.
* Finalement, si le chemin est trop long (largeur qui dépasse 40), il faut
  également arrêter l'exécution du programme en affichant l'erreur (`"error:
  the path cannot be wider than 40"`) et le manuel d'utilisation.

Vous pouvez utiliser le manuel d'utilisation suivant ou en écrire un plus
complet si vous le souhaitez:

```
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

Les éléments suivants seront évalués dans cette question.

a) (2 points) La documentation du fonctionnement du programme (comment le
compiler, comment l'exécuter, avec des exemples d'utilisation) est claire et
complète.

b) (25 points) Le programme compile sans erreur et sans avertissement. Il a le
comportement attendu autant dans les cas d'utilisation correcte que lorsqu'il y
a des erreurs.

c) (5 points) Le style du programme est soigné. Le code est bien indenté et
bien aéré, les identifiants sont bien choisis. La solution est bien divisée en
petites fonctions, qui effectuent un traitement spécifique. Toutes les
fonctions sont documentées avec une *docstring* expliquant les paramètres et
les valeurs de retour. Le code contient peu ou pas de valeurs magiques.

d) (3 points) Les *commits* faits pour résoudre cette question sont atomiques,
avec des messages soignés et représentatifs des modifications apportées.

**Suggestion**. Bien que ce ne soit pas obligatoire, une solution possible
repose sur les déclarations suivantes, que vous pouvez utiliser et modifier
à votre guise:

```c
// The usage string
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

// A Motzkin step
enum step {
  // Moving right (east)
  RIGHT,
  // Moving up (north-east)
  UP,
  // Moving down (south-east)
  DOWN
};

// A Motzkin path
struct motzkin_path {
  // The width of the Motzkin path
  unsigned int width;
  // The height of the Motzkin path
  unsigned int height;
  // The steps
  enum step steps[MAX_WIDTH];
};
```
