# SNAKE - IMAC E3

## Exécution du programme
Développé et testé sur Linux (kubuntu)
Utilisation des fichiers random, du projet de [Jules Fouchy](https://github.com/JulesFouchy) : https://github.com/Cours-Prog-Imac/S1-Prog-Workshop

## Organisation du code et choix d'implémentation
- Snake :
Méthodes qui concernent le serpent et ses déplacements.

- Playground :
Méthodes qui concernent le plateau de jeu et ses cases.

std::vector<std::vector<char>> grid :
J'ai préféré ce type à  std::vector<std::string> qui est similaire, pour la facilité de génération par défaut de la map.

enum class Sprite :
J'ai choisis de stocker l'apparence de chaque case dans un enum afin d'avoir des options limités, stockés au même endroit et où il est simple de changer le charactère sans impacter tout le code.

- GameState :
Méthodes qui concernent l'ensemble du jeu de base.

Gestion des menus, initialisation du plateau, de la première portion de nourriture ainsi que du serpent.

## Améliorations
- Murs internes :

1. Facile : taille du plateau/5 nombres de murs aléatoires ajoutés
2. Moyen : modèle de murs internes
3. Difficile : Combinaison du niveau facile et moyen (murs aléatoires en plus du modèle)

- Contrôles personnalisables
- Couleurs du terminale

Serpent : Vert
Nourriture : Rouge
Case par défaut : Gris foncé
Mur : Blanc

Menu pour choisir son mode de contrôles entre les flèches et zqsd. 

## Problèmes rencontrées et solutions trouvées

### 1. Commencer et trouver une structure de code
J'avais du mal à voir comment implémenter le tout. J'ai commencé par faire la grille de façon individuel. Après avoir réussis, j'ai modifié le code afin de pouvoir l'intégrer dans un plus ensemble, qui sera le jeu plus tard. J'ai fait une pause à un moment où j'avais des erreurs dont je ne comprenais pas la source et quand j'ai repris, j'ai décidé d'annuler mes modifications pour repartir sur une meilleure base. J'ai oublié/fait l'erreur de ne pas commit ma première version qui fonctionnait donc j'ai perdu le peu que j'avais fait.
Je me suis donc arrêté pour réfléchir sur papier avec des schémas et du pseudo code afin de mieux organiser le code dès le début et d'avoir une meilleure vue d'ensemble des éléments à gérer et de leurs relations.

### 2. La trainé du serpent
Après avoir fait ma fonction pour déplacer le serpent, j'ai vu qu'il laissé une "trainée" dernière lui, les restes de son corps qui n'étaient pas effacés. J'ai alors tenté de remettre la case derrière lui par défaut (Sprite::Default) en calculant la dernière partie de son corps - la direction, sauf que quand le serpent changeais de direction, il restait un bout de son corps. j'ai alors essayé de garder en variable la direction précédente et de l'utilisé pour le calcul, mais avec ça, seul les changements de directions effacé les trainés et non plus les lignes droites. Ma solution a donc été de sauvegarder la position de la case après la fin du serpent (appellé butt, même si c'est pas vraiment le cas). Avec ça, j'ai juste à changer le Sprite de cette case et je n'ai plus de problème de trainée.

### 3. La taille du serpent
J'avais fait une erreur dans la méthode snake.move() qui limitait la taille de mon serpent à 2. En refaisant le raissonnement de la méthode, j'ai vu qu'il y avait un problème avec ma boucle, chaque partie prenait les valeurs de celle d'avant donc au final tout le monde avait les mêmes valeurs, et j'écraisais les valeurs de la tête donc j'avais un corps de 2. J'ai inversé le sens de la boucle pour que les valeurs ne soit pas écrasé.

### 4. Serpent qui mange la nourriture sans conséquence
J'appellais la fonction snake.eat_food() dans une méthode de Playground, mais le score n'augmentais pas et le corps ne grandissait pas.
Je n'avais pas mis le snake en référence. A un moment je m'étais posé la question pour les ref mais je m'étais dit que vu qu'on appellait une méthode de Snake, c'était pas Playground qui modifiait les variables mais Snake donc qu'il n'y avait pas besoin, et au final non, il y avait besoin.

### 5. Murs internes
J'ai décidé d'utiliser une génération aléatoire de murs internes, à la fois pour permettre une variété de niveau mais aussi pour éviter de stocker un template fixe. Il n'y a pas assez de mur aléatoire pour qu'il y ait un risque significatif de bloqué la nourriture mais il n'ai pas nul pour autant.

Une autre difficulté est la génération d'un modèle de mur interne. J'ai imagniné un modèle sur papier, mais je ne trouve pas comment le générer en code d'une bonne façon, et comment l'adapter pour les différentes tailles.
Au final, je suis partie sur un switch pour adapter à la taille et un tableau de string avec le modèle dessiné à la miain. L'avantage c'est que c'est très visuel donc on voit directement le résultat, désavantage c'est que c'est mis à la main donc ça complique la maintenance et l'évolution. Si je change la taille de mes plateaux, je devrais manuellement changer les modèles, je peux difficilement ajouter de la diversité ou sinon ça me donne un code très long. Par défaut dans le modèle, je ne prends pas en compte les murs limites et 1ère ligne/colonne libre autour, et je recopie le schéma en miroir (y, -y)