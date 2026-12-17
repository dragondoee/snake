# SNAKE - IMAC E3

## Exécution du programme
Développé et testé sur Linux (kubuntu)

Utilisation des fichiers random, du projet de [Jules Fouchy](https://github.com/JulesFouchy) : https://github.com/Cours-Prog-Imac/S1-Prog-Workshop

## Organisation du code et choix d'implémentation
- Snake :
Méthodes qui concernent le serpent et ses déplacements.

- Playground :
Méthodes qui concernent le plateau de jeu et ses cases.

    std::vector> grid :
    J'ai préféré ce type à std::vector<std::string> qui est similaire, pour la facilité de génération par défaut de la map.
    J'ai néamoins utilisé le second type pour les modèles de murs internes.

    enum class Sprite :
    J'ai choisi de stocker l'apparence de chaque case dans un enum afin d'avoir des options limitées, stockées au même endroit et où il est simple de changer le caractère sans impacter tout le code.

- GameState :
Méthodes qui concernent l'ensemble du jeu de base.

    Gestion des menus, initialisation du plateau, de la première portion de nourriture ainsi que du serpent.

- Controls :
Structure pour stocker les informations sur les contrôles et les définir. Choix entre les flèches et zqsd.

  J'ai décidé de mettre cette partie à part afin d'avoir un fichier main propre, et pour pouvoir gérer les contrôles plus facilement en cas de maintient ou d'évolution du projet.

## Améliorations
- Murs internes :

  1. Facile : taille du plateau/5 nombres de murs aléatoires ajoutés.
  2. Moyen : modèle de murs internes.
  3. Difficile : combinaison du niveau facile et moyen (murs aléatoires en plus du modèle).

- Contrôles personnalisables.

    Menu pour choisir son mode de contrôles entre les flèches et zqsd.

- Couleurs du terminal :

  - Serpent : Vert.
  - Nourriture : Rouge.
  - Case par défaut : Gris foncé.
  - Mur : Blanc.

## Problèmes rencontrés et solutions trouvées

### 1. Commencer et trouver une structure de code
J'avais du mal à voir comment implémenter le tout. J'ai commencé par faire la grille de façon individuelle. Après avoir réussi, j'ai modifié le code afin de pouvoir l'intégrer dans un ensemble plus grand, qui serait le jeu plus tard. J'ai fait une pause à un moment où j'avais des erreurs dont je ne comprenais pas la source et, quand j'ai repris, j'ai décidé d'annuler mes modifications pour repartir sur une meilleure base. J'ai oublié/fait l'erreur de ne pas commit ma première version qui fonctionnait, donc j'ai perdu le peu que j'avais fait.
Je me suis donc arrêté pour réfléchir sur papier avec des schémas et du pseudo-code afin de mieux organiser le code dès le début et d'avoir une meilleure vue d'ensemble des éléments à gérer et de leurs relations.

### 2. La traînée du serpent
Après avoir fait ma fonction pour déplacer le serpent, j'ai vu qu'il laissait une « traînée » derrière lui, les restes de son corps qui n'étaient pas effacés. J'ai alors tenté de remettre la case derrière lui par défaut (Sprite::Default) en calculant la dernière partie de son corps - la direction, sauf que quand le serpent changeait de direction, il restait un bout de son corps. J'ai alors essayé de garder en variable la direction précédente et de l'utiliser pour le calcul, mais avec ça, seuls les changements de direction effaçaient les traînées et non plus les lignes droites. Ma solution a donc été de sauvegarder la position de la case après la fin du serpent (appelée « butt », même si ce n'est pas vraiment le cas). Avec ça, j'ai juste à changer le Sprite de cette case et je n'ai plus de problème de traînée.

### 3. La taille du serpent
J'avais fait une erreur dans la méthode snake.move() qui limitait la taille de mon serpent à 2. En refaisant le raisonnement de la méthode, j'ai vu qu'il y avait un problème avec ma boucle : chaque partie prenait les valeurs de celle d'avant, donc, au final, tout le monde avait les mêmes valeurs et j'écrasais les valeurs de la tête, donc j'avais un corps de 2. J'ai inversé le sens de la boucle pour que les valeurs ne soient pas écrasées.

### 4. Serpent qui mange la nourriture sans conséquence
J'appelais la fonction snake.eat_food() dans une méthode de Playground, mais le score n'augmentait pas et le corps ne grandissait pas.
Je n'avais pas mis le snake en référence. À un moment, je m'étais posé la question pour les refs, mais je m'étais dit que, vu qu'on appelait une méthode de Snake, ce n'était pas Playground qui modifiait les variables mais Snake, donc qu'il n'y avait pas besoin. Et au final, non, il y avait besoin.

### 5. Murs internes
J'ai décidé d'utiliser une génération aléatoire de murs internes, à la fois pour permettre une variété de niveaux mais aussi pour éviter de stocker un template fixe. Il n'y a pas assez de murs aléatoires pour qu'il y ait un risque significatif de bloquer la nourriture, mais il n'est pas nul pour autant.

Une autre difficulté est la génération d'un modèle de mur interne. J'ai imaginé un modèle sur papier, mais je ne trouve pas comment le générer en code d'une bonne façon, et comment l'adapter pour les différentes tailles.
Au final, je suis parti sur un switch pour adapter à la taille et un tableau de strings avec le modèle dessiné à la main. L'avantage, c'est que c'est très visuel, donc on voit directement le résultat ; le désavantage, c'est que c'est fait à la main donc ça complique la maintenance et l'évolution. Si je change la taille de mes plateaux, je devrai manuellement changer les modèles ; je peux difficilement ajouter de la diversité, ou sinon ça me donne un code très long. Par défaut dans le modèle, je ne prends pas en compte les murs limites et la première ligne/colonne libre autour, et je recopie le schéma en miroir (y, -y).