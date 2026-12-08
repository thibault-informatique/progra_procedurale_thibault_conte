#ifndef DEVICE_H
    #define DEVICE_H

    #include <stdint.h> // types entiers à largeurs fixe (dont la taille en bits est garantie, indépendamment de la plateforme) / utile pour le réseau
    #include <stdbool.h>

    #include "constants.h"

    /*************************
    ****** ADRESSES IPv4 *****
    **************************/

    // TODO: fct calcul reseau + fct calcul prefixe "human readable" en /... 

    // créer une struct permet une sécurité de type => vérif compilateur possible lors des calculs réseaux
    // choix de valider les adresses par fct lors de la création/ modification des devices

    // utilité d'avoir un champ adresse valide dans la struct Ipv4?  si récup adresses "sales" d'un inventaire 
    // ou si machine découverte sur le réseau dont l'adresse n'a pu être vérifiée

    // struct IPv4 en 32 bits imposés (uint32_t std)
    // utilité : gateway, dns, broadcast,... (sans masque ou préfixe)
    typedef struct 
    {
        uint32_t address; // IPv4 (32bits) unsigned int qui fait exactement 32 bits       
    } Ipv4;    
    
    /*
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

    typedef struct 
    {
        char name[DEVICE_NAME_LENGTH];
        Device_type type;
        Ipv4 ipAddress;
        Ipv4 subnet_mask;
        Device_status status;

        struct Device *suivant;

    } Device;

    typedef struct 
    {
        Device *header;
        int nbOfDevice;
    } Park;
    

    /*** SETTERS ***/
    
    // nom - type - ADRESSE IP - MASQUE - STATUT

    Return_code setDeviceName(Device *device, const char newName[]);    

    void setDeviceType(Device *device, Device_type newType);

    Return_code setDeviceIpAddressAndMask(Device *device, Ipv4 address, Ipv4 mask);

    void setDeviceStatus(Device *device, Device_status newStatus);

    /*** GETTERS ***/

    void getDeviceIpv4FromStructToString(Ipv4 ipIn, char ipOut[16]);
    Return_code getDeviceIpv4FromStringToStruct(char ipIn[], Ipv4 *ipOut);

    void getDeviceStatusFromEnumToString(Device_status status, char statusOut[30]);
    Device_type getDeviceTypeFromStringToEnum(const char *typeStr);

    void getDeviceTypeFromEnumToString(Device_type type, char typeOut[20]);    
    Device_status getDeviceStatusFromStringToEnum(const char *statusStr);


    // TODO après cours double **
    Return_code initDevice(Device *device, const char name[], Device_type type, Ipv4 ip, Ipv4 mask, Device_status status);



    // TODO PARK à mettre dans le manager / park_manager.h et .c
    /****************************
    ******  CRUD  PARK TAB  *****
    *****************************/
    bool initPark(Park *park);

    // CRUD
    Return_code addDevice(Park *park, Device *device);

    // si device trouvé => retourne sa position (index) dans le park , -1 sinon
    int findDevice(Park *park, const char name[]);
    bool updateDevice(Park *park, Device* device);
    bool removeDevice(Park *park, const char name[]);
    
    /****************************
    ******  CRUD  PARK LISTE  *****
    *****************************/

    void initParkList(Park *park);

    /*** PARK LISTE CHAINEE***/
    int addDeviceParkSortedByName(Park *park,Device newDevice);

    // si device trouvé => retourne 0 , -1 sinon
    int findDeviceIntoList(const Park *park, const char name[], Device **prevOut, Device **currentOut);
    
    bool updateDeviceFromList(Park *park, Device* device);
    bool removeDeviceFromList(Park *park, const char name[]);

    int restoreDeletedDevice(Park *p, Device *lastDeletedDevice);

    void freePark(Park *park);

#endif