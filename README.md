# My-Lisp — Interpréteur en mode REPL

**Université Jean Monnet — L3 Informatique — UE Compilation (2026–2027)**

## Présentation

My-Lisp est un interpréteur écrit en C pour un langage à notation préfixée inspiré de Lisp. Il utilise Flex pour l’analyse lexicale et GNU Bison pour l’analyse syntaxique. Il fonctionne en mode REPL (Read–Eval–Print Loop) : chaque instruction saisie est analysée, vérifiée, évaluée puis son résultat est affiché. Les variables sont conservées pendant la session.

## Compilation et lancement

Prérequis : GCC, GNU Make (4.3 ou ultérieur), Flex, GNU Bison et la bibliothèque mathématique standard (`libm`). L’interface de lancement utilise `getopt_long`, disponible notamment sous GNU/Linux.

Depuis le répertoire contenant le `Makefile` :

```sh
make
./my-lisp
```

Le Makefile génère `parser.tab.c`, `parser.tab.h` et `lexer.c`, compile les modules et produit l’exécutable `my-lisp`.

```sh
./my-lisp --coercitif       # Mode coercitif (par défaut)
./my-lisp --non-coerce      # Mode non coercitif
./my-lisp --help            # Aide
make run                  # Compilation et lancement
make run-strict           # Compilation et lancement en mode strict
make clean                # Suppression des fichiers générés
```

Les options courtes `-c`, `-n` et `-h` sont également disponibles. Pour lire des instructions depuis un fichier, utiliser `./my-lisp < instructions.txt`, avec une instruction par ligne.

## Fonctionnalités

| Catégorie | Éléments pris en charge dans le code |
| --- | --- |
| Arithmétique | `+`, `-`, `*`, `/`, `^` |
| Logique | `and`, `or`, `not` |
| Comparaisons | `==`, `!=`, `<`, `>`, `<=`, `>=` |
| Fonctions mathématiques | `exp`, `log`, `cos`, `sin`, `sqrt` |
| Listes | `list`, `sum`, `len`, concaténation avec `+` |
| Variables | Affectation, consultation, déclaration explicite ou inférence du type |
| Restrictions | `const` et `typeconst` |
| Commandes | `symbols`, `delete`, `quit` |

Cette liste décrit les opérations présentes dans les sources ; les limites de certaines implémentations sont indiquées en fin de document.

### Syntaxe et variables

Les expressions utilisent la notation préfixée. Les parenthèses permettent de délimiter les sous-expressions. Exemples de saisie :

```text
(+ 3 4 5)
(- 10 2)
(sqrt 16)
(and true false)
x = 42
y = (+ x 10)
int n = 5
double d = 2
bool b = true
const int MAX = 100
typeconst compteur = 0
compteur = 1
```

Les types scalaires sont `int`, `double` et `bool`. Les littéraux booléens reconnus sont `true` et `false` en minuscules. Une variable ordinaire peut changer de type lors d’une nouvelle affectation. Une constante interdit la réaffectation ; une variable `typeconst` conserve son type.

### Listes

Les listes sont homogènes, non vides et unidimensionnelles. Trois types internes représentent les listes d’entiers, de réels et de booléens. Le type des éléments est déterminé par l’analyse sémantique.

```text
l = (list 1 2 3)
m = (list 4 5)
(+ l m)
(sum l)
(len l)
(list true false)
```

En mode coercitif, une liste mélangeant des entiers et des réels est promue vers une liste de `double`. Les listes imbriquées sont rejetées par le contrôle de types.

### Modes de typage

Le mode coercitif autorise notamment la promotion `int` vers `double` lors de la fusion des types. Le mode non coercitif interdit cette fusion entre types différents. Par exemple, `(+ 2 3.5)` et `(list 1 2.5)` sont acceptés en mode coercitif et rejetés en mode non coercitif. Les vérifications de compatibilité des affectations et des comparaisons numériques tiennent également compte du mode.

### Commandes utilitaires

- `symbols` : affiche les identifiants, formats de déclaration, alias, types et valeurs dans un tableau ASCII dont les colonnes sont dimensionnées automatiquement.
- `delete x` : supprime le symbole `x` et sa valeur dans l’environnement.
- `quit` : termine la session. La fin de l’entrée standard termine également la boucle.

## Architecture

```text
Saisie REPL
    -> Analyse lexicale (Flex)
    -> Analyse syntaxique (Bison) et construction de l’AST
    -> Analyse sémantique et typage
    -> Évaluation si le type racine n’est pas erroné
    -> Affichage du résultat
```

| Fichiers | Responsabilité |
| --- | --- |
| `lexer.l` | Reconnaissance des tokens et suivi des positions |
| `parser.y` | Grammaire, construction de l’AST, arguments de lancement et boucle REPL |
| `ast.c`, `ast.h` | Construction, représentation et libération des arbres syntaxiques |
| `types.c`, `types.h` | Types, égalité, compatibilité et fusion des types |
| `typecheck.c`, `typecheck.h` | Vérification sémantique et gestion des déclarations |
| `sym_table.c`, `sym_table.h` | Métadonnées des symboles, alias, recherche, insertion et suppression |
| `environment.c`, `environment.h` | Valeurs d’exécution, stockage des variables, copies et conversions |
| `eval.c`, `eval.h` | Répartition de l’évaluation selon le type de nœud |
| `eval_op/` | Évaluation spécialisée des littéraux, listes, opérateurs, fonctions, identifiants et affectations ; affichage des résultats |
| `errors.c`, `errors.h` | Interface centralisée de signalement des erreurs |
| `print.c`, `print.h` | Formatage et affichage de la table des symboles |
| `Makefile` | Génération et compilation des sources |

### Séparation des données sémantiques et des valeurs

La table des symboles conserve le nom, le type, le format de déclaration et un alias numérique. L’environnement d’exécution conserve les valeurs associées à ces alias dans une liste chaînée. Cette séparation permet de vérifier les expressions avant leur évaluation. La table utilise des buckets pour organiser les symboles. Des références vers des environnements parents sont prévues dans les structures, mais le REPL utilise un environnement racine et la recherche des valeurs reste locale.

Les valeurs sont représentées par une union discriminée (`ValueKind`). Les listes utilisent des buffers alloués dynamiquement. Les affectations et la lecture des identifiants utilisent des copies de valeurs, notamment des copies profondes pour les listes. Des fonctions de libération sont prévues pour les AST, les symboles et l’environnement.

## Gestion des erreurs

Les diagnostics sont centralisés dans `report_error` et classés en trois catégories : lexicale, syntaxique et sémantique. Ils comportent un message, une ligne, une colonne et un indicateur visuel. La récupération syntaxique à la fin de la ligne permet de poursuivre la session. Un indicateur d’erreur lexicale évite certains diagnostics syntaxiques redondants.

Exemples d’entrées à vérifier : `@`, `(+ 1 2`, `variable_inconnue`, `(list 1 true)`, `(/ 5 0)`.

## Remarques destinées à l’enseignant

- L’égalité s’écrit `==` dans cette version, et non `=` comme indiqué dans le sujet.
- La déclaration explicite du type `list` n’est pas disponible ; le type des listes est inféré. Le lexer ne reconnaît pas directement les littéraux numériques négatifs signés.


## Organisation du rendu

Le dossier `src/` doit contenir les sources et le Makefile. Le README et le document `Utilisation_IA.pdf` sont à placer à la racine du rendu. Le document annexe précise les contributions de l’IA générative.
