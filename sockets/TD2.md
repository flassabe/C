# Sockets : un client UDP paramétrable

Votre objectif sera ici d'implémenter un client UDP paramétrable.

## Prérequis

Pour cet exercice, on vous fournit le fichier source **program.c**, ainsi qu'un **Makefile** pour compiler le tout. Ces fichiers sont dans le [dossier associé](td2).

Pour cet exercice, vous devez intégrer le travail de votre premier exercice (getopt et getaddrinfo) aux fichiers **getaddress.***, puis compléter le fichier **program.c**

## Tâches

À partir du code donné, il est nécessaire d'ajouter quelques appels pour permettre à votre programme de fonctionner.

### Gestion du signal SIGINT

À l'aide de la structure de type sigaction paramétrée par vos soin, vous assurerez que la combinaison de touches Ctrl-C interrompe correctement le programme et quitte la boucle principale (en passant par conséquent par la fin du programme, notamment la libération des ressources utilisées)

### Création d'un socket UDP

Grâce à la fonction socket, vous devez ouvrir un socket UDP sur le bon protocole réseau (en fonction du retour de get_addr_info). N'oubliez pas de vérifier la valeur de retour de la fonction.

### Envoi de texte au serveur

Dans la boucle, vous devez vous mettre en attente de la saisie de texte par l'utilisateur. Utilisez pour cela **read** ou **scanf**. Puis, le texte saisi doit être envoyé au serveur UDP avec la fonction **sendto**.

### Test

Pour tester le programme, vous utiliserez **nc** :
```
nc -4 -l -u <numéro de port>
```

