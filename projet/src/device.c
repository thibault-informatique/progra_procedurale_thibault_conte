#include <stdbool.h>
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../include/device.h"
#include "../include/network.h"
#include "../include/constants.h"


/****************************
****** DEVICE SETTERS   *****
*****************************/
// nom - type - ADRESSE IP - MASQUE - STATUT

Return_code setDeviceName(Device *DevicePtr, const char newName[])
{
    assert (DevicePtr != NULL && newName != NULL);

    if(strlen(newName) >= sizeof(DevicePtr->name))
        return ERR_STR_LENGTH;

    strcpy(DevicePtr->name, newName);
    return SUCCESS;
}

void setDeviceType(Device *DevicePtr, Device_type newType)
{
    assert (DevicePtr != NULL);

    DevicePtr->type = newType;
}


Return_code setDeviceIpAddressAndMask(Device *DevicePtr, Ipv4 Address, Ipv4 Mask)
{
    assert (DevicePtr != NULL);

    // Vérifications

    // 1) masque contigu (tous les bits à 1 à G) 
    if(!isValidMask(Mask))
        return ERR_INVALID_MASK;

    // 3) IP locale : ni publique, ni adresse du réseau ni broadcast
    Return_code result = checkLocalAddress(Address, Mask);

    if(result == SUCCESS)
    {
        DevicePtr->ipAddress = Address;
        DevicePtr->subnet_mask = Mask;
    }
    // Retour du return code (SUCCESS ou ERR détaillée)
    return result;

}

void setDeviceStatus(Device *DevicePtr, Device_status newStatus)
{
    assert(DevicePtr != NULL);

    DevicePtr->status = newStatus;
}


Return_code initDevice(Device *DevicePtr, const char name[], Device_type type, Ipv4 Ip, Ipv4 Mask, Device_status status)
{
    // gestion erreurs dev
    assert (DevicePtr != NULL && name != NULL);
    
    // gestion erreurs user
    // - nom trop long
    // - addresse Ip / masque non valide
    if(strlen(name) >= sizeof(DevicePtr->name))
        return ERR_STR_LENGTH;

    Return_code result = checkLocalAddress(Ip, Mask);
    if (result != SUCCESS)
        return result;
    
    if(!isValidMask(Mask))
        return ERR_INVALID_MASK;    
    
    // code d'init / ajout DevicePtr
    strcpy(DevicePtr->name, name);
    DevicePtr->type = type;    
    DevicePtr->ipAddress = Ip;
    DevicePtr->subnet_mask = Mask;
    DevicePtr->status = status;

    return SUCCESS;

}
  /****************************
  ******      GETTERS     *****
  *****************************/

void getDeviceIpv4FromStructToString(Ipv4 IpIn, char IpOut[16])
{
    assert(IpOut != NULL);

    snprintf(IpOut, 16, "%u.%u.%u.%u",
        (IpIn.address >> 24) & 0xFFu,
        (IpIn.address >> 16) & 0xFFu,
        (IpIn.address >> 8)  & 0xFFu,
         IpIn.address        & 0xFFu);  
}

Return_code getDeviceIpv4FromStringToStruct(char IpIn[16], Ipv4 *IpOut)
{
    assert(IpIn != NULL && IpOut != NULL);

    int octet1;
    int octet2;
    int octet3;
    int octet4;

    int pos;

    // etape 1 : recup des 4 octets depuis le tab de char buffer
    // %n récupère le nbre de caractère consommé par sscanf
    // si nbre de caractère < taille buffer alors il reste des éléments excédentaires
    if(sscanf(IpIn, "%d.%d.%d.%d%n", &octet1, 
                                        &octet2, 
                                        &octet3, 
                                        &octet4,
                                        &pos) != 4)
        return ERR_INVALID_DECIMAL_ADDRESS;

    // étape 2: si la string IpIn plus grande que pos alors valeur reçue trop grande
    if(pos != (int)strlen(IpIn))
        return ERR_INVALID_DECIMAL_ADDRESS;

    // etape 3 : vérifier que chaque octet soit compris dans la plage autorisée 0 à 255
    if(!isDecimalBetween0And255(octet1) ||
       !isDecimalBetween0And255(octet2) ||
       !isDecimalBetween0And255(octet3) ||
       !isDecimalBetween0And255(octet4))
        return ERR_OCTET_SIZE;
   
    IpOut->address = IPV4(octet1, octet2, octet3, octet4);

    return SUCCESS;
}

void getDeviceStatusFromEnumToString(Device_status status, char statusOut[30])
{
    assert(statusOut != NULL);

    switch (status)
    {
        case STATUS_ONLINE:      snprintf(statusOut, 30, "ONLINE");      break;
        case STATUS_OFFLINE:     snprintf(statusOut, 30, "OFFLINE");     break;
        case STATUS_MAINTENANCE: snprintf(statusOut, 30, "MAINTENANCE"); break;
        case STATUS_FAILED:      snprintf(statusOut, 30, "FAILED");      break;
        case STATUS_UNKNOWN:     snprintf(statusOut, 30, "UNKNOWN");     break;
        default:                 snprintf(statusOut, 30, "UNKNOWN");     break;
    }
}

Device_status getDeviceStatusFromStringToEnum(const char *statusStr)
{
    assert(statusStr != NULL);

    if (strcmp(statusStr, "ONLINE") == 0)      return STATUS_ONLINE;
    if (strcmp(statusStr, "OFFLINE") == 0)     return STATUS_OFFLINE;
    if (strcmp(statusStr, "MAINTENANCE") == 0) return STATUS_MAINTENANCE;
    if (strcmp(statusStr, "FAILED") == 0)      return STATUS_FAILED;

    return STATUS_UNKNOWN;   // pour toute valeur inattendue
}

void getDeviceTypeFromEnumToString(Device_type type, char typeOut[20])
{
    assert(typeOut != NULL);

    switch (type)
    {
        case ROUTER:       snprintf(typeOut, 20, "ROUTER");       break;
        case SWITCH:       snprintf(typeOut, 20, "SWITCH");       break;
        case FIREWALL:     snprintf(typeOut, 20, "FIREWALL");     break;
        case SERVER:       snprintf(typeOut, 20, "SERVER");       break;
        case WORKSTATION:  snprintf(typeOut, 20, "WORKSTATION");  break;
        case PRINTER:      snprintf(typeOut, 20, "PRINTER");      break;
        case ACCESS_POINT: snprintf(typeOut, 20, "ACCESS_POINT"); break;
        case OTHER:        snprintf(typeOut, 20, "OTHER");        break;
        case UNKNOWN:      snprintf(typeOut, 20, "UNKNOWN");      break;
        default:           snprintf(typeOut, 20, "UNKNOWN");      break;
    }
}

Device_type getDeviceTypeFromStringToEnum(const char *typeStr)
{
    assert(typeStr != NULL);

    if (strcmp(typeStr, "ROUTER") == 0)       return ROUTER;
    if (strcmp(typeStr, "SWITCH") == 0)       return SWITCH;
    if (strcmp(typeStr, "FIREWALL") == 0)     return FIREWALL;
    if (strcmp(typeStr, "SERVER") == 0)       return SERVER;
    if (strcmp(typeStr, "WORKSTATION") == 0)  return WORKSTATION;
    if (strcmp(typeStr, "PRINTER") == 0)      return PRINTER;
    if (strcmp(typeStr, "ACCESS_POINT") == 0) return ACCESS_POINT;
    if (strcmp(typeStr, "OTHER") == 0)        return OTHER;

    return UNKNOWN;   // pour toute valeur inattendue
}