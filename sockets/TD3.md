# Sockets : un client TCP paramétrable

Votre objectif sera ici d'implémenter un client TCP paramétrable.

## Prérequis

Pour cet exercice, vous devez intégrer le travail de vos exercices précédents (fichiers **getaddress.***), puis compléter le fichier [**program.c**](td3/program.c).

## Tâches

À partir du code donné, il est nécessaire d'ajouter quelques appels pour permettre à votre programme de fonctionner.

### Gestion du signal SIGINT

À l'aide de la structure de type sigaction paramétrée par vos soin, vous assurerez que la combinaison de touches Ctrl-C interrompe correctement le programme et quitte la boucle principale (en passant par conséquent par la fin du programme, notamment la libération des ressources utilisées)

### Création d'un socket TCP

Grâce à la fonction socket, vous devez ouvrir un socket TCP sur le bon protocole réseau (en fonction du retour de get_addr_info). N'oubliez pas de vérifier la valeur de retour de la fonction.

### Connexion au serveur

À l'aide de la fonction **connect**, vous requérerez la connexion au serveur. Vérifiez la valeur de retour de la fonction pour savoir si elle a réussi.

### Envoi de texte au serveur

Dans la boucle, vous devez vous mettre en attente de la saisie de texte par l'utilisateur. Utilisez pour cela **read** ou **scanf**. Puis, le texte saisi doit être envoyé au serveur TCP avec la fonction **send**.

### Test

Pour tester le programme, vous utiliserez **nc** :
```
nc -l -k -w 1 -v <numéro de port>
```

