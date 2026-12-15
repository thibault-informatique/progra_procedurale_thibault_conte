#ifndef DISPLAY_H
#define DISPLAY_H

#include "park.h"
#include "constants.h"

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

void displayDevicesMenu(const Park *park);

void displayCrudMenu(Crud_display_choice crud);

void displaySortSearchMenu(const Park *park);

void displayNetworkCalculMenu(const Park *park);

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

void printDecimalIpv4(const Ipv4 ip);

void printHexaIpv4(const Ipv4 ip);

void printDevice(const Device *device);

void printDeviceNameAndAddress(const Device *device);

// NB: le premier device index 0 aura la valeur n°1 pour l'utilisateur
void displayPark(Park *park);

void displayNameAndAddressFromPark(Park *park);

// page unique de statistiques du parc (calculs délégués à park.c)
void displayStat(const Park *park);



#endif