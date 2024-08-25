# Travail pratique 1

Ce document décrit le travail pratique 1 du cours [INF3135 Construction et
maintenance de logiciels](https://etudier.uqam.ca/cours?sigle=INF3135) au
trimestre d'automne 2024. Le cours est enseigné par Gnagnely Serge Dogny, enseignant au [département
d'informatique](http://info.uqam.ca/), à l'[Université du Québec à
Montréal](https://uqam.ca/).


## Description du travail

Vous devez répondre aux quatre questions contenues dans le fichier
[`questions.md`](./questions.md), en vous assurant de respecter tous les
critères d'évaluation. Vos solutions seront divisées en deux composantes:

* Vous devez fournir un programme C pour chaque question. Si le programme ne compile pas pour une question donnée, la note de 0 sera
  attribuée à cette question.
* Vous devez également expliquer chacune de vos quatre réponses, en modifiant
  le fichier [`solution.md`](./solution.md). Vous devez notamment y expliquer
  comment compiler et exécuter votre programme, préciser si votre programme a
  des limites ou est incomplet et fournir quelques exemples d'exécution. La
  qualité des réponses dans le fichier `solution.md` sera évaluée autant que
  les programmes C, il est donc important de soigner la rédaction et le format,
  ainsi que la qualité du français.

## Travail à faire

Afin de compléter ce travail pratique, vous devez suivre les étapes suivantes:

1. Créez un clone (*fork*) du [dépôt du
   projet](https://gitlab.info.uqam.ca/inf3135-sdo/a24-inf3135-tp1). 
2. Votre dépôt devra se nommer **exactement** `a24-inf3135-tp1` et l'URL devra être **exactement**
`https://gitlab.info.uqam.ca/utilisateur/a24-inf3135-tp1`, où
`utilisateur` doit être remplacé par votre code MS de l'UQAM ou par votre nom
d'utilisateur. 
3. La visibilité de votre projet devra être **privé** pour éviter le plagiat.
4. Donnez accès à votre dépôt aux utilisateurs `@correcteurs` et `dogny_g` en mode `Maintainer`.
5. Familiarisez-vous avec le contenu du dépôt, en étudiant chacun des fichiers.
6. Commencez votre développement en versionnant fréquemment l'évolution de votre projet avec Git. La qualité de votre versionnement sera évaluée, il est donc important de bien décomposer votre travail en petites étapes, illustrées par des *commits* atomiques et ayant un message cohérent et d'utiliser des branches de fonctionnalités. Autrement dit, vous ne devez pas développer directement sur la branche principale (`Master`|`Main`) 
7. Complétez le fichier `solution.md` en respectant le format Markdown et en tenant compte des instructions données dans chaque question.
8. Complétez les programmes [`nbinaire.c`](./nbinaire.c), [`mystery.c`](./mystery.c), [`geonames.c`](./geonames.c) et [`motzkin.c`](./motzkin.c) 
9. Vous devez également installer les sous-modules Git permettant d'utiliser Bats.
Pour cela, il suffit d'entrer la commande

```sh
$ git submodule update --init
```

### Makefile

Un fichier Makefile est disponible dans le répertoire courant. Vous devez le modifer pour faciliter la
compilation de chacun des 4 programmes. Assurez-vous que la commande  `make` produit les 4 exécutables.

En particulier : 

- La commande `make test` exécute respectivement les tests Bats sur les exécutables `nbinaire`, `mystery` et`geonames`. 
- Vous devez y ajouter une cible nommé `html` de sorte que la commande `make html` transforme les fichiers `README.md` et `questions.md` en une documentation
  HTML à l'aide du logiciel [Pandoc](https://pandoc.org/) en utilisant le style
  CSS fourni dans le fichier [`misc/github-pandoc.css`](misc/github-pandoc.css)

 

### Fichier `solution.md`

Vous devez compléter le fichier `solution.md` livré dans le dépôt en suivant
les instructions. Assurez-vous de préciser les éléments suivants:

- Comment compiler le programme;
- Comment l'exécuter;
- Quels sont les formats d'entrées et de sorties;
- Quels sont les cas d'erreur gérés.
- Quelques exemples d'utilisation de votre programme.

Vous devez utiliser la syntaxe Markdown pour écrire une documentation claire et
lisible. Avant la remise, assurez-vous que le rendu de votre document sur
GitLab est celui auquel vous vous attendez.

Évitez d'abuser du gras, de l'italique et du HTML brut dans le fichier
`README.md`. Exploitez au maximum les listes à puces et formatez les noms de
fichier et le code à l'aide des apostrophes inversés. Finalement, soignez la
qualité de votre français, qui sera prise en considération dans le fichier
`README.md`.

### Git

Il est important de suivre l'évolution de votre projet à l'aide de Git. Vous
devez cloner (à l'aide du bouton *fork*) le sujet du travail pratique et
ajouter vos modifications à l'aide de *commits*. En particulier, il est
possible que nous apportions des corrections ultérieures à l'énoncé que vous
pourrez récupérer facilement si nous avons un historique **commun**.

Les messages de *commit* doivent suivre la convention de Chris Beams décrite
sur la page [How to write a Git commit
message](https://chris.beams.io/posts/git-commit/). Ils doivent donc avoir un
format très spécifique et refléter réellement les changements qui ont été
apportés.

Vous devez adaopter une approche de développement par branche. Autrement dit, ne travaillez pas directement sur votre branche principale. Tout ajout sur la branche principale doit faire l'objet d'une demande de fusion (_merge request_)

Finalement, n'oubliez pas d'inclure un fichier `.gitignore` en fonction de
votre environnement de développement: il est important de ne pas versionner de
fichiers inutiles (les fichiers binaires, les fichiers de configuration de
votre IDE, etc.). Évitez les fichiers `.gitignore` génériques qu'on peut
trouver un peu partout sur Internet. Ne mettez que les motifs qui vous
dérangent dans votre développement.

## Pénalités

Attention! Les critères suivants doivent obligatoirement être respectés, à
défaut de quoi **une pénalité de 50%** sera
appliquée à votre travail :

* Le nom de votre dépôt GitLab est exactement `a24-inf3135-tp1`
* L'URL de votre dépôt GitLab est exactement (remplacer `utilisateur` par votre
  nom identifiant GitLab)
  `https://gitlab.info.uqam.ca/utilisateur/a24-inf3135-tp1`
* Les utilisateurs `@correcteurs` et `dogny_g` ont accès au projet en mode
  *Maintainer*
* Votre dépôt GitLab est un *fork* de [ce
  dépôt](https://gitlab.info.uqam.ca/inf3135-sdo/a24-inf3135-tp2)
* Votre dépôt GitLab est **privé**

Un aide-mémoire est présent dans le fichier `solution.md` pour que vous
puissiez vérifier ces points avant la remise.

## Exigences du code source

* L'indentation doit être de 3 espaces. Aucune tabulation n'est permise dans l'indentation.
* Votre code doit être découpé en fonctions d'une longueur acceptable. Pas de fonctions de plus de 10 lignes.
* Chaque fonction doit être documentée avec un commentaire expliquant l'objectif de la fonction, les paramètres et la valeur de retour (si applicable). Le nom de la fonction doit être significatif.
* N'utilisez pas de variables globales (sauf errno).
* Les erreurs systèmes doivent être gérées correctement.
* Les identifiants de fonctions et variables doivent être en snake_case.
* Une attention particulière doit être apportée à la lisibilité du code source.
* Vous devrez utiliser bats comme cadres de test pour tester votre logiciel. La qualité et la pertinence des cas de tests seront évaluées.
* Vous devez adopter une approche de développement par branche et initier des merge request pour toutes vos fusions dans la branche principale
* Vous devez ajouter une intégration continue (GitLab-CI) de votre projet.

## Barème

- Question 1 : 10 points
- Question 2 : 15 points
- Question 3 : 30 points
- Question 4 : 30 points
- Intégration Continue : 10 points
- Makefile : 5 points

## Remise

Le travail est automatiquement remis à la date de remise prévue. Vous n'avez rien de plus à faire. Assurez-vous d’avoir votre travail disponible sur votre branche `master|main` (qui sera considérée pour la correction) et d'ajouter les utilisateurs `@correcteurs` et
`dogny_g` en mode *Maintainer*. Tous les commits après le **6 octobre 2024 à 23:59** ne seront pas considérés pour la correction.
