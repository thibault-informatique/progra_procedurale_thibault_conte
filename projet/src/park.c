#include <stdbool.h>
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../include/park.h"
#include "../include/display.h"
#include "../include/network.h"

/****************************
******  ORDER NETWORK  ******
*****************************/

static void swapDevice(Device *t[], int tabLength, int i, int j);
static void selectionSortByIp(Device *t[], int n);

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


/****************************
***    STATISTIQUES     ****
*****************************/

void computeParkStats(const Park *park, ParkStats *stats)
{
    assert(park != NULL && stats != NULL);

    stats->totalDevices = park->nbOfDevice;

    for(int i = 0; i < NB_DEVICE_TYPES; i++)
        stats->byType[i] = 0;
    for(int i = 0; i < NB_DEVICE_STATUS; i++)
        stats->byStatus[i] = 0;

    // parcours de la liste réelle : stats toujours à jour du contenu du parc
    for(const Device *d = park->header; d != NULL; d = d->suivant)
    {
        // incrémente la valeur du tableau correspondant au type (d->type)
        // ex si un switch => la case "switch" vaudra + 1 dans le tableau
        stats->byType[d->type]++;
        stats->byStatus[d->status]++;
    }
}

int collectSubnetStats(const Park *park, SubnetStat subs[])
{
    assert(park != NULL && subs != NULL);

    int nbSubnets = 0;

    for(const Device *d = park->header; d != NULL; d = d->suivant)
    {
        // le calcul réseau est délégué à network.c (pas de & brut ici)
        Ipv4 net = {0};
        if(getNetworkAddress(d->ipAddress, d->subnet_mask, &net) != SUCCESS)
            continue; // masque invalide : on ignore ce device

        int found = -1;
        for(int i = 0; i < nbSubnets; i++)
            // vérifie si couple adresse réseau / masque est connu
            if(subs[i].networkAddress.address == net.address &&
               subs[i].mask.address == d->subnet_mask.address)
            {
                found = i;
                break;
            }
        // si sous réseau pas connu, on crée une nouvelle entrée avec Device = 1
        if(found == -1)
        {
            subs[nbSubnets].networkAddress = net;
            subs[nbSubnets].mask = d->subnet_mask;
            subs[nbSubnets].nbDevices = 1;
            nbSubnets++;
        }
        // sinon on incrémente simplement le nbre de Devices
        else
            subs[found].nbDevices++;
    }

    return nbSubnets;
}