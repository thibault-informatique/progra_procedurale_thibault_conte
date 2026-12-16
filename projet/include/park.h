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

void initParkList(Park *ParkPtr);

/*** PARK LISTE CHAINEE***/
int addDeviceParkSortedByName(Park *ParkPtr, Device NewDevice);

// si DevicePtr trouvé => retourne 0 , -1 sinon
int findDeviceIntoList(const Park *ParkPtr, const char name[], Device **prevOut, Device **currentOut);

bool updateDeviceFromList(Park *ParkPtr, Device* DevicePtr);
bool removeDeviceFromList(Park *ParkPtr, const char name[]);

int restoreDeletedDevice(Park *P, Device *LastDeletedDevice);

void freePark(Park *ParkPtr);

/****************************
*** SORT/ SEARCH DEVICE ****
*****************************/
// Pour TRIER : plutôt que de modifier toute la liste chainée
// -> création d'un tab de pointeurs qui mémorisera temporairement la liste dans l'ordre de tri demandé
// calculs dessus puis destruction lorsqu'on quitte le menu

// Le tri par IP servira uniquement à faire une recherche (tri par sélection vu la cinquantaine d'équipements)
// tri plus élaboré nécessaire si des centaines voir des milliers d'équipements à traiter
void sortDeviceByIp(const Park *ParkPtr, Device* tab[], int n);
void sortDeviceByName(const Park *ParkPtr, Device* tab[], int n);

void searchDeviceByType(const Park *ParkPtr, Device* tab[], int tabLength, Device_type searchType, int *nbOfCopiedDevices);
void searchDeviceByStatus(const Park *ParkPtr, Device* tab[], int tabLength, Device_status searchStatus, int *nbOfCopiedDevices);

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

void computeParkStats(const Park *ParkPtr, ParkStats *Stats);

// remplit Subs (tableau de taille ParkPtr->nbOfDevice alloué par l'appelant)
// et renvoie le nombre de sous-réseaux distincts
int collectSubnetStats(const Park *ParkPtr, SubnetStat Subs[]);

#endif
