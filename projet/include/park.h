#ifndef PARK_H
#define PARK_H

#include <stdbool.h>

#include "device.h"

typedef struct
{
    Device *header;
    int nbOfDevice;
} Park;

/****************************
******  CRUD  PARK LISTE  *****
*****************************/

void initParkList(Park *park);

/*** PARK LISTE CHAINEE***/
int addDeviceParkSortedByName(Park *park, Device newDevice);

// si device trouvé => retourne 0 , -1 sinon
int findDeviceIntoList(const Park *park, const char name[], Device **prevOut, Device **currentOut);

bool updateDeviceFromList(Park *park, Device* device);
bool removeDeviceFromList(Park *park, const char name[]);

int restoreDeletedDevice(Park *p, Device *lastDeletedDevice);

void freePark(Park *park);

/****************************
*** SORT/ SEARCH DEVICE ****
*****************************/
// Pour TRIER : plutôt que de modifier toute la liste chainée
// -> création d'un tab de pointeurs qui mémorisera temporairement la liste dans l'ordre de tri demandé
// calculs dessus puis destruction lorsqu'on quitte le menu

// Le tri par IP servira uniquement à faire une recherche (tri par sélection vu la cinquantaine d'équipements)
// tri plus élaboré nécessaire si des centaines voir des milliers d'équipements à traiter
void sortDeviceByIp(const Park *park, Device* tab[], int n);

void searchDeviceByType(const Park *park, Device* tab[], int tabLength, Device_type searchType, int *nbOfCopiedDevices);
void searchDeviceByStatus(const Park *park, Device* tab[], int tabLength, Device_status searchStatus, int *nbOfCopiedDevices);

Device *dichotomicSearchByIp(Device *tab[], int n, Ipv4 IpIn);

/****************************
***    STATISTIQUES     ****
*****************************/

// statistiques globales calculées depuis le contenu réel du parc
typedef struct
{
    int totalDevices;
    int byType[NB_DEVICE_TYPES];    // indexé par Device_type
    int byStatus[NB_DEVICE_STATUS]; // indexé par Device_status
} ParkStats;

// un sous-réseau distinct avec le nombre d'équipements qu'il contient
typedef struct
{
    Ipv4 networkAddress; // calculée par getNetworkAddress() (network.c)
    Ipv4 mask;
    int nbDevices;
} SubnetStat;

void computeParkStats(const Park *park, ParkStats *stats);

// remplit subs (tableau de taille park->nbOfDevice alloué par l'appelant)
// et renvoie le nombre de sous-réseaux distincts
int collectSubnetStats(const Park *park, SubnetStat subs[]);

#endif
