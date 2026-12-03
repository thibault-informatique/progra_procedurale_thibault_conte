#include <stdio.h>
#include <stdlib.h>
#include <windows.h>
#include <assert.h>
#include <stdint.h>

#define DEVICE_NAME_LENGTH 50
#define PARK_LENGTH 10
#define PATH_CSV_FILE "parc.csv"

#define IPV4(a,b,c,d) (((uint32_t) a << 24) | ((uint32_t) b << 16 ) | ((uint32_t) c << 8) | (uint32_t) d) 

// PARC survit à la fermeture du programme via écriture dans un fichier CSV
// TODO getDecimalIPv4 (01/12/26)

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
    uint32_t address; // IPv4 (32bits) unsigned int qui fait exactement 32 bits       
} Ipv4;    


typedef struct 
{
    char name[DEVICE_NAME_LENGTH];
    Device_type type;
    Ipv4 ipAddress;
    Ipv4 subnet_mask;
    Device_status status;

} Device;

typedef struct 
{
    Device device[PARK_LENGTH];
    int nbOfDevice;
} Park;

/*** GETTERS ***/

void getDeviceIpv4FromStructToString(Ipv4 ipIn, char ipOut[16])
{
    assert(ipOut != NULL);

    snprintf(ipOut, 16, "%u.%u.%u.%u",
        (ipIn.address >> 24) & 0xFFu,
        (ipIn.address >> 16) & 0xFFu,
        (ipIn.address >> 8)  & 0xFFu,
         ipIn.address        & 0xFFu);  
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


//Sauvegarde le parc dans un fichier .csv
// ATTENTION écrase ou crée un nouveau fichier au besoin
// 0 si succès | -1 si erreur
int sauvegarderParc(const Park *p, const char *chemin)
{
    assert(p != NULL && chemin != NULL);

    char deviceAddress[16] = {'\0'};
    char deviceSubnetMask[16] = {'\0'};
    char deviceStatus[30] = {'\0'};
    char deviceType[20] = {'\0'};

    FILE *file = fopen(PATH_CSV_FILE, "w");

    if(file == NULL) { perror(PATH_CSV_FILE); return -1;}

    // 1) création en-tête fichier csv
    fprintf(file, "name;device_type;device_status;ipv4_address;subnet_mask;\n");

    // 2) insertion d'un device par ligne
    for (int i = 0; i < p->nbOfDevice; i++)
    {
        getDeviceTypeFromEnumToString(p->device[i].type, deviceType);
        getDeviceStatusFromEnumToString(p->device[i].status, deviceStatus);
        getDeviceIpv4FromStructToString(p->device[i].ipAddress, deviceAddress);
        getDeviceIpv4FromStructToString(p->device[i].subnet_mask, deviceSubnetMask);
        
        fprintf(file,"%s;%s;%s;%s;%s\n",
            p->device[i].name,
            deviceType,
            deviceStatus,
            deviceAddress,
            deviceSubnetMask);             
    }

    if (fclose(file) != 0)   // flush + fermeture, détecte aussi les erreurs d'écriture
    {
        perror(chemin);
        return -1;
    }


    return 0;
}

int chargerParc(Park *p, const char *chemin);

int main(void)
{

    Park park = {
    .device = {
        [0] = { .name = "Routeur maison", .type = ROUTER,      .ipAddress = { IPV4(192,168,1,1) },  .subnet_mask = { IPV4(255,255,255,0) }, .status = STATUS_ONLINE },
        [1] = { .name = "Switch maison",  .type = SWITCH,      .ipAddress = { IPV4(192,168,1,2) },  .subnet_mask = { IPV4(255,255,255,0) }, .status = STATUS_ONLINE },
        [2] = { .name = "PC bureau",      .type = WORKSTATION, .ipAddress = { IPV4(192,168,1,10) }, .subnet_mask = { IPV4(255,255,255,0) }, .status = STATUS_OFFLINE },
        [3] = { .name = "Imprimante brother DCP-L3560CDW", .type = PRINTER, .ipAddress = { IPV4(192,168,1,254) }, .subnet_mask = { IPV4(255,255,255,0) }, .status = STATUS_MAINTENANCE },
        [4] = { .name = "NAS",            .type = SERVER,      .ipAddress = { IPV4(192,168,1,2) },  .subnet_mask = { IPV4(255,255,255,0) }, .status = STATUS_FAILED }
    },
    .nbOfDevice = 5
    };

    sauvegarderParc(&park, PATH_CSV_FILE);

    return EXIT_SUCCESS;
}