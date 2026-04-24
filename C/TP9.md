# Manipulation du système de fichiers (suite)

Dans ce TP, nous allons poursuivre la manipulation du système de fichiers avec la création de répertoires, et la suppression de répertoires et de fichiers, ainsi que l'écriture non séquentielle de fichiers.

## Exercice 1 : création de répertoires

Pour cet exercice, vous devez écrire un programme nommé `my_mkdir` qui prend en paramètre le nom du répertoire à créer, et éventuellement le paramètre `-p`. Il est donc nécessaire de traiter séparément le cas où `argc` vaut 3 de celui où il vaut 2.

Le paramètre du répertoire à créer peut être un chemin complet, par exemple `Documents/LP25/TP4` Dans ce cas, il est nécessaire de tester le passage par les répertoires intermédiaires (vous pouvez utiliser la fonction `chdir` pour vous déplacer dans l'arborescence). Si le chemin jusqu'à la destination n'existe pas (dans l'exemple, si `Documents` ou `Documents/LP25` n'existe pas), le comportement du programme dépend de l'utilisation ou non de l'option `-p` :

- si l'option est absente, le programme échoue
- si l'option est présente, alors les répertoires intermédiaires manquants sont créés

Le programme crée ensuite le répertoire cible s'il n'a pas échoué à parcourir et/ou créer le chemin vers ce dernier.

Ce programme repose notamment sur la fonction `mkdir`.

## Exercice 2 : suppression de fichiers

Pour cet exercice, vous écrirez le programme `my_rm` qui prend un ou plusieurs paramètres. Ces paramètres sont des fichiers réguliers que le programme supprimera. Pour chaque fichier en paramètre, le programme teste son existence. Si le fichier existe, il le supprime, sinon il affiche un message d'erreur et passe au fichier suivant.

Pour cet exercice, vous utiliserez notamment la fonction `remove`.

## Exercice 3 : suppression de répertoires

Pour cet exercice, vous écrirez le programme `my_rmdir` qui prend en paramètre le nom d'un dossier à supprimer, ainsi que l'option facultative `-r`. Le programme supprime le dossier cible :

- s'il existe et qu'il est vide et que l'option `-r` n'est pas active
- s'il existe et que l'option `-r` est active, auquel cas, il supprime récursivement le contenu du dossier cible.

Si l'option `-r` est active, vous devez demander confirmation à l'utilisateur qu'il veut supprimer le répertoire cible.

Pour cet exercice, vous utiliserez notamment la fonction `rmdir`.

## Exercice 4 : écriture non séquentielle

Pour cet exercice, vous écrirez le programme `tri_binaire` qui prend en paramètre un fichier contenant une liste d'entiers de type `unsigned long long` stockés en binaire. Le programme trie le contenu du fichier sur place en échangeant les valeurs dans le fichier lorsque c'est nécessaire. Vous utiliserez l'algorithme de tri que vous souhaitez.

Avant de démarrer le tri, vous devez vérifier que la taille du fichier est un multiple de la taille d'un `unsigned long long`

Pour réaliser cet exercice, vous vous appuierez en particulier sur les fonctions `fread`, `fwrite`, `fseek`, `ftell` et `stat`.

Vous pourrez également utiliser les programmes `readbin.c` et `mkrandom-ull.c` pour, respectivement, lire le contenu d'un fichier contenant des `unsigned long long` en binaire et en vérifier l'ordonnnancement, et créer un fichier de données aléatoires.
