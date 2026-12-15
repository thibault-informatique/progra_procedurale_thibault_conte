# TODO 14/11/26

4. Calculs réseau à finir

7. Ecriture correcte du README.md : para par ex lors de l'éxecution du programme

0. Amélioration:
- struct Device => membre name[] a intérêt à passer en char *name pour moins gaspiller de place
- const char * pour afficher/print IPv4 en décimal afin de formater la taille?




## Network Manager 
**Projet fin de cours Programmation Procédurale ITLg**

*Bac Info orientation réseau et Télécom*

Langage C

Décembre 2026

## Choix pour le projet

- encoder une adresse IP va de pair avec un encodage de masque de réseau et vice-versa

## Compilation via Makefile
mingw32-make run

### Version simplifiée :
```gcc -Wall -Wextra -Wpedantic -std=c23 *.c -o prog```

## Idées d'amélioration future:

- ajout IPv6

- main allégé: switchcase dans fct handle(int choice)

- main: option réinit le parc

- passer paramètres en ligne de commandes lors du lancement du programme (int argc, char **argv)

 => utiliser argc / argv pour récupérer les arguments via
    -h : info général du programme
    -v : infos projet 2026 PP
    -a : add a device
    -s: affiche le parc d'équipements

- charger , sauvegarder permet de choisir le nom du fichier à sauvegarder/charger

- algorithmes récursifs => tri par sélection récursif || recherche dichotomique récursive

- annuler dernière action? | dernière suppression?

