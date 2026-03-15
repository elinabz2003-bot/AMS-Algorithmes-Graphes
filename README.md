# Projet AMS - Algorithmes de graphes

## Description

Ce projet a été réalisé dans le cadre de l’UE **AMS**.  
Il consiste à manipuler un **graphe orienté** représentant un réseau routier à partir de deux fichiers CSV :

- `nodes.csv` : contient les nœuds du graphe
- `arcs.csv` : contient les arcs du graphe

Le programme permet de :

- lire et stocker les nœuds et les arcs du graphe,
- construire les listes d’incidence,
- afficher les nœuds ayant le plus grand degré,
- vérifier l’existence d’un chemin entre deux nœuds,
- calculer le plus court chemin en nombre d’arcs entre deux nœuds,
- déterminer un itinéraire entre deux rues.

---

## Objectifs du projet

L’objectif principal de ce projet est de mettre en pratique les notions de théorie des graphes vues en cours, notamment :

- la représentation d’un graphe orienté,
- les listes d’incidence,
- le parcours en profondeur (**DFS**),
- le parcours en largeur (**BFS**),
- la recherche d’itinéraire dans un réseau routier.

---

## Structure du projet

```text
.
├── graphe.h
├── graphe.cpp
├── main.cpp
├── nodes.csv
├── arcs.csv
└── README.md
```

---

## Contenu des fichiers

### `graphe.h`
Ce fichier contient la déclaration des classes :

- `noeud`
- `arc`
- `graphe`

### `graphe.cpp`
Ce fichier contient l’implémentation complète des méthodes :
- lecture des nœuds,
- lecture des arcs,
- construction des listes d’incidence,
- calcul des degrés,
- recherche de chemin,
- plus court chemin,
- itinéraire entre deux rues.

### `main.cpp`
Ce fichier contient le programme principal permettant de tester les différentes fonctionnalités.

---

## Classes utilisées

### Classe `noeud`
Elle représente un sommet du graphe.

Un nœud contient :
- un identifiant,
- une latitude,
- une longitude,
- un nombre de rues connectées (`street_count`),
- la liste des arcs entrants,
- la liste des arcs sortants,
- un booléen `visite` utilisé dans les parcours.

### Classe `arc`
Elle représente une arête orientée du graphe.

Un arc contient :
- un identifiant,
- un nœud d’origine,
- un nœud de destination,
- une longueur,
- un nom de rue,
- un type de route,
- l’information de sens unique,
- l’information de sens inversé.

### Classe `graphe`
Elle représente le graphe complet.

Elle contient :
- l’ensemble des nœuds,
- l’ensemble des arcs,
- le nombre total de nœuds,
- le nombre total d’arcs.

---

## Fonctionnalités implémentées

### 1. Lecture des nœuds
La méthode `lecture_noeuds()` lit le fichier `nodes.csv` et crée les objets `noeud`.

### 2. Lecture des arcs
La méthode `lecture_arcs()` lit le fichier `arcs.csv` et crée les objets `arc`.

### 3. Listes d’incidence
La méthode `liste_incidence()` associe à chaque nœud :
- ses arcs entrants,
- ses arcs sortants.

### 4. Calcul du degré
La méthode `degre(int n)` affiche les `n` nœuds ayant le plus grand degré.

Le degré d’un nœud est calculé comme :

```text
degré = nombre d’arcs entrants + nombre d’arcs sortants
```

### 5. Recherche d’un chemin
La méthode `chemin(origine, destination)` utilise un **parcours en profondeur (DFS)** pour vérifier s’il existe un chemin entre deux nœuds.

Elle affiche :
- le chemin trouvé,
- les routes empruntées,
- le nombre d’arcs du chemin.

### 6. Plus court chemin
La méthode `pluscourtchemin(origine, destination)` utilise un **parcours en largeur (BFS)** afin de trouver le chemin ayant le plus petit nombre d’arcs entre deux nœuds.

Elle affiche :
- le plus court chemin trouvé,
- les routes empruntées,
- le nombre d’arcs du chemin.

### 7. Itinéraire entre deux rues
La méthode `itineraire(rue1, rue2)` permet de trouver un itinéraire entre deux noms de rues.

Le principe utilisé est de construire une relation entre rues qui se croisent sur un même nœud, puis d’effectuer une recherche en largeur pour trouver une suite de rues reliant l’origine à la destination.

---

## Compilation

Pour compiler le programme :

```bash
g++ -std=c++17 main.cpp graphe.cpp -o graphe
```

---

## Exécution

Pour exécuter le programme :

```bash
./graphe
```

---

## Exemple de sortie

```text
9110 noeuds lus.
19379 arcs lus.

Les 5 nœuds avec le plus haut degré :
Nœud ID: 1036571090 - Degré: 12
Nœud ID: 1036571123 - Degré: 10
Nœud ID: 635117748 - Degré: 10
Nœud ID: 1022870877 - Degré: 8
Nœud ID: 1022878464 - Degré: 8

Chemin trouvé entre 152293 et 152294 :
- Avenue du Moulin de Notre-Dame (152293 -> 152294)
Nombre d'arcs du chemin : 1

Plus court chemin entre 152293 et 152294 :
- Avenue du Moulin de Notre-Dame (152293 -> 152294)
Nombre d'arcs du plus court chemin : 1

Itinéraire trouvé entre 'Avenue du Moulin de Notre-Dame' et 'Avenue de la Cabrière' :
- Avenue du Moulin de Notre-Dame
- Avenue de la Cabrière
Nombre de rues : 2
```

---

## Choix techniques

Pour ce projet, les structures suivantes ont été utilisées :

- `unordered_map` pour stocker rapidement les nœuds et les arcs par identifiant,
- `vector` pour stocker les listes d’arcs entrants et sortants,
- `stack` pour le parcours en profondeur,
- `queue` pour le parcours en largeur,
- `unordered_set` pour éviter les doublons dans certaines recherches.

Ces choix permettent d’obtenir un programme à la fois clair, rapide et adapté à la taille des données manipulées.

---

## Remarques

- Le programme lit directement les fichiers `nodes.csv` et `arcs.csv`.
- Les exemples de test sont définis dans `main.cpp`.
- Les identifiants des nœuds ou les noms de rues peuvent être modifiés dans `main.cpp` pour tester d’autres cas.

---

## Auteur

**Elina BAZZAZ ABKENAR**

Projet réalisé dans le cadre de l’UE **AMS**.
