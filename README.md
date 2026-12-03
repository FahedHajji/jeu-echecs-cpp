# Jeu d’échecs en C++

Jeu d’échecs complet pour deux joueurs, qui se joue dans le terminal. Projet de SAÉ de première année de BUT Informatique (IUT de Nevers).

## Fonctionnalités

- Échiquier en couleurs, avec les vrais symboles des pièces
- Toutes les pièces avec leurs règles : déplacements, captures, chemin bloqué
- Tours de jeu alternés, les blancs commencent
- Échec, échec et mat, et pat
- Petit et grand roque
- Promotion du pion (le joueur choisit la nouvelle pièce)
- Partie nulle par matériel insuffisant


## Compiler et lancer

Le programme utilise `windows.h` pour afficher les symboles : il se compile sous Windows, avec `g++`, dans un terminal qui gère les couleurs (Git Bash ou Windows Terminal par exemple).

```
g++ echecs.cpp -o echecs
./echecs
```

## Comment jouer

Le programme demande la case de départ, puis la case d’arrivée, par exemple `e2` puis `e4`. Pour roquer, on déplace le roi de deux cases (`e1` puis `g1` pour le petit roque).

## Ce que j’ai appris

Les tableaux à deux dimensions, les fonctions avec paramètres, et comment découper un gros problème en petites fonctions que je teste une par une.

Auteur : Fahed Hajji
