Snake réalisé pour le cours de Prog/Algo IMAC1 !

## Présentation

C'est un snake classique : le but est de déplacer le serpent pour récupérer les fruits, faire augmenter son score et grandir sans toucher les murs ou son propre corps.

Le travail s'est répartie en 3 semaines : j'ai plus ou moins passé 1.5 semaine sur la réalisation du snake complet fonctionnel, puis l'autre 1.5 semaine pour essayer d'optimiser au maximum, que ce soit l'affichage, les bugs en jeu, mais aussi rajouté quelques améliorations

## Lancer le jeu

Tout a été testé sur macOS avec Visual Studio Code en C++, avec l'utilisation de CMake et la bibliothèque `terminal_ctrl` pour gérer les touches du clavier et l'affichage dans le terminal.

Pour lancer le jeu :

```bash
mkdir build
cd build
cmake ..
cmake --build .
./snake
```

## Organisation du code

J'ai séparé le programme en plusieurs fichiers pour m'y retrouver plus facilement :

- `main.cpp` : le menu, les choix du joueur et la boucle principale du jeu
- `Position.hpp` : les coordonnées x et y des cases
- `Grid.hpp` et `Grid.cpp` : la grille et les murs
- `Snake.hpp` et `Snake.cpp` : le serpent, son initialisation, ses déplacements et ses changements de direction
- `Food.hpp` et `Food.cpp` : la génération des fruits et leur récupération
- `Display.hpp` et `Display.cpp` : l'affichage du jeu
- `Obstacle.hpp` et `Obstacle.cpp` : la génération des obstacles + les collisions avec eux
- `CMakeLists.txt` : la config de la compilation

Le corps du serpent est stocké dans un `vector` de positions. La première position correspond à sa tête, les autres représentent son corps...

## Fonctionnalités

### Jeu de base

- Déplacement avec les flèches directionnelles
- Fruits placés aléatoirement sur les cases libres
- Le serpent grandit et gagne un point à chaque fruit mangé
- Fin de partie en cas de collision avec un mur ou son propre corps
- Affichage du score final

### Ajouts

J'ai ajouté quatre modes de jeu :

- **Classique** : le Snake habituel, avec les murs et les collisions
- **Sans murs** : on peut traverser les bordures et ressortir de l'autre côté
- **Obstacles** : des obstacles sont placés aléatoirement sur la grille et doivent être évités
- **Freewin** : un petit mode bonus juste pour gagner, sans jouer si on a la flemme (c'est du tout droit)

Il y a aussi plusieurs options au démarrage :

- Choisir entre quatre tailles de grille : 7 × 7, 15 × 15, 20 × 20 ou 30 × 30.
- Choisir la vitesse du serpent parmi quatre niveaux.

Pendant une partie :
- `P` : mettre en pause ou reprendre.
- `Échap` : terminer la partie et afficher le score.

À la fin :
- `R` : rejouer.
- `M` : revenir au menu.
- `Échap` : quitter le jeu.

## Problèmes rencontrés

- **Les déplacements :** j'ai eu du mal à bien organiser la boucle principale au départ. Il fallait que le serpent avance tout seul, tout en pouvant récupérer les touches du clavier à tout moment. A un moment le serpent ne bougeait plus après certaines modifications.

- **La croissance du serpent :** Je ne savais pas trop comment faire pour que le serpent grandisse correctement. J'ai finalement dû garder en mémoire l'ancienne position de sa queue avant de le déplacer, pour pouvoir l'allonger lorsqu'il mange un fruit.



- **Le mode sans murs :** il a fallu modifier le déplacement habituel pour que le serpent puisse passer d'un côté à l'autre de la grille, sans déclencher de collision. Mais a cause d'un calcul raté le serpent se baladait juste dans les murs ou même en dehors à cause d'un problème de colisions

- **Le mode Freewin :** ici j'ai dû gérer le placement des fruits au fur et à mesure que le serpent grandissait. Le cas le plus compliqué était celui où il n'y avait plus de place pour faire apparaître un nouveau fruit : il fallait alors détecter la victoire plutôt que continuer à chercher une position libre

- **Les menus :** j'ai eu quelques problèmes avec les différentes boucles. Mais je pense que c'était plus un problème d'organisation ici. Je voulais notamment que la touche Échap affiche le score final, puis permette de rejouer, de revenir à l'accueil ou de quitter le jeu, sans fermer tout le programme directement.

- **Les obstacles :** j'ai dû ajouter plusieurs vérifications pour éviter qu'ils apparaissent sur le serpent, sur les fruits ou les uns sur les autres.



## Améliorations possibles

Avec un peu plus de temps, je pense que j'aurais pu encore améliorer l'affichage et l'interface, qui ne sont pas forcément parfaits partout. J'aurais aussi pu mieux gérer certains cas particuliers ou conditions limites et essayer de regrouper davantage le code des différents modes éviter les répétitions, car en relisant je pense que j'ai pas mal de boucles. Un autre mode de jeu qui rassemble les 2 autres aurait pu être rajouté aussi mais ça n'a pas été fait par manque de temps.

## Conclusion

Globalement, je suis contente du résultat et du projet. J'ai pu construire un Snake fonctionnel, puis ajouter plusieurs modes et options au fur et à mesure. J'ai aussi passé pas mal de temps à chercher et corriger des bugs, ce qui m'a permis de mieux comprendre mon propre code. Il reste sûrement des choses à améliorer, mais je suis assez satisfaite d'avoir un snake de base fonctionnel.
