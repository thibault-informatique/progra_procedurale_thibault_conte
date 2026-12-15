#ifndef NETWORK_H
#define NETWORK_H

#include <stdbool.h>

#include "device.h"
#include "constants.h"

// structure pour contenir calculs réseaux
typedef struct 
{
    Ipv4 networkAddress;
    Ipv4 broadcastAddress;
    unsigned short prefix; 
}NetworkCalcul;


bool isDecimalBetween0And255(const int nb);

Return_code checkLocalAddress(Ipv4 Ip, Ipv4 Mask);

bool isSameSubnet(Ipv4 NewIp, Ipv4 Mask, Ipv4 NetworkAddress);



// pour qu'un masque soit valide il faut que tous les bits soient contigus à 1
bool isValidMask(Ipv4 SubnetMask);

bool isPrivateIPv4Address(Ipv4 Address);

bool userConfirmInput();

Return_code setHexaIpv4Address(Ipv4 *NewIp);
Return_code setDecimalIpv4Address(Ipv4 *NewIp);


/****************************
**** NETWORK CALCULATION ****
*****************************/

Return_code getNetworkAddress(Ipv4 Ip, Ipv4 Mask, Ipv4 *NetworkAddress);

Return_code getBroadcast(Ipv4 Ip, Ipv4 Mask, Ipv4 *BroadcastAddress);

unsigned short getPrefix(Ipv4 Mask);

// récupérer les résultats des calculs réseaux dans une structure
Return_code calculateNetwork(Ipv4 Address, Ipv4 Mask, NetworkCalcul *Results);



#endif