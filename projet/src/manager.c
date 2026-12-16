#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

#include "../include/manager.h"
#include "../include/display.h"
#include "../include/file.h"
#include "../include/network.h"

void cleanBuffer()
{
    int c;
    while ((c=getchar()) != '\n' && c != EOF);
}

/***  Getters ***/

void getUserChoice(int minValue, int maxValue, int *number)
{
    assert (number != NULL);

    bool correctNumber = false;    

    while (!correctNumber)
    {
        printf("\nVotre choix: ");
        int nbRead = scanf("%d", number);

        if(nbRead == 1 && *number >= minValue && *number <= maxValue)
        {
            correctNumber = true;
            putchar('\n');
        }

        else
        {
            // si scanf a échoué => il reste des éléments à vider dans le buffer
            if (nbRead != 1)
            {
                int c;
                while ((c = getchar()) != '\n' && c != EOF);
            }
            printf("\nLe nombre doit être compris entre [%d-%d].\n", minValue, maxValue);
        }
    }
}

bool getName(char *name, int nameLength)
{
    assert (name != NULL && nameLength > 1);

    bool correctName = false;

    fprintf(stdout, "Indiquez le nom de l'appareil: ");

    while(!correctName)
    {
        if(fgets(name, nameLength, stdin) == NULL)
        {
            fprintf(stderr, "Erreur de lecture dans getName()\n");
            return false;
        }        

        // si ligne tronquée '\n' pas récupéré
        if (strchr(name, '\n') == NULL)
        {
            cleanBuffer();
            fprintf(stdout, "Max %d caractères\n", nameLength - 1);
            fprintf(stdout, "Recommencez: ");
        }
        else if (name[0] == '\n')
        {
            fprintf(stdout, "Le nom doit contenir au moins une lettre\n");
            fprintf(stdout, "Recommencez: ");
        }
        // sinon c'est correct et on remplace le '\n' par '\0'
        else
        {
            name[strcspn(name, "\n")] ='\0';
            correctName = true;
        }
    }

    return true;
}


Device_type setType()
{
    int choice;

    displayDeviceType();
    getUserChoice(1,9, &choice);

    cleanBuffer();

    switch(choice)
    {
        case 1 : return ROUTER;
        case 2 : return SWITCH;
        case 3 : return FIREWALL;
        case 4 : return SERVER;
        case 5 : return WORKSTATION;
        case 6 : return PRINTER;
        case 7 : return ACCESS_POINT;
        case 8 : return OTHER;
        case 9 : return UNKNOWN;
        default : 
            fprintf(stdout, "Erreur dans le choix du switchcase fct setType()\n");
            return UNKNOWN;
    }
}

Device_status setStatus()
{
     int choice;

    displayDeviceStatus();
    getUserChoice(1,5, &choice);

    switch(choice)
    {
        case 1 : return STATUS_ONLINE;
        case 2 : return STATUS_OFFLINE;
        case 3 : return STATUS_MAINTENANCE;
        case 4 : return STATUS_FAILED;
        case 5 : return STATUS_UNKNOWN;
        default : 
            fprintf(stdout, "Erreur dans le choix du switchcase fct setType()\n");
            return STATUS_UNKNOWN;
    }
}

/*** HANDLERS CREATE - UPDATE ***/

Return_code handleCreateDevice(Device *DevicePtr)
{
    assert (DevicePtr != NULL);

    Return_code result;

     // 1 choix nom
    result = handleCreateOrUpdateName(DevicePtr);

    // si échoue on quitte la fonction et renvoie le return code à l'appelant
    if (result != SUCCESS)
        return result;

    // choix type appareil
    result = handleCreateOrUpdateType(DevicePtr);

    if (result != SUCCESS)
        return result;

    // choix adresse appareil et masque
    result = handleCreateOrUpdateAddressAndMask(DevicePtr);
   
    if (result != SUCCESS)
        return result;

    // choix statut
    result = handleCreateOrUpdateStatus(DevicePtr);

    return result;
}

Return_code handleCreateOrUpdateName(Device *DevicePtr)
{
    assert(DevicePtr != NULL);
    
    char newName[DEVICE_NAME_LENGTH];

    if(!getName(newName, DEVICE_NAME_LENGTH))
        return ERR_STR_LENGTH;


    Return_code result = setDeviceName(DevicePtr, newName);

    switch(result)
    {
        case SUCCESS :
            fprintf(stdout,"Nom ajouté/modifié avec succès!\n");
            break;
        case ERR_STR_LENGTH :
            fprintf(stdout,"Nom trop long\n");
            break;
        default :
            fprintf(stdout, "La modification a échouée\n");
    }

    return result;
}

// return_code peu utile mais pour respecter le même style
Return_code handleCreateOrUpdateType(Device *DevicePtr)
{
    assert(DevicePtr != NULL);

    setDeviceType(DevicePtr, setType());

    return SUCCESS;
}

Return_code handleCreateOrUpdateAddressAndMask(Device *DevicePtr)
{
    assert(DevicePtr != NULL);

    Ipv4 NewAddress = {0};
    Ipv4 NewMask    = {0};

    displaySetDecimalIpv4Address();

    // saisie de la nouvelle adresse IP
    fprintf(stdout, "- pour l'appareil:\n");
    Return_code result = setDecimalIpv4Address(&NewAddress);

    // saisie du nouveau masque si l'info précédente est correcte
    if(result == SUCCESS)
    {
        fprintf(stdout, "\n- le masque de sous-réseau:\n");
        result = setDecimalIpv4Address(&NewMask);
    }

    // idem pour attribuer l'adresse et le masque : seulement si les 2 attributions précédentes = succès
    if(result == SUCCESS)
        result = setDeviceIpAddressAndMask(DevicePtr, NewAddress, NewMask);

    return result;
}

// return_code peu utile mais pour respecter le même style
Return_code handleCreateOrUpdateStatus(Device *DevicePtr)
{
    assert(DevicePtr != NULL);   

    setDeviceStatus(DevicePtr, setStatus());

    return SUCCESS;
}

/*** MENUS MANAGER ***/

void handleDeviceMenu(Park *ParkPtr)
{
    int userChoice = -1;
    bool runningMenu = true;
    while(runningMenu)
    {
        displayDevicesMenu(ParkPtr);
        getUserChoice(0,5,&userChoice);
        cleanBuffer();

        switch(userChoice)
        {
            case 0: 
                runningMenu = false;
                break;
                
            case 1: 
                handleAddDevice(ParkPtr);
                break;
                
            case 2: 
                handleReadDevice(ParkPtr);
                break;
                
            case 3: 
                handleUpdateDevice(ParkPtr);
                break;
                
            case 4: 
                handleRemoveDevice(ParkPtr);
                break;
            
            case 5:
                displayPark(ParkPtr);
                break;
            
            default :
                fprintf(stderr, "Erreur switchcase handleDeviceMenu()\n");
        }
    }
}

void handleSortSearchMenu(Park *ParkPtr)
{
    assert(ParkPtr != NULL);

    // cas parc vide : on affiche le menu (en-tête cyan + "Le parc est vide") puis on quitte
    if(ParkPtr->nbOfDevice == 0)
    {
        displaySortSearchMenu(ParkPtr);
        return;
    }

    int userChoice = -1;
    bool runningMenu = true;
    bool isParkCopyInTab = false;

    // creation d'un tableau temporaire au menu HandleSearchOrder pour gérer les tris et les affichages
    int n = ParkPtr->nbOfDevice;
    int newTabLength = n;

    // Device **tab est un pointeurs sur un tableau de pointeurs Device
    // Device * tab[n] pas possible car n pas connu à la compilation
    Device **tab = malloc(n * sizeof(Device *));

    if(tab == NULL)
    {
        fprintf(stderr, "Erreur allocation dans handleSortSearchMenu()\n");
        return;
    }

    while(runningMenu)
    {
        displaySortSearchMenu(ParkPtr);
        getUserChoice(0,7,&userChoice);
        cleanBuffer();              

        switch(userChoice)
        {
            case 0:
                runningMenu = false;
                break;

            case 1: // recherche par nom (la liste est déjà triée par nom)
            {

                char deviceName[DEVICE_NAME_LENGTH];

                if(!getName(deviceName, DEVICE_NAME_LENGTH))
                    break;

                Device *Prev = NULL;
                Device *CurrentDevice = NULL;

                if(findDeviceIntoList(ParkPtr, deviceName, &Prev, &CurrentDevice) == 0)
                    printDevice(CurrentDevice);
                else
                    fprintf(stdout, "Equipement non trouvé\n");
                break;
            }

            case 2: // recherche par IP : dichotomie sur tableau de pointeurs trié par IP
            {
                Ipv4 SearchedIp = {0};

                displaySetDecimalIpv4Address();
                if(setDecimalIpv4Address(&SearchedIp) != SUCCESS)
                {
                    fprintf(stdout, "Adresse IP invalide\n");
                    break;
                }              

                sortDeviceByIp(ParkPtr, tab, n);
                newTabLength = n;
                isParkCopyInTab = true;

                Device *Found = dichotomicSearchByIp(tab, n, SearchedIp);

                if(Found != NULL)
                    printDevice(Found);
                else
                    fprintf(stdout, "Aucun équipement avec cette adresse IP\n");
                break;
            }

            case 3: // filtrer par type
                Device_type searchType = setType();

                searchDeviceByType(ParkPtr, tab, n, searchType, &newTabLength);
                isParkCopyInTab = true;
                break;

            case 4: // filtrer par statut
                Device_status searchStatus = setStatus();
                
                searchDeviceByStatus(ParkPtr, tab, n, searchStatus, &newTabLength);
                isParkCopyInTab = true;
                break;

            case 5: // tri par IP : affichage via le tableau de pointeurs trié
            {
                sortDeviceByIp(ParkPtr, tab, n);
                newTabLength = n;
                puts("Equipements ordonnés par adresse IP croissante");
                isParkCopyInTab = true;
                break;
            }

            case 6: // afficher tableau temporaire du parc trié selon les cases précédents
                if(isParkCopyInTab)
                {
                    if(newTabLength == 0)
                        puts("Aucun élément trouvé\n");
                        
                    for(int i = 0; i < newTabLength; i++)
                        printDevice(tab[i]);   
                }     
                else
                    displayPark(ParkPtr);        
                break;

            case 7: // tri par nom : affichage via le tableau de pointeurs trié
            {
                sortDeviceByName(ParkPtr, tab, n);
                newTabLength = n;
                puts("Equipements ordonnés par nom croissant");
                isParkCopyInTab = true;
                break;
            }

            default :
                fprintf(stderr, "Erreur switchcase handleSortSearchMenu()\n");
        }
    }

    free(tab);
}

void handleSavePark(const Park *ParkPtr)
{
    assert(ParkPtr != NULL);

    if(saveParkInCsv(ParkPtr, PATH_DEFAULT_CSV_FILE) == 0)
        puts("\nSauvegarde du parc réussie");
    else
        puts("\nEchec de la sauvegarde");
}

void handleLoadPark(Park *ParkPtr)
{
    assert(ParkPtr != NULL);

    int nbOfLoadedDevices = loadParkFromCsv(ParkPtr, PATH_DEFAULT_CSV_FILE);

    if(nbOfLoadedDevices > -1)
        printf("Chargement réussi de %d appareil(s)\n", nbOfLoadedDevices);
    else
        puts("\nEchec du chargement");
}

void handleNetworkCalculMenu(Park *ParkPtr)
{
    assert(ParkPtr != NULL);

    bool deviceChoose = false;

    char deviceName[DEVICE_NAME_LENGTH];

    int userChoice = -1;

    displayNetworkCalculMenu(ParkPtr);

    getUserChoice(1,2,&userChoice);
    cleanBuffer();

    // 1) depuis équipement
    if(userChoice == 1) 
    {
        if(ParkPtr->nbOfDevice == 0)
            puts("Le parc est vide: calcul depuis un équipement impossible.\n");
        else
        {
            deviceChoose = true;

            while(deviceChoose)
            {
                displayChooseDeviceForNetworkCalcul();
                getUserChoice(0,2,&userChoice);
                cleanBuffer();

                switch(userChoice)
                {
                    case 0: 
                        deviceChoose = false;
                        break;
                    case 1: 
                        // récupérer le nom
                        if(!getName(deviceName, DEVICE_NAME_LENGTH))
                        {
                            deviceChoose = false;
                            break;
                        }

                        Device *Prev = NULL, *Current = NULL;
                        // trouver le device dans le parc
                        if(findDeviceIntoList(ParkPtr, deviceName, &Prev, &Current) < 0)
                        {
                            fprintf(stdout, "Equipement non trouvé\n");
                            deviceChoose = false;
                        }
                        else
                            handleNetworkCalculFromDevice(Current);
                        break;
                    case 2: 
                        displayNameAndAddressFromPark(ParkPtr);
                        break;
                    default :
                        fprintf(stderr, "Erreur switchcase ds handleNewtorkCalculMenu()\n");
                    
                

                }
            }
        }
    }
    // 2) depuis saisie adresse réseau
    else
        handleNetworkCalculFromAddress();
}


void handleNetworkCalculFromAddress(void)
{
    Ipv4 Address = {0};
    Ipv4 Mask    = {0};
    NetworkCalcul Results = {0};

    Return_code result;

    // saisie de l'adresse
    displaySetDecimalIpv4Address();
    fprintf(stdout, "- adresse:\n");
    result = setDecimalIpv4Address(&Address);

    // saisie du masque si l'adresse précédente est correcte
    if(result == SUCCESS)
    {
        fprintf(stdout, "\n- masque de sous-réseau:\n");
        result = setDecimalIpv4Address(&Mask);
    }

    // calcul réseau (valide aussi le masque via getNetworkAddress)
    if(result == SUCCESS)
        result = calculateNetwork(Address, Mask, &Results);

    // en cas d'erreur, le message a déjà été affiché par printAddressError
    if(result != SUCCESS)
        return;

    // affichage des résultats
    printf("\n--- Résultat du calcul réseau ---\n");
    displayNetworkCalculResults(Address, Mask, &Results);
}

// calcul réseau depuis un équipement du parc
void handleNetworkCalculFromDevice(Device *DevicePtr)
{
    assert(DevicePtr != NULL);

    NetworkCalcul Results = {0};

    Return_code result = calculateNetwork(DevicePtr->ipAddress, DevicePtr->subnetMask, &Results);

    // en cas d'erreur, le message a déjà été affiché par printAddressError
    if(result != SUCCESS)
        return;

    printf("\n--- Résultat du calcul réseau pour %s ---\n", DevicePtr->name);
    displayNetworkCalculResults(DevicePtr->ipAddress, DevicePtr->subnetMask, &Results);
}


void handleAddDevice(Park *ParkPtr)
{
    assert (ParkPtr != NULL);

    Device Temp = {0};
    Return_code result;

    /*** A création de l'appareil ***/
    result = handleCreateDevice(&Temp);

    if (result != SUCCESS)
    {
        fprintf(stdout, "\nErreur lors de la création de l'appareil\n");
        displayMessageReturnCode(result);
        return;
    }

#if DEBUG
    printDevice(&Temp);
#endif

    /*** Ajout au parc ***/
    if((result = addDeviceParkSortedByName(ParkPtr, Temp)) == ERR_PARK_FULL)
        fprintf(stdout, "\nAjout impossible : parc plein\n");
    else if(result == SUCCESS)
        fprintf(stdout, "\nAppareil ajouté avec succès!\n");
}

void handleReadDevice(Park *ParkPtr)
{
    assert(ParkPtr != NULL);

    // cas particulier parc vide
    if(ParkPtr->nbOfDevice == 0)
    {
        puts("Le parc est vide\n");
        return;
    }

    char deviceName[DEVICE_NAME_LENGTH];

    displayCrudMenu(DISPLAY_READ);

    if(!getName(deviceName, DEVICE_NAME_LENGTH))
        return;  

    Device *Prev = NULL;
    Device *CurrentDevice = NULL;

    if(findDeviceIntoList(ParkPtr, deviceName, &Prev, &CurrentDevice) != 0)
        fprintf(stdout,"Equipement non trouvé\n");
    else
        printDevice(CurrentDevice);
        
}

void handleUpdateDevice(Park *ParkPtr)
{

    assert(ParkPtr != NULL);

    // cas particulier parc vide
    if(ParkPtr->nbOfDevice == 0)
    {
        puts("Le parc est vide\n");
        return;
    }

    // declaration variables points 1 et 2
    char deviceName[DEVICE_NAME_LENGTH];
    int indexDevice;

    int userChoice = -1;
    bool runningMenu = true;
    int retry;

    // 1. Choix de l'équipement à modifier
    displayCrudMenu(DISPLAY_UPDATE);

        if(!getName(deviceName, DEVICE_NAME_LENGTH))
    {
        fprintf(stderr, "Erreur retour getName appelé par handleUpdateDevice()\n");
        return;
    }

    Device *Prev = NULL;
    Device *CurrentDevice = ParkPtr->header;

    if((indexDevice = findDeviceIntoList(ParkPtr, deviceName, &Prev, &CurrentDevice)) == -1)
    {
        fprintf(stdout,"Equipement non trouvé\n");
        return;
    }


#if DEBUG
        printDevice(CurrentDevice);
#endif
        


    // 2. Choix de la partie de l'équipement à modifier
   
    while(runningMenu)
    {
        displayChoosePartOfDeviceToUpdate();
        getUserChoice(0,4,&userChoice);
        cleanBuffer();

        retry = 0;

        // TODO pointeurs de fonctions pour factoriser les appels répétitifs dans chaque case
        switch(userChoice)
        {
            Return_code result;

            case 0: 
                runningMenu = false;
                break;
                
            case 1: 

                do
                {
                   retry = 0;
                   if((result = handleCreateOrUpdateName(CurrentDevice)) != SUCCESS)
                   {
                        displayMessageReturnCode(result);
                        printTryAgainChoice();
                        getUserChoice(0,1, &retry);
                        cleanBuffer();
                   }
                } while (retry);           
                break;
                
            case 2: 
                do
                {
                   retry = 0;
                   if((result = handleCreateOrUpdateType(CurrentDevice)) != SUCCESS)
                   {
                        displayMessageReturnCode(result);
                        printTryAgainChoice();
                        getUserChoice(0,1, &retry);
                        cleanBuffer();
                   }
                } while (retry);  
                break;
                
            case 3: 
                do
                {
                   retry = 0;
                   if((result = handleCreateOrUpdateAddressAndMask(CurrentDevice)) != SUCCESS)
                   {
                        displayMessageReturnCode(result);
                        printTryAgainChoice();
                        getUserChoice(0,1, &retry);
                        cleanBuffer();
                   }
                } while (retry);  
                break;
            
            case 4:
                 do
                {
                   retry = 0;
                   if((result = handleCreateOrUpdateStatus(CurrentDevice)) != SUCCESS)
                   {
                        displayMessageReturnCode(result);
                        printTryAgainChoice();
                        getUserChoice(0,1, &retry);
                        cleanBuffer();
                   }
                } while (retry);  
                break;
            
            default :
                fprintf(stderr, "Erreur switchcase handleUpdateDevice()\n");
        }
    }    
}

void handleRemoveDevice(Park *ParkPtr)
{
    assert(ParkPtr != NULL);

    // cas particulier parc vide
    if(ParkPtr->nbOfDevice == 0)
    {
        puts("Le parc est vide\n");
        return;
    }

    char deviceToBeRemoved[DEVICE_NAME_LENGTH];

    displayCrudMenu(DISPLAY_DELETE);

    if(!getName( deviceToBeRemoved, DEVICE_NAME_LENGTH))
    {
        fprintf(stderr, "Erreur retour getName appelé par handleRemoveDevice()\n");
        return;
    }

    if(removeDeviceFromList(ParkPtr, deviceToBeRemoved))
        fprintf(stdout, "\nEquipement : %s retiré avec succès!\n", deviceToBeRemoved);
    else
        fprintf(stdout, "\nEquipement non trouvé\n");
}