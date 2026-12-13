#include <stdbool.h>
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../include/device.h"
#include "../include/network.h"
#include "../include/display.h"
#include "../include/constants.h"

/****************************
******  ORDER NETWORK  ******
*****************************/

static void swapDevice(Device *t[], int tabLength, int i, int j);
static void selectionSortByIp(Device *t[], int n);


/****************************
****** DEVICE SETTERS   *****
*****************************/
// nom - type - ADRESSE IP - MASQUE - STATUT

Return_code setDeviceName(Device *device, const char newName[])
{
    assert (device != NULL && newName != NULL);

    if(strlen(newName) >= sizeof(device->name))
        return ERR_STR_LENGTH;

    strcpy(device->name, newName);
    return SUCCESS;
}

void setDeviceType(Device *device, Device_type newType)
{
    assert (device != NULL);

    device->type = newType;
}


Return_code setDeviceIpAddressAndMask(Device *device, Ipv4 address, Ipv4 mask)
{
    assert (device != NULL);

    // Vérifications

    // 1) masque contigu (tous les bits à 1 à G) 
    if(!isValidMask(mask))
        return ERR_INVALID_MASK;

    // 3) IP locale : ni publique, ni adresse du réseau ni broadcast
    Return_code result = checkLocalAddress(address, mask);

    if(result == SUCCESS)
    {
        device->ipAddress = address;
        device->subnet_mask = mask;
    }
    // Retour du return code (SUCCESS ou ERR détaillée)
    return result;

}

void setDeviceStatus(Device *device, Device_status newStatus)
{
    assert(device != NULL);

    device->status = newStatus;
}


Return_code initDevice(Device *device, const char name[], Device_type type, Ipv4 ip, Ipv4 mask, Device_status status)
{
    // gestion erreurs dev
    assert (device != NULL && name != NULL);
    
    // gestion erreurs user
    // - nom trop long
    // - addresse ip / masque non valide
    if(strlen(name) >= sizeof(device->name))
        return ERR_STR_LENGTH;

    Return_code result = checkLocalAddress(ip, mask);
    if (result != SUCCESS)
        return result;
    
    if(!isValidMask(mask))
        return ERR_INVALID_MASK;    
    
    // code d'init / ajout device
    strcpy(device->name, name);
    device->type = type;    
    device->ipAddress = ip;
    device->subnet_mask = mask;
    device->status = status;

    return SUCCESS;

}
  /****************************
  ******      GETTERS     *****
  *****************************/

void getDeviceIpv4FromStructToString(Ipv4 ipIn, char ipOut[])
{
    assert(ipOut != NULL);

    snprintf(ipOut, 16, "%u.%u.%u.%u",
        (ipIn.address >> 24) & 0xFFu,
        (ipIn.address >> 16) & 0xFFu,
        (ipIn.address >> 8)  & 0xFFu,
         ipIn.address        & 0xFFu);  
}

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
    if(pos != strlen(ipIn))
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

    /****************************
    ******  CRUD  PARK TAB  *****
    *****************************/

void initParkList(Park *park)
{
    assert (park != NULL);   

    park->header = NULL;
    park->nbOfDevice = 0;
}

//  gestion nécessaire
// - parc vide
// - insertion en tête vs au milieu /fin
// - doublon 
int addDeviceParkSortedByName(Park *park,Device newDevice)
{
    assert (park!= NULL);

    // allocation dynamique
    Device *new = (Device*) malloc (sizeof(*new));

    if(new == NULL)
    {
        fprintf(stderr, "Erreur allocation dynamique dans addDevceParkSortByName()\n");
        return -1;
    }

    *new = newDevice;

    /*** cas 1 parc vide ***/

    if(park->nbOfDevice == 0)
    {
        // copie du device dans le noeud alloué
        
        new->suivant = NULL;
        // ajout au parc
        park->header = new;
        park->nbOfDevice++;

        return 0;
    }

    /*** cas 2 ***/

    // rechercher emplacement via l ordre alphabétique et strcmp

    Device *prev = NULL;
    Device *current = park->header;

    // on avance tant que le nom du nouvel appareil est plus loin dans l'ordre alpha que le nom testé de l'élément courant
    while(current != NULL && strcmp(newDevice.name, current->name) >0)
    {
        prev = current;
        current = current->suivant;
    }  


    // si noms identiques => erreur
    // il faut exclure current != NULL pour éviter de faire planter strcmp
    if (current != NULL && strcmp(newDevice.name, current->name) == 0)
    {
        fprintf(stdout, "Erreur le nom existe déjà");

        free(new);
        return -1;
    }
    
    // on doit l'insérer alors entre le précédent et l'actuel
    new->suivant = current;

    // si nouvel élément prend la place du header
    if(prev == NULL)
        park->header = new;
    else   
        prev->suivant = new;

    park->nbOfDevice++;

    return 0;
}

int findDeviceIntoList(const Park *park, const char name[], Device **prevOut, Device **currentOut)
{
    assert(park != NULL && name != NULL && prevOut != NULL && currentOut != NULL);

    // parc vide

    if(park->nbOfDevice == 0)
    {
        puts("Parc vide: recherche impossible\n");
        return -1;
    }

    /***********************************************/
    // Chercher l'équipement et renvoyer son adresse
    /***********************************************/

    *prevOut = NULL;
    *currentOut = park->header;

    // rechercher emplacement via l ordre alphabétique et strcmp
    // on avance tant que le nom du nouvel appareil est plus loin dans l'ordre alpha que le nom testé de l'élément courant
    while(*currentOut != NULL && strcmp(name, (*currentOut)->name) >0)
    {
        *prevOut = *currentOut;
        *currentOut = (*currentOut)->suivant;
    }  

    // élément introuvable
    // si on a fait tout le tour de la liste ou si aucune correspondance
    if (*currentOut == NULL || strcmp(name, (*currentOut)->name) != 0)
        return -1;
    // sinon, il est trouvé et les adresses des équipements (le recherché et le précédent) est récupéré par l'appelant
    else 
        return 0;  
}


bool updateDeviceFromList(Park *park, Device* device)
{
    assert (park != NULL && device != NULL);

    displayCrudMenu(DISPLAY_UPDATE);
    
    return true;
}

// 4 cas à gérer
// - parc vide
// - élément non trouvé
// - suppression de la tête
// - suppression au milieu et queue
bool removeDeviceFromList(Park *park, const char name[])
{
    assert(park != NULL && name != NULL);

    /*** cas 1 ***/
    // parc vide

    if(park->nbOfDevice == 0)
    {
        puts("Parc vide: aucun élément à supprimer\n");
        return false;
    }


    // recherche élément et gestion des 3 cas restants

    Device *prev = NULL;
    Device *current = park->header;

    if(!findDeviceIntoList(park, name, &prev, &current))
    {
        fprintf(stdout, "Equipement non trouvé\n");
        return false;
    }

    /*** cas 2 ***/
    // noeud à supprimer = tête de liste
   
    if(prev == NULL)
    {
        Device *temp = park->header;
        park->header = park->header->suivant;

        park->nbOfDevice--;

        free(temp);
        return true;
    }

   
    /*** cas 3 et 4***/
    // suppression milieu et fin de liste
    // identique car si fin de liste, current->suivant == NULL

    prev->suivant = current->suivant;
    free(current);
    park->nbOfDevice--;

    return true;
}

void freePark(Park *park)
{
    assert (park != NULL);

    while(park->header != NULL)
    {
        Device *temp = park->header;
        park->header = temp->suivant;
        free(temp);
    }
    park->nbOfDevice = 0;
}


/****************************
******  SORT DEVICE    ******
*****************************/

static void swapDevice(Device *t[], int tabLength, int i, int j)
{
    assert(t != NULL && i >= 0 && i < tabLength && j >= 0 && j < tabLength);

    Device *temp = t[i];
    t[i] = t[j];
    t[j] = temp;
}

// on prend un élément à G, dans tous ceux à sa D on cherche le plus petit(min)
// si le min est plus petit que l'élément à G, on les échange
// on parcoure tout le tableau ainsi
static void selectionSortByIp(Device *t[], int n)
{
    assert(t != NULL && n > 0);

    for (int i = 0; i < n - 1; i++)
    {
        int minIdx = i;

        for (int j = i + 1; j < n; j++)
        {
            // on recherche la plus petite IP en commençant à device i + 1 
            if (t[j]->ipAddress.address < t[minIdx]->ipAddress.address) 
            {
                minIdx = j;
            }
        }

        // si le min n'est pas tout à G, on permute; sinon, il est déjà à la bonne place
        if(minIdx != i)
        {
            swapDevice(t, n, i, minIdx); 
        }
    }
}


// tri par sélection pour ordonner par IP croissant
// stockage dans tab de pointeurs device 
void sortDeviceByIp(const Park *park, Device* tab[], int n)
{
    assert(park != NULL && tab != NULL && n >= 0 && park->nbOfDevice == n);

    // cas parc vide
    if (park->nbOfDevice == 0)
    {
        printf("Le parc est vide\n");
        return;
    }

    Device *current = park->header;

    // on copie les pointeurs des devices du parc dans le tableau
    for (int i = 0; i < n; i++, current = current->suivant)
        tab[i] = current;

    // on trie les devices basés sur leur adresse ip
    selectionSortByIp(tab,n);
}


void searchDeviceByType(const Park *park, Device* tab[], int tabLength, Device_type searchType, int *nbOfCopiedDevices)
{
    assert(park != NULL && tab != NULL && nbOfCopiedDevices != NULL && tabLength >= 0 && park->nbOfDevice == tabLength);

    // cas parc vide
    if (park->nbOfDevice == 0)
    {
        printf("Le parc est vide\n");
        return;
    }

    Device *current = park->header;
    *nbOfCopiedDevices = 0;

    // on copie les pointeurs des devices du parc dans le tableau s'ils ont le bon type
    // le tableau où on copie est incrémenté seulement si un pointeur y est copié
    for (int i = 0; i < tabLength; i++, current = current->suivant)
        if(current->type == searchType)
        {
            tab[(*nbOfCopiedDevices)++] = current;
        }
}


void searchDeviceByStatus(const Park *park, Device* tab[], int tabLength, Device_status searchStatus, int *nbOfCopiedDevices)
{
    assert(park != NULL && tab != NULL && nbOfCopiedDevices != NULL && tabLength >= 0 && park->nbOfDevice == tabLength);

    // cas parc vide
    if (park->nbOfDevice == 0)
    {
        printf("Le parc est vide\n");
        return;
    }

    Device *current = park->header;
    *nbOfCopiedDevices = 0;

    // on copie les pointeurs des devices du parc dans le tableau s'ils ont le bon statut
    // le tableau où on copie est incrémenté seulement si un pointeur y est copié
    for (int i = 0; i < tabLength; i++, current = current->suivant)
        if(current->status == searchStatus)
        {
            tab[(*nbOfCopiedDevices)++] = current;
        }
}


// sortDeviceByIp obligatoire avant cette fonction (tab trié nécessaire)
// recherche dichotomique depuis un tab de pointeurs device et pas via le parc!
Device *dichotomicSearchByIp(Device *tab[], int n, Ipv4 IpIn)
{
    assert(tab != NULL && n >= 0);

    // cas parc vide
    if (n == 0)
    {
        printf("Le parc est vide\n");
        return NULL;
    }

    int begin = 0;
    int end = n - 1;

    while (begin <= end)
    {
        int middle = begin + (end - begin) / 2;

           // si bonne valeur, retourne Devce *
        if (tab[middle]->ipAddress.address == IpIn.address)
            return tab[middle];

        // si plus petit, fin vaut milieu - 1
        else if(IpIn.address < tab[middle]->ipAddress.address)        
            end = middle - 1;

        // si plus grand, début vaut milieu + 1
        else
            begin = middle + 1;
    }

    // si aucune valeur trouvée
    return NULL;
}