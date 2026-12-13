#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

#include "../include/manager.h"
#include "../include/display.h"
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

Return_code handleCreateDevice(Device *device)
{
    assert (device != NULL);

    Return_code result;

     // 1 choix nom
    result = handleCreateOrUpdateName(device);

    // si échoue on quitte la fonction et renvoie le return code à l'appelant
    if (result != SUCCESS)
        return result;

    // choix type appareil
    result = handleCreateOrUpdateType(device);

    if (result != SUCCESS)
        return result;

    // choix adresse appareil et masque
    result = handleCreateOrUpdateAddressAndMask(device);
   
    if (result != SUCCESS)
        return result;

    // choix statut
    result = handleCreateOrUpdateStatus(device);

    return result;
}

Return_code handleCreateOrUpdateName(Device *device)
{
    assert(device != NULL);
    
    char newName[DEVICE_NAME_LENGTH];

    if(!getName(newName, DEVICE_NAME_LENGTH))
        return ERR_STR_LENGTH;


    Return_code result = setDeviceName(device, newName);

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
Return_code handleCreateOrUpdateType(Device *device)
{
    assert(device != NULL);

    setDeviceType(device, setType());

    return SUCCESS;
}

Return_code handleCreateOrUpdateAddressAndMask(Device *device)
{
    assert(device != NULL);

    Ipv4 newAddress = {0};
    Ipv4 newMask    = {0};

    displaySetDecimalIpv4Address();

    // saisie de la nouvelle adresse IP
    fprintf(stdout, "- pour l'appareil:\n");
    Return_code result = setDecimalIpv4Address(&newAddress);

    // saisie du nouveau masque si l'info précédente est correcte
    if(result == SUCCESS)
    {
        fprintf(stdout, "\n- le masque de sous-réseau:\n");
        result = setDecimalIpv4Address(&newMask);
    }

    // idem pour attribuer l'adresse et le masque : seulement si les 2 attributions précédentes = succès
    if(result == SUCCESS)
        result = setDeviceIpAddressAndMask(device, newAddress, newMask);

    return result;
}

// return_code peu utile mais pour respecter le même style
Return_code handleCreateOrUpdateStatus(Device *device)
{
    assert(device != NULL);   

    setDeviceStatus(device, setStatus());

    return SUCCESS;
}

/*** MENUS MANAGER ***/

void handleDeviceMenu(Park *park)
{
    int userChoice = -1;
    bool runningMenu = true;
    while(runningMenu)
    {
        displayDevicesMenu();
        getUserChoice(0,5,&userChoice);
        cleanBuffer();

        switch(userChoice)
        {
            case 0: 
                runningMenu = false;
                break;
                
            case 1: 
                handleAddDevice(park);
                break;
                
            case 2: 
                handleReadDevice(park);
                break;
                
            case 3: 
                handleUpdateDevice(park);
                break;
                
            case 4: 
                handleRemoveDevice(park);
                break;
            
            case 5:
                displayPark(park);
                break;
            
            default :
                fprintf(stderr, "Erreur switchcase handleDeviceMenu()\n");
        }
    }
}

void handleSortSearchMenu(Park *park)
{
    assert(park != NULL);

    // cas parc vide
    if(park->nbOfDevice == 0)
    {
        puts("Le parc est vide\n");
        return;
    }

    int userChoice = -1;
    bool runningMenu = true;
    bool isParkCopyInTab = false;

    // creation d'un tableau temporaire au menu HandleSearchOrder pour gérer les tris et les affichages
    int n = park->nbOfDevice;
    int newTabLength = 0;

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
        displaySortSearchMenu();
        getUserChoice(0,6,&userChoice);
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

                Device *prev = NULL;
                Device *currentDevice = NULL;

                if(findDeviceIntoList(park, deviceName, &prev, &currentDevice) == 0)
                    printDevice(currentDevice);
                else
                    fprintf(stdout, "Equipement non trouvé\n");
                break;
            }

            case 2: // recherche par IP : dichotomie sur tableau de pointeurs trié par IP
            {
                Ipv4 searchedIp = {0};

                displaySetDecimalIpv4Address();
                if(setDecimalIpv4Address(&searchedIp) != SUCCESS)
                {
                    fprintf(stdout, "Adresse IP invalide\n");
                    break;
                }              

                sortDeviceByIp(park, tab, n);
                isParkCopyInTab = true;

                Device *found = dichotomicSearchByIp(tab, n, searchedIp);

                if(found != NULL)
                    printDevice(found);
                else
                    fprintf(stdout, "Aucun équipement avec cette adresse IP\n");
                break;
            }

            case 3: // filtrer par type
                Device_type searchType = setType();

                searchDeviceByType(park, tab, n, searchType, &newTabLength);
                isParkCopyInTab = true;
                break;

            case 4: // filtrer par statut
                Device_status searchStatus = setStatus();
                
                searchDeviceByStatus(park, tab, n, searchStatus, &newTabLength);
                isParkCopyInTab = true;
                break;

            case 5: // tri par IP : affichage via le tableau de pointeurs trié
            {
                sortDeviceByIp(park, tab, n);
                puts("Equipements ordonnés par adresse IP croissante");
                isParkCopyInTab = true;
                break;
            }

            case 6: // afficher tableau temporaire du parc trié selon les cases précédents
                if(isParkCopyInTab)
                {
                    int tempTabLength = n;

                    if (newTabLength = 0)
                        tempTabLength = newTabLength;

                    for(int i = 0; i < tempTabLength; i++)
                        printDevice(tab[i]);   
                }     
                else
                    displayPark(park);        
                break;

            default :
                fprintf(stderr, "Erreur switchcase handleSortSearchMenu()\n");
        }
    }

    free(tab);
}

// TODO depuis une adresse
void handleNetworkCalculMenu(Park *park)
{
    assert(park != NULL);

    bool deviceChoose = false;
    bool addressChoose = false;

    char deviceName[DEVICE_NAME_LENGTH];

    int userChoice = -1;
    int deviceIndexInPark = -2;

    displayNetworkCalculMenu();

    getUserChoice(1,2,&userChoice);
    cleanBuffer();

    // 1) depuis équipement
    if(userChoice == 1) 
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

                    Device *prev = NULL, *current = NULL;
                    // trouver le device dans le parc
                    if((deviceIndexInPark = findDeviceIntoList(park, deviceName, &prev, &current)) < 0)
                        deviceChoose = false;
                    else
                        // handleCalcul (Ipv4 address)
                        printf("Calcul prévu :-)\n");
                    break;
                case 2: 
                    displayNameAndAddressFromPark(park);
                    break;
                default :
                    fprintf(stderr, "Erreur switchcase ds handleNewtorkCalculMenu()\n");
                
            

            }
        }
    }
    // 2) depuis saisie adresse réseau
    else
        addressChoose = true;    
}

//Sauvegarde le parc dans un fichier .csv
// ATTENTION écrase ou crée un nouveau fichier au besoin
// 0 si succès | -1 si erreur
int saveParkInCsv(const Park *p, const char *filePath)
{
    assert(p != NULL && filePath != NULL);

    char deviceAddress[16] = {'\0'};
    char deviceSubnetMask[16] = {'\0'};
    char deviceStatus[30] = {'\0'};
    char deviceType[20] = {'\0'};

    FILE *file = fopen(filePath, "w");

    if(file == NULL) { perror(filePath); return -1;}

    // 1) création en-tête fichier csv
    fprintf(file, "name;device_type;device_status;ipv4_address;subnet_mask;\n");

    // 2) insertion d'un device par ligne
    for(const Device *temp = p->header; temp != NULL; temp = temp->suivant)
    {
        getDeviceTypeFromEnumToString(temp->type, deviceType);
        getDeviceStatusFromEnumToString(temp->status, deviceStatus);
        getDeviceIpv4FromStructToString(temp->ipAddress, deviceAddress);
        getDeviceIpv4FromStructToString(temp->subnet_mask, deviceSubnetMask);
        
        fprintf(file,"%s;%s;%s;%s;%s\n",
            temp->name,
            deviceType,
            deviceStatus,
            deviceAddress,
            deviceSubnetMask);             
    }

    if (fclose(file) != 0)   // flush + fermeture, détecte aussi les erreurs d'écriture
    {
        perror(filePath);
        return -1;
    }


    return 0;
}

// Charge le parc depuis un fichier .csv
// x appariels si bon déroulement/ -1 si erreur
int loadParkFromCsv(Park *p, const char *filePath)
{
    assert(p != NULL && filePath != NULL);

    char ligne[256] = {'\0'};
    int numLigne = 0; // numéro de ligne lue dans le .csv
    int nbOfDevices = 0;

    // ouverture fichier
    FILE *f = fopen(filePath, "r");
    

    if (f == NULL) { perror(filePath); return -1;}

    // libérer le parc antérieur et puis réinitialiser le parc
    freePark(p);
    initParkList(p);

    // on saute l'en-tête du .csv    
    fgets(ligne , sizeof(ligne), f);

    // lecture et récupération des données ligne par ligne tant que pas EOF et que place dans le parc
    while (fgets(ligne, sizeof(ligne), f))
    {
        // decla variable temp 
        // pour stockage des strings temporaires avant conversion en struct Device_type, _status ou IPv4

        Device temp = {0};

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
            temp.name,
            deviceType,
            deviceStatus,
            deviceAddress,
            deviceSubnetMask) != 5)
        {
            fprintf(stderr, "Ligne (%d) mal formée dans %s : ignorée \n", numLigne ,filePath);
        }
        // sinon, on l'intègre au parc
        else
        {
            // conversion de string vers Device_type
            temp.type = getDeviceTypeFromStringToEnum(deviceType);
            // conversion de string vers Device_status
            temp.status = getDeviceStatusFromStringToEnum(deviceStatus);
            
            // 2x conversion de string vers struct Ipv4

            if(getDeviceIpv4FromStringToStruct(deviceAddress, &temp.ipAddress) != SUCCESS)
            {
                fprintf(stderr, "Erreur conversion IPv4 de string vers struct dans chargerparc()");
                fclose(f);
                return -1;
            }
            
            if(getDeviceIpv4FromStringToStruct(deviceSubnetMask, &temp.subnet_mask) != SUCCESS)
            {
                fprintf(stderr, "Erreur conversion IPv4 de string vers struct dans chargerparc()");
                fclose(f);
                return -1;
            }

            if(addDeviceParkSortedByName(p, temp) != 0)
                puts("Ajout impossible (doublon ou erreur) d'un appareil");
            else
                nbOfDevices++;
        }
    }
    // fermeture du fichier ouvert en lecture
    if (fclose(f) != 0) 
    { 
        perror(filePath); 
        return -1;
    }
    else 
        return nbOfDevices;
}

void handleAddDevice(Park *park)
{
    assert (park != NULL);

    Device temp = {0};
    Return_code result;

    /*** A création de l'appareil ***/
    result = handleCreateDevice(&temp);

    if (result != SUCCESS)
    {
        fprintf(stdout, "\nErreur lors de la création de l'appareil\n");
        displayMessageReturnCode(result);
        return;
    }

#if DEBUG
    printDevice(&temp);
#endif

    /*** Ajout au parc ***/
    if((result = addDeviceParkSortedByName(park, temp)) == ERR_PARK_FULL)
        fprintf(stdout, "\nAjout impossible : parc plein\n");
    else if(result == SUCCESS)
        fprintf(stdout, "\nAppareil ajouté avec succès!\n");
}

void handleReadDevice(Park *park)
{
    assert(park != NULL);

    // cas particulier parc vide
    if(park->nbOfDevice == 0)
    {
        puts("Le parc est vide\n");
        return;
    }

    char deviceName[DEVICE_NAME_LENGTH];

    displayCrudMenu(DISPLAY_READ);

    if(!getName(deviceName, DEVICE_NAME_LENGTH))
        return;  

    Device *prev = NULL;
    Device *currentDevice = NULL;

    if(!findDeviceIntoList(park, deviceName, &prev, &currentDevice))
        fprintf(stdout,"Equipement non trouvé\n");
    else
        printDevice(currentDevice);
        
}

void handleUpdateDevice(Park *park)
{

    assert(park != NULL);

    // cas particulier parc vide
    if(park->nbOfDevice == 0)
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

    Device *prev = NULL;
    Device *currentDevice = park->header;

    if((indexDevice = findDeviceIntoList(park, deviceName, &prev, &currentDevice)) == -1)
    {
        fprintf(stdout,"Equipement non trouvé\n");
        return;
    }


#if DEBUG
        printDevice(currentDevice);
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
                   if((result = handleCreateOrUpdateName(currentDevice)) != SUCCESS)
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
                   if((result = handleCreateOrUpdateType(currentDevice)) != SUCCESS)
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
                   if((result = handleCreateOrUpdateAddressAndMask(currentDevice)) != SUCCESS)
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
                   if((result = handleCreateOrUpdateStatus(currentDevice)) != SUCCESS)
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

void handleRemoveDevice(Park *park)
{
    assert(park != NULL);

    // cas particulier parc vide
    if(park->nbOfDevice == 0)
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

    if(removeDeviceFromList(park, deviceToBeRemoved))
        fprintf(stdout, "\nEquipement : %s retiré avec succès!\n", deviceToBeRemoved);
    else
        fprintf(stdout, "\nEquipement non trouvé\n");
}