# TODO 14/11/26

1. gerer affichage parc réseau vide !

4. Recherche, filtre, tri (consigne 3.2)

- recherche dichotomique par IP

Recherche par nom (déjà fait via findDevice), par IP; filtres par type/état; tris (nom, IP, type). C'est là que tu pourras utiliser la transmission de fonctions en argument (critère d'évaluation) — ex. Device* findDeviceBy(Park*, bool (*predicate)(const Device*)).
5. Plus tard (selon avancement du cours) — park dynamique (double ** mentionné dans ton TODO), 
- persistance fichier (2 propositions: charger tout le parc et sauvegarder tout le parc en cours (RAM vers NVRAM))
- algorithmes récursifs.

6. Vérifier tous les TODO

7. Ecriture correcte du README.md : para par ex lors de l'éxecution du programme

8. Vérifier makefile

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



Ensuite seulement : les calculs réseau (§3.3 — adresse réseau, broadcast, /préfixe — les TODO de device.h), puis recherche/tri (§3.2), stats (§3.6), et sauvegarde fichier (§3.5) en tout dernier.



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

