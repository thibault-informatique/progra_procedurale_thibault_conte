#ifndef DEVICE_H
    #define DEVICE_H

    #include <stdint.h> // types entiers à largeurs fixe (dont la taille en bits est garantie, indépendamment de la plateforme) / utile pour le réseau
    #include <stdbool.h>

    #include "constants.h"

    /*************************
    ****** ADRESSES IPv4 *****
    **************************/

    // TODO: fct calcul reseau + fct calcul prefixe "human readable" en /... 

    // Pourquoi une structure Ipv4 et pourquoi unint32_t via <stdint.h> ?

    // créer une struct permet de typer "adresse IPv4" et donc de comparer uniqument 
    // des adresses IPv4 avec d'autres adresses IPv4 => vérifiable par compilateur (ex: calculs réseaux)
    // choix de valider les adresses par fct lors de la création/ modification des devices

    // uint32_t impose 32 bits pour stocker l'addresse IPv4 (portage)
    typedef struct 
    {
        uint32_t address; // IPv4 (32bits) unsigned int qui fait exactement 32 bits       
    } Ipv4;    
    
     /* AMELIORATION IPv6

    typedef struct 
    {
        uint8_t bytes[16]; // IPv6 (128bits) soit 16 * 8 bits
    } Ipv6;
    */


    /****************************
    ****** MACHINES RESEAUX *****
    *****************************/

    /*** ENUM ET STRUCT ***/

    typedef enum 
    {
        ROUTER,
        SWITCH,
        FIREWALL,
        SERVER,
        WORKSTATION,
        PRINTER,
        ACCESS_POINT,
        OTHER,
        UNKNOWN
    } Device_type;

    typedef enum 
    {
        STATUS_ONLINE,
        STATUS_OFFLINE,
        STATUS_MAINTENANCE,
        STATUS_FAILED,
        STATUS_UNKNOWN
        
    } Device_status;

// nombre de valeurs des enums ci-dessus (utile pour des tableaux indexés par enum, ex: statistiques)
#define NB_DEVICE_TYPES  9
#define NB_DEVICE_STATUS 5

    typedef struct Device
    {
        char name[DEVICE_NAME_LENGTH];
        Device_type type;
        Ipv4 ipAddress;
        Ipv4 subnet_mask;
        Device_status status;

        struct Device *suivant;

    } Device;

    /*** SETTERS ***/
    
    // nom - type - ADRESSE IP - MASQUE - STATUT

    Return_code setDeviceName(Device *DevicePtr, const char newName[]);    

    void setDeviceType(Device *DevicePtr, Device_type newType);

    Return_code setDeviceIpAddressAndMask(Device *DevicePtr, Ipv4 Address, Ipv4 Mask);

    void setDeviceStatus(Device *DevicePtr, Device_status newStatus);

    /*** GETTERS ***/
    // mettre IpOut[16] documente le fait que la string doit faire une taille de 16 - '\0'
    void getDeviceIpv4FromStructToString(Ipv4 IpIn, char IpOut[16]);
    Return_code getDeviceIpv4FromStringToStruct(char IpIn[16], Ipv4 *IpOut);

    void getDeviceStatusFromEnumToString(Device_status status, char statusOut[30]);
    Device_type getDeviceTypeFromStringToEnum(const char *typeStr);

    void getDeviceTypeFromEnumToString(Device_type type, char typeOut[20]);    
    Device_status getDeviceStatusFromStringToEnum(const char *statusStr);

    Return_code initDevice(Device *DevicePtr, const char name[], Device_type type, Ipv4 Ip, Ipv4 Mask, Device_status status);

#endif
