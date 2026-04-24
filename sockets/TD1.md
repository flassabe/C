# Exercice : combiner getopt et getaddrinfo

L'objectif de cet exercice est de combiner la fonction *getaddrinfo* avec la fonction *getopt* afin de paramétrer les appels à *getaddrinfo*.

## Prérequis
Trois fichiers sources (dans le [dossier du TD1](td1/), et un Makefile vous sont fournis. Vous devrez avoir visionné la partie sur la fonction *getaddrinfo*, ainsi que le fichier sur *getopt* pour réaliser cet exercice.

## Options à traiter

Votre programme doit gérer les options suivantes :

- **l**: un drapeau permettant de spécifier si l'on veut effectuer une requête d'address pour un serveur en écoute (drapeau présent) ou  pour un socket client (drapeau absent)
- **p**: un option avec un argument obligatoire pour le choix du port d'écoute/connexion. L'argument du port est un entier entre 1 et 65535
- **h**: cette option avec argument obligatoire permet de spécifier par une adresse réseau ou un nom d'hôte sur quelle(s) adresse(s) écouter/se connecter
- **u**: un drapeau pour activer UDP (si drapeau présent), ou TCP (drapeau absent)
- **4**: un drapeau pour forcer la connexion/l'écoute en IPv4 uniquement
- **6**: un drapeau pour forcer la connexion/l'écoute en IPv6 uniquement

## Objectifs

Vous devez compléter le programme dans les fichiers **program.c** et **getaddress.c** :

- **getaddress.c**: votre tâche est d'utiliser *getopt* pour remplir les champs pertinents de la structure *addr_info* afin que la requête passée à *getaddrinfo* soit correcte.
- **program.c**: votre tâche est de parcourir la liste chaînée de structures addrinfo pointée par *r* et d'afficher toute entrée relative à IPv4 ou IPv6 sous le format ``IP:port`` pour les adresses IPv4 et le format ``[IPv6]:port`` pour les adresses IPv6.
