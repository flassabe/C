# LP25 - C TP n°1

Avant de réaliser ce TP, vous devez faire le TD disponible dans le dépôt disponible [ici](https://git-info.utbm.fr/lp25a21/TD1)

Pour rendre ce TP, vous devrez créer une branche nommée comme votre login de l'UTBM, y commiter votre travail, puis pousser cette branche sur le serveur.

## Exercice 1

Écrire un programme nommé _polynome.c_ qui prend en paramètre 3 valeurs décimales **a**, **b**, et **c** et résout le polynôme _ax^2 + bx + c = 0_, dans l'espace des complexes. Le programme doit prendre en compte tous les cas particuliers.

## Exercice 2

Écrire un programme nommé _polynom_fct.c_ qui reprend l'exercice précédent et traite la résolution du polynôme dans une fonction.

## Exercice 3

Écrire un programme nommé _anagramme.c_ qui teste si une phrase passée en paramètre du programme est un anagramme (elle se lit pareillement du début à la fin de la fin au début, en ignorant les espaces). Par exemple, la phrase "_Esope reste ici et se repose_" est un anagramme.

## Exercice 4

Écrire un programme nommé _tri_taille.c_ qui trie les arguments qui lui sont passés par ordre croissant et, en cas d'égalité, par ordre pseudo alphabétique ASCII. Par exemple, si on lui passe les paramètres `un deux trois quatre cinq six sept`, il doit trier pour obtenir le résultat `un six deux cinq sept trois quatre`. Utilisez de la mémoire dynamique pour construire votre tableau de résultats avant de l'afficher.

## Exercice 5

Écrire un programme nommé _tri_taille-nocopy.c_ qui trie les arguments qui lui sont passés par ordre croissant sans les copier (il ne stocke que les pointeurs vers les argv[i] dans l'ordre souhaité). L'ordre de tri est le même que celui de l'exercice 4.

## Exercice bonus

Écrire un programme nommé _tri-chaine.c_ qui reprend l'exercice 4 en stockant les arguments dans une liste chaînée (vous pouvez stocker soit une copie de la chaîne de l'argument, soit un pointeur sur l'argument).
