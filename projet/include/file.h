#ifndef FILE_H
#define FILE_H

#include "park.h"

// Sauvegarde le parc dans un fichier .csv
// ATTENTION écrase ou crée un nouveau fichier au besoin
// 0 si succès | -1 si erreur
int saveParkInCsv(const Park *P, const char *filePath);

// Charge le parc depuis un fichier .csv
// x appareils si bon déroulement | -1 si erreur
int loadParkFromCsv(Park *P, const char *filePath);

#endif
