# TODO 14/11/26

4. Recherche, filtre, tri (consigne 3.2) : TYPE ET STATUT => à débugger

4b. Calculs réseau à finir

5. Partie statistiques du menu


- algorithmes récursifs => tri par sélection récursif || recherche dichotomique récursive

6. Vérifier tous les TODO

7. Ecriture correcte du README.md : para par ex lors de l'éxecution du programme

8. Vérifier makefile

9. Passer paramètres en arguments lors de l'exécution du programme 

0. Amélioration:
- struct Device => membre name[] a intérêt à passer en char *name pour moins gaspiller de place
- const char * pour afficher/print IPv4 en décimal afin de formater la taille?
- option réinit le parc
- main allégé: switchcase dans fct handle(int choice)
- Sauver ou charger 1 ou plusieurs fichiers
- IPv6
- PascalCase pour les struct
- file.c et file.h ?
- annuler dernière action? | dernière suppression?



## Network Manager 
**Projet fin de cours Programmation Procédurale ITLg**

*Bac Info orientation réseau et Télécom*

Langage C

Décembre 2026

## Choix pour le projet

- encoder une adresse IP va de pair avec un encodage de masque de réseau et vice-versa

## Compilation
```gcc -Wall -Wextra -Wpedantic -std=c23 *.c -o prog```

## BONUS:

- ajout IPv6

- en ligne de commandes, en paramètres lors du lancement du programme

 => utiliser argc / argv pour récupérer les arguments via
    -h : info général du programme
    -v : infos projet 2026 PP
    -a : add a device
    -s: affiche le parc d'équipements

- charger , sauvegarder des fichiers au choix

