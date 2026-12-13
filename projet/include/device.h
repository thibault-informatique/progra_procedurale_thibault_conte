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

    typedef struct Device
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

#endif