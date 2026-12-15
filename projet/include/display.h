#ifndef DISPLAY_H
#define DISPLAY_H

#include "park.h"
#include "constants.h"
#include "network.h"

typedef enum: unsigned char
{
    DISPLAY_CREATE,
    DISPLAY_READ,
    DISPLAY_UPDATE,
    DISPLAY_DELETE

} Crud_display_choice;

/*** AFFICHAGE message Return_code ***/

void displayMessageReturnCode(Return_code code);

/***  AFFICHAGE DES MENUS ***/
void displayMainPage(void);

void displayDevicesMenu(const Park *ParkPtr);

void displayCrudMenu(Crud_display_choice crud);

void displaySortSearchMenu(const Park *ParkPtr);

void displayNetworkCalculMenu(const Park *ParkPtr);

/***  AFFICHAGE DES SOUS MENUS ***/

void displayCreateDeviceMenu(int milestone);

void displayAddDeviceMenu();

void displayChoosePartOfDeviceToUpdate();

void displayDeviceType();

void displayDeviceStatus();

void displayChooseDeviceForNetworkCalcul(void);

void displayEndMessage();

/***  AFFICHAGE AUTRE***/

void displaySetHexaIpv4Address();
void displaySetDecimalIpv4Address();

void printAddressError(Return_code code);

void printTryAgainChoice();

void printAskConfirmation();

void printDecimalIpv4(const Ipv4 Ip);

void printHexaIpv4(const Ipv4 Ip);

void printDevice(const Device *DevicePtr);

void printDeviceNameAndAddress(const Device *DevicePtr);

// NB: le premier DevicePtr index 0 aura la valeur n°1 pour l'utilisateur
void displayPark(Park *ParkPtr);

void displayNameAndAddressFromPark(Park *ParkPtr);

// page unique de statistiques du parc (calculs délégués à park.c)
void displayStat(const Park *ParkPtr);

// affichage des résultats d'un calcul réseau
void displayNetworkCalculResults(Ipv4 Address, Ipv4 Mask, const NetworkCalcul *Results);



#endif