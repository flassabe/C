# Ressources de programmation en C

Cette section du dépôt contient des ressources en C concernant les interactions avec un système d'exploitation GNU/Linux. On y trouve un focus particulier sur :

- Un rappel des bases de la syntaxe du C
	+ Notamment la gestion des chaînes de caractères (différentes du Java)
	+ Et des pointeurs (inexistants en Java)
- La lecture et l'écriture de fichiers
	+ En mode texte
	+ En mode binaire
	+ Séquentiellement (du début à la fin, avec ajout de contenu en fin de fichier)
	+ Aléatoirement (accès dans le fichier par la position des données nécessaires)
	+ Avec les fonctions haut niveau (**fopen**, **fclose**, etc.)
	+ Avec les fonctions communes de bas niveau (**open**, **close**, etc.)
- Le multiplexage des entrées-sorties
	+ Par processus
	+ Par threads
	+ Par la fonction **poll**
- La communication entre des processus
	+ Par tube (*pipe*)
	+ Par signaux (entre l'OS et le programme)
		* avec **signal**, et avec **sigaction**
		
L'ensemble de ces notions et fonctions seront par exemple très utiles dans les ressources R2.04 et R3.05 et R4.01 (les pointeurs qui existent aussi en C++).