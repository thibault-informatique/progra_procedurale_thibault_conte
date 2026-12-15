#ifndef MANAGER_H
#define MANAGER_H

#include "park.h"
#include "constants.h"

void cleanBuffer();


/***  Getters ***/

// version simplifiée getUserChoice
// obtenir un nombre compris entre la borne minimale et maximale
void getUserChoice(int minValue, int maxValue, int *number);


bool getName(char *name, int nameLength);


/*** Setters ***/
Device_type setType();
Device_status setStatus();




/*** HANDLERS CREATE-UPDATE ***/
Return_code handleCreateDevice(Device *DevicePtr);

Return_code handleCreateOrUpdateName(Device *DevicePtr);
Return_code handleCreateOrUpdateType(Device *DevicePtr);
Return_code handleCreateOrUpdateAddressAndMask(Device *DevicePtr);
Return_code handleCreateOrUpdateStatus(Device *DevicePtr);

/*** MENUS MANAGER ***/
void handleDeviceMenu(Park *ParkPtr);

void handleSortSearchMenu(Park *ParkPtr);

void handleSavePark(const Park *ParkPtr);

void handleLoadPark(Park *ParkPtr);

void handleNetworkCalculMenu(Park *ParkPtr);

// calcul réseau depuis une adresse saisie au clavier (indépendant du parc)
void handleNetworkCalculFromAddress(void);

// calcul réseau depuis un équipement du parc
void handleNetworkCalculFromDevice(Device *DevicePtr);

//void handleAddDevce(Park *ParkPtr);
void handleAddDevice(Park *ParkPtr);

void handleReadDevice(Park *ParkPtr);

void handleUpdateDevice(Park *ParkPtr);

void handleRemoveDevice(Park *ParkPtr);

#endif