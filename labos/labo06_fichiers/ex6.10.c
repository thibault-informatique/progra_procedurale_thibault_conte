#include <stdio.h>
#include <stdlib.h>
#include <windows.h>
#include <assert.h>
#include <string.h>
#include <stdint.h>

#define DEVICE_NAME_LENGTH 50
#define PARK_LENGTH 10
#define PATH_CSV_FILE "parc.csv"

#define IPV4(a,b,c,d) (((uint32_t) a << 24) | ((uint32_t) b << 16 ) | ((uint32_t) c << 8) | (uint32_t) d) 

// PARC survit à la fermeture du programme via écriture dans un fichier CSV
// TODO getDecimalIPv4 (01/12/26)

typedef enum 
{
    SUCCESS,
    ERR_STR_LENGTH,
    ERR_PUBLIC_IP,
    ERR_INVALID_DECIMAL_ADDRESS,
    ERR_INVALID_HEXA_ADDRESS,
    ERR_OCTET_SIZE,
    ERR_INVALID_LOCAL_IP,
    ERR_INVALID_MASK,
    ERR_NOT_IN_SUBNET,
    ERR_IS_NETWORK_ADDRESS,
    ERR_IS_BROADCAST,
    ERR_PARK_FULL,
    ERR_DEVICE_NOT_FOUND
} Return_code;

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

bool isDecimalBetween0And255(const int nb)
{
    return nb >= 0 && nb <= 255;
}



void printDeviceType(Device_type type)
{
    switch(type)
    {
        case ROUTER:
            puts("ROUTEUR");
            break;

        case SWITCH:
            puts("SWITCH");
            break;
        
        case FIREWALL:
            puts("FIREWALL");
            break;

        case SERVER :
            puts("SERVEUR");
            break;

        case WORKSTATION:
            puts("PC");
            break;

        case PRINTER :
            puts("IMPRIMANTE");
            break;

        case ACCESS_POINT :
            puts("POINT D'ACCES");
            break;

        case OTHER :
            puts("AUTRE");
            break;

        case UNKNOWN :
            puts("INCONNU");
            break;

        default:
            fprintf(stderr,"Erreur switch case printDeviceType");
            break;
        
    }
}

void printDeviceStatus(Device_status status)
{
    switch(status)
    {
        case STATUS_ONLINE :
            puts("en ligne");
            break;

        case STATUS_OFFLINE :
            puts("hors ligne");
            break;

        case STATUS_MAINTENANCE :
            puts("en maintenance");
            break;

        case STATUS_FAILED :
            puts("erreur");
            break;

        case STATUS_UNKNOWN :
            puts("inconnu");
            break;

        default:
            fprintf(stderr, "Erreur switch case printDeviceStatus");
            break;

    }
}

void printDecimalIpv4(const Ipv4 ip)
{
    printf("%u.%u.%u.%u", 
          (ip.address >> 24) & 0xFFu,
          (ip.address >> 16) & 0xFFu,
          (ip.address >> 8)  & 0xFFu,
           ip.address        & 0xFFu);
}


void printDevice(const Device *device)
{    
    printf("\nNom:     %s\n", device->name);
    printf("Type:    ");
    printDeviceType(device->type);
    printf("Adresse: ");
    printDecimalIpv4(device->ipAddress);
    printf("Masque:  ");
    printDecimalIpv4(device->subnet_mask);
    printf("Statut:  ");
    printDeviceStatus(device->status);
    putc('\n', stdout);
}

void displayPark(Park *park)
{
    for (int i = 0; i< park->nbOfDevice; i++)
    {
        printf("Equipement n°%d\n", i + 1);
        printDevice(&park->device[i]);
    }
}

/*** GETTERS ***/

Return_code getDeviceIpv4FromStringToStruct(char ipIn[16], Ipv4 *ipOut)
{
    assert(ipIn != NULL && ipOut != NULL);

    int octet1;
    int octet2;
    int octet3;
    int octet4;

    int pos;

    // etape 1 : recup des 4 octets depuis le tab de char buffer
    // %n récupère le nbre de caractère consommé par sscanf
    // si nbre de caractère < taille buffer alors il reste des éléments excédentaires
    if(sscanf(ipIn, "%d.%d.%d.%d%n", &octet1, 
                                        &octet2, 
                                        &octet3, 
                                        &octet4,
                                        &pos) != 4)
        return ERR_INVALID_DECIMAL_ADDRESS;

    // étape 2: sila string ipIn plus grande que pos alors valeur reçue trop grande
    if(pos != (int)strlen(ipIn))
        return ERR_INVALID_DECIMAL_ADDRESS;

    // etape 3 : vérifier que chaque octet soit compris dans la plage autorisée 0 à 255
    if(!isDecimalBetween0And255(octet1) ||
       !isDecimalBetween0And255(octet2) ||
       !isDecimalBetween0And255(octet3) ||
       !isDecimalBetween0And255(octet4))
        return ERR_OCTET_SIZE;
   
    ipOut->address = IPV4(octet1, octet2, octet3, octet4);

    return SUCCESS;
}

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

Device_status getDeviceStatusFromStringToEnum(const char *statusStr)
{
    assert(statusStr != NULL);

    if (strcmp(statusStr, "ONLINE") == 0)      return STATUS_ONLINE;
    if (strcmp(statusStr, "OFFLINE") == 0)     return STATUS_OFFLINE;
    if (strcmp(statusStr, "MAINTENANCE") == 0) return STATUS_MAINTENANCE;
    if (strcmp(statusStr, "FAILED") == 0)      return STATUS_FAILED;

    return STATUS_UNKNOWN;   // pour toute valeur inattendue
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

// Charge le parc depuis un fichier .csv
// 0 si bon déroulement -1 si erreur
int chargerParc(Park *p, const char *chemin)
{
    assert(p != NULL && chemin != NULL);

    char ligne[256] = {'\0'};
    int i = 0; // indice pour le numéro du Device
    int numLigne = 0;

    // ouverture fichier
    FILE *f = fopen(chemin, "r");
    

    if (f == NULL) { perror(chemin); return -1;}

    // on saute l'en-tête du .csv    
    fgets(ligne , sizeof(ligne), f);

    // lecture et récupération des données ligne par ligne tant que pas EOF et que place dans le parc
    while (fgets(ligne, sizeof(ligne), f) && i < PARK_LENGTH)
    {
        // pour stockage des strings temporaires avant conversion en struct Device_type, _status ou IPv4

        char deviceAddress[16] = {'\0'};
        char deviceSubnetMask[16] = {'\0'};
        char deviceStatus[30] = {'\0'};
        char deviceType[20] = {'\0'};

        numLigne++;

        // récupération des valeurs d'une ligne du fichier .csv
        // "name;device_type;device_status;ipv4_address;subnet_mask;"

        // si ligne anormale, on la saute
        // [^;\r\n] pour exclure si dernier caractère retour à la ligne dans ligne du .csv
        if(sscanf(ligne, "%49[^;];%19[^;];%29[^;];%15[^;];%15[^;\r\n]",
            p->device[i].name,
            deviceType,
            deviceStatus,
            deviceAddress,
            deviceSubnetMask) != 5)
        {
            fprintf(stderr, "Ligne (%d) mal formée dans %s : ignorée \n", numLigne ,chemin);
        }
        // sinon, on l'intègre au parc
        else
        {
            // conversion de string vers Device_type
            p->device[i].type = getDeviceTypeFromStringToEnum(deviceType);
            // conversion de string vers Device_status
            p->device[i].status = getDeviceStatusFromStringToEnum(deviceStatus);
            // 2x conversion de string vers struct Ipv4

            if(getDeviceIpv4FromStringToStruct(deviceAddress, &p->device[i].ipAddress) != SUCCESS)
            {
                fprintf(stderr, "Erreur conversion IPv4 de string vers struct dans chargerparc()");
                fclose(f);
                return -1;
            }
            
            if(getDeviceIpv4FromStringToStruct(deviceSubnetMask, &p->device[i].subnet_mask) != SUCCESS)
            {
                fprintf(stderr, "Erreur conversion IPv4 de string vers struct dans chargerparc()");
                fclose(f);
                return -1;
            }

            p->nbOfDevice = ++i;
        }
    }
    // fermeture du fichier ouvert en lecture
    if (fclose(f) != 0) 
    { 
        perror(chemin); 
        return -1;
    }
    else 
        return 0;
}

int main(void)
{
    SetConsoleOutputCP(CP_UTF8);
    
   /* Park park = {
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

    */

    Park park = {0};


    displayPark(&park);

    chargerParc(&park, PATH_CSV_FILE);

    displayPark(&park);

    return EXIT_SUCCESS;
}