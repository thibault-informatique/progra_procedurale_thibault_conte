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
static void selectionSortByName(Device *t[], int n);

/****************************
******  CRUD  PARK TAB  *****
*****************************/

void initParkList(Park *ParkPtr)
{
    assert (ParkPtr != NULL);

    ParkPtr->header = NULL;
    ParkPtr->nbOfDevice = 0;
}

//  gestion nécessaire
// - parc vide
// - insertion en tête vs au milieu /fin
// - doublon
int addDeviceParkSortedByName(Park *ParkPtr,Device NewDevice)
{
    assert (ParkPtr!= NULL);

    // allocation dynamique
    Device *New = (Device*) malloc (sizeof(*New));

    if(New == NULL)
    {
        fprintf(stderr, "Erreur allocation dynamique dans addDevceParkSortByName()\n");
        return -1;
    }

    *New = NewDevice;

    /*** cas 1 parc vide ***/

    if(ParkPtr->nbOfDevice == 0)
    {
        // copie du DevicePtr dans le noeud alloué

        New->suivant = NULL;
        // ajout au parc
        ParkPtr->header = New;
        ParkPtr->nbOfDevice++;

        return 0;
    }

    /*** cas 2 ***/

    // rechercher emplacement via l ordre alphabétique et strcmp

    Device *Prev = NULL;
    Device *Current = ParkPtr->header;

    // on avance tant que le nom du nouvel appareil est plus loin dans l'ordre alpha que le nom testé de l'élément courant
    while(Current != NULL && strcmp(NewDevice.name, Current->name) >0)
    {
        Prev = Current;
        Current = Current->suivant;
    }

    // si noms identiques => erreur
    // il faut exclure Current != NULL pour éviter de faire planter strcmp
    if (Current != NULL && strcmp(NewDevice.name, Current->name) == 0)
    {
        fprintf(stdout, "Erreur le nom existe déjà");

        free(New);
        return -1;
    }

    // on doit l'insérer alors entre le précédent et l'actuel
    New->suivant = Current;

    // si nouvel élément prend la place du header
    if(Prev == NULL)
        ParkPtr->header = New;
    else
        Prev->suivant = New;

    ParkPtr->nbOfDevice++;

    return 0;
}

int findDeviceIntoList(const Park *ParkPtr, const char name[], Device **prevOut, Device **currentOut)
{
    assert(ParkPtr != NULL && name != NULL && prevOut != NULL && currentOut != NULL);

    // parc vide

    if(ParkPtr->nbOfDevice == 0)
    {
        puts("Parc vide: recherche impossible\n");
        return -1;
    }

    /***********************************************/
    // Chercher l'équipement et renvoyer son adresse
    /***********************************************/

    *prevOut = NULL;
    *currentOut = ParkPtr->header;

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


bool updateDeviceFromList(Park *ParkPtr, Device* DevicePtr)
{
    assert (ParkPtr != NULL && DevicePtr != NULL);

    displayCrudMenu(DISPLAY_UPDATE);

    return true;
}

// 4 cas à gérer
// - parc vide
// - élément non trouvé
// - suppression de la tête
// - suppression au milieu et queue
bool removeDeviceFromList(Park *ParkPtr, const char name[])
{
    assert(ParkPtr != NULL && name != NULL);

    /*** cas 1 ***/
    // parc vide

    if(ParkPtr->nbOfDevice == 0)
    {
        puts("Parc vide: aucun élément à supprimer\n");
        return false;
    }


    // recherche élément et gestion des 3 cas restants

    Device *Prev = NULL;
    Device *Current = ParkPtr->header;

    if(findDeviceIntoList(ParkPtr, name, &Prev, &Current) != 0)
    {
        fprintf(stdout, "Equipement non trouvé\n");
        return false;
    }

    /*** cas 2 ***/
    // noeud à supprimer = tête de liste

    if(Prev == NULL)
    {
        Device *Temp = ParkPtr->header;
        ParkPtr->header = ParkPtr->header->suivant;

        ParkPtr->nbOfDevice--;

        free(Temp);
        return true;
    }


    /*** cas 3 et 4***/
    // suppression milieu et fin de liste
    // identique car si fin de liste, Current->suivant == NULL

    Prev->suivant = Current->suivant;
    free(Current);
    ParkPtr->nbOfDevice--;

    return true;
}

void freePark(Park *ParkPtr)
{
    assert (ParkPtr != NULL);

    while(ParkPtr->header != NULL)
    {
        Device *Temp = ParkPtr->header;
        ParkPtr->header = Temp->suivant;
        free(Temp);
    }
    ParkPtr->nbOfDevice = 0;
}


/****************************
******  SORT DEVICE    ******
*****************************/

static void swapDevice(Device *t[], int tabLength, int i, int j)
{
    assert(t != NULL && i >= 0 && i < tabLength && j >= 0 && j < tabLength);

    Device *Temp = t[i];
    t[i] = t[j];
    t[j] = Temp;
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
            // on recherche la plus petite IP en commençant à DevicePtr i + 1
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
// stockage dans tab de pointeurs DevicePtr
void sortDeviceByIp(const Park *ParkPtr, Device* tab[], int n)
{
    assert(ParkPtr != NULL && tab != NULL && n >= 0 && ParkPtr->nbOfDevice == n);

    // cas parc vide
    if (ParkPtr->nbOfDevice == 0)
    {
        printf("Le parc est vide\n");
        return;
    }

    Device *Current = ParkPtr->header;

    // on copie les pointeurs des devices du parc dans le tableau
    for (int i = 0; i < n; i++, Current = Current->suivant)
        tab[i] = Current;

    // on trie les devices basés sur leur adresse Ip
    selectionSortByIp(tab,n);
}

// on prend un élément à G, dans tous ceux à sa D on cherche le plus petit nom (ordre alphabétique)
// si le min est plus petit que l'élément à G, on les échange
// on parcoure tout le tableau ainsi
static void selectionSortByName(Device *t[], int n)
{
    assert(t != NULL && n > 0);

    for (int i = 0; i < n - 1; i++)
    {
        int minIdx = i;

        for (int j = i + 1; j < n; j++)
        {
            // on recherche le plus petit nom en commençant à DevicePtr i + 1
            if (strcmp(t[j]->name, t[minIdx]->name) < 0)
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

// tri par sélection pour ordonner par nom croissant (ordre alphabétique)
// stockage dans tab de pointeurs DevicePtr
void sortDeviceByName(const Park *ParkPtr, Device* tab[], int n)
{
    assert(ParkPtr != NULL && tab != NULL && n >= 0 && ParkPtr->nbOfDevice == n);

    // cas parc vide
    if (ParkPtr->nbOfDevice == 0)
    {
        printf("Le parc est vide\n");
        return;
    }

    Device *Current = ParkPtr->header;

    // on copie les pointeurs des devices du parc dans le tableau
    for (int i = 0; i < n; i++, Current = Current->suivant)
        tab[i] = Current;

    // on trie les devices basés sur leur nom
    selectionSortByName(tab,n);
}


void searchDeviceByType(const Park *ParkPtr, Device* tab[], int tabLength, Device_type searchType, int *nbOfCopiedDevices)
{
    assert(ParkPtr != NULL && tab != NULL && nbOfCopiedDevices != NULL && tabLength >= 0 && ParkPtr->nbOfDevice == tabLength);

    // cas parc vide
    if (ParkPtr->nbOfDevice == 0)
    {
        printf("Le parc est vide\n");
        return;
    }

    Device *Current = ParkPtr->header;
    *nbOfCopiedDevices = 0;

    // on copie les pointeurs des devices du parc dans le tableau s'ils ont le bon type
    // le tableau où on copie est incrémenté seulement si un pointeur y est copié
    for (int i = 0; i < tabLength; i++, Current = Current->suivant)
        if(Current->type == searchType)
        {
            tab[(*nbOfCopiedDevices)++] = Current;
        }
}


void searchDeviceByStatus(const Park *ParkPtr, Device* tab[], int tabLength, Device_status searchStatus, int *nbOfCopiedDevices)
{
    assert(ParkPtr != NULL && tab != NULL && nbOfCopiedDevices != NULL && tabLength >= 0 && ParkPtr->nbOfDevice == tabLength);

    // cas parc vide
    if (ParkPtr->nbOfDevice == 0)
    {
        printf("Le parc est vide\n");
        return;
    }

    Device *Current = ParkPtr->header;
    *nbOfCopiedDevices = 0;

    // on copie les pointeurs des devices du parc dans le tableau s'ils ont le bon statut
    // le tableau où on copie est incrémenté seulement si un pointeur y est copié
    for (int i = 0; i < tabLength; i++, Current = Current->suivant)
        if(Current->status == searchStatus)
        {
            tab[(*nbOfCopiedDevices)++] = Current;
        }
}


// sortDeviceByIp obligatoire avant cette fonction (tab trié nécessaire)
// recherche dichotomique depuis un tab de pointeurs DevicePtr et pas via le parc!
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

void computeParkStats(const Park *ParkPtr, ParkStats *Stats)
{
    assert(ParkPtr != NULL && Stats != NULL);

    Stats->totalDevices = ParkPtr->nbOfDevice;

    for(int i = 0; i < NB_DEVICE_TYPES; i++)
        Stats->byType[i] = 0;
    for(int i = 0; i < NB_DEVICE_STATUS; i++)
        Stats->byStatus[i] = 0;

    // parcours de la liste réelle : Stats toujours à jour du contenu du parc
    for(const Device *D = ParkPtr->header; D != NULL; D = D->suivant)
    {
        // incrémente la valeur du tableau correspondant au type (D->type)
        // ex si un switch => la case "switch" vaudra + 1 dans le tableau
        Stats->byType[D->type]++;
        Stats->byStatus[D->status]++;
    }
}

int collectSubnetStats(const Park *ParkPtr, SubnetStat Subs[])
{
    assert(ParkPtr != NULL && Subs != NULL);

    int nbSubnets = 0;

    for(const Device *D = ParkPtr->header; D != NULL; D = D->suivant)
    {
        // le calcul réseau est délégué à network.c (pas de & brut ici)
        Ipv4 Net = {0};
        if(getNetworkAddress(D->ipAddress, D->subnetMask, &Net) != SUCCESS)
            continue; // masque invalide : on ignore ce DevicePtr

        int found = -1;
        for(int i = 0; i < nbSubnets; i++)
            // vérifie si couple adresse réseau / masque est connu
            if(Subs[i].networkAddress.address == Net.address &&
               Subs[i].mask.address == D->subnetMask.address)
            {
                found = i;
                break;
            }
        // si sous réseau pas connu, on crée une nouvelle entrée avec Device = 1
        if(found == -1)
        {
            Subs[nbSubnets].networkAddress = Net;
            Subs[nbSubnets].mask = D->subnetMask;
            Subs[nbSubnets].nbDevices = 1;
            nbSubnets++;
        }
        // sinon on incrémente simplement le nbre de Devices
        else
            Subs[found].nbDevices++;
    }

    return nbSubnets;
}