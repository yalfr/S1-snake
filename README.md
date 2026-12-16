# Projet Snake – Yaëlle Dufour

## Indications

Mon projet fonctionne avec Windows 11. J'ai ajouté une librairie `random` pour la génération de la nourriture.

## Organisation du code

### `main.cpp`

Toutes les fonctions sont exécutées dans ce fichier, sauf la fonction `spawn_food`, qui gère la génération de la nourriture si nécessaire.

### `display.cpp`

Il y a 3 fonctions :

- `draw` initialise le premier dessin du jeu ;
- `ajouter_differences` compare un tableau de positions *n* et un tableau de positions *n-1* pour ne garder que les différences ;
- `affichage_diff` a pour objectif de redessiner uniquement ce qui change à chaque boucle.

### `type.hpp`

J'ai regroupé tous les types dans un même fichier. J'ai ajouté la struct `affichage`, qui permet de stocker 5 tableaux différents, utiles pour la réécriture du plateau complet à chaque boucle. J'ai aussi ajouté la struct de l'ennemi, définie par la position de son corps et une direction.

### `snake.cpp`

Dans ce fichier, il y a 4 fonctions. Chacune sert à définir la position du snake, ses déplacements et sa taille.

### `limites.cpp`

Ce fichier contient les fonctions qui définissent les limites du snake, et donc les possibilités de fin de jeu.

### `ennemi.cpp`

Ce fichier ressemble à celui du snake, en un peu plus simple. Il définit les mouvements de l'ennemi et ses limites par rapport aux bordures, à la nourriture et au snake.

## Améliorations

J'ai choisi d'ajouter 2 améliorations.

### Taille du plateau et vitesse personnalisables

```cpp
std::cout << "Choisissez la taille du plateau :" << std::endl;
std::cout << "quelle hauteur voulez-vous pour le plateau ?" << std::endl;
std::cin >> height;
std::cout << "quelle largeur voulez-vous pour le plateau ?" << std::endl;
std::cin >> width;

if (width <= 4)
{
    std::cout << "il faut mettre une largeur superieur à 4" << std::endl;
    std::cout << "quelle largeur voulez-vous pour le plateau ?" << std::endl;
    std::cin >> width;
}
else if (height <= 4)
{
    std::cout << "il faut mettre une hauteur superieur à 4" << std::endl;
    std::cout << "quelle hauteur voulez-vous pour le plateau ?" << std::endl;
    std::cin >> height;
}

std::cout << "quelle vitesse voulez-vous pour le jeu ?" << std::endl;
std::cin >> vitesse;
```

### Le mode ennemi

```cpp
bool mode;
std::cout << "voulez-vous un ennemi ? (1 = Oui, 0 = Non) :" << std::endl;
std::cin >> mode;
```

Pour le mode ennemi, j'ai choisi des mouvements aléatoires. Des mouvements spécifiques sont définis lorsque l'ennemi s'approche des bordures du plateau ou de la nourriture : dans ces cas-là, les directions changent pour que les limites ne soient pas atteintes. Ces limites sont définies dans le fichier `ennemi.cpp`.

Pour jouer avec le mode ennemi, il suffit de répondre « oui » (1) à la dernière question du menu de démarrage.

## Problèmes

Un des problèmes que j'ai rencontrés était la réécriture du plateau à chaque tour. Au début, mon plateau se redessinait en entier à chaque tour, et le snake était injouable. J'ai donc décidé de ne dessiner que ce qui changeait à chaque tour. Je compare donc le plateau précédent et le plateau actuel pour ne redessiner que les différences : chaque icône est stockée dans un tableau, et une fonction compare les tableaux *n* et *n-1*.

Avec cet affichage, j'ai aussi eu un problème lors de la première initialisation du plateau. Je l'ai réglé lorsque j'ai séparé mes fichiers et réécrit le programme d'affichage avec plus de rigueur.
