#include <stdio.h>
#include <assert.h>

#include "../include/park.h"
#include "../include/file.h"

//Sauvegarde le parc dans un fichier .csv
// ATTENTION écrase ou crée un nouveau fichier au besoin
// 0 si succès | -1 si erreur
int saveParkInCsv(const Park *P, const char *filePath)
{
    assert(P != NULL && filePath != NULL);

    char deviceAddress[16] = {'\0'};
    char deviceSubnetMask[16] = {'\0'};
    char deviceStatus[30] = {'\0'};
    char deviceType[20] = {'\0'};

    FILE *file = fopen(filePath, "w");

    if(file == NULL) { perror(filePath); return -1;}

    // 1) création en-tête fichier csv
    fprintf(file, "name;device_type;device_status;ipv4_address;subnet_mask;\n");

    // 2) insertion d'un DevicePtr par ligne
    for(const Device *Temp = P->header; Temp != NULL; Temp = Temp->suivant)
    {

        getDeviceTypeFromEnumToString(Temp->type, deviceType);
        getDeviceStatusFromEnumToString(Temp->status, deviceStatus);
        getDeviceIpv4FromStructToString(Temp->ipAddress, deviceAddress);
        getDeviceIpv4FromStructToString(Temp->subnet_mask, deviceSubnetMask);

        fprintf(file,"%s;%s;%s;%s;%s\n",
            Temp->name,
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
int loadParkFromCsv(Park *P, const char *filePath)
{
    assert(P != NULL && filePath != NULL);

    char ligne[256] = {'\0'};
    int numLigne = 0; // numéro de ligne lue dans le .csv
    int nbOfDevices = 0;

    // ouverture fichier
    FILE *f = fopen(filePath, "r");


    if (f == NULL) { perror(filePath); return -1;}

    // libérer le parc antérieur et puis réinitialiser le parc
    freePark(P);
    initParkList(P);

    // on saute l'en-tête du .csv
    fgets(ligne , sizeof(ligne), f);

    // lecture et récupération des données ligne par ligne tant que pas EOF et que place dans le parc
    while (fgets(ligne, sizeof(ligne), f))
    {
        // decla variable Temp
        // pour stockage des strings temporaires avant conversion en struct Device_type, _status ou IPv4

        Device Temp = {0};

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
            Temp.name,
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
            Temp.type = getDeviceTypeFromStringToEnum(deviceType);
            // conversion de string vers Device_status
            Temp.status = getDeviceStatusFromStringToEnum(deviceStatus);

            // 2x conversion de string vers struct Ipv4

            if(getDeviceIpv4FromStringToStruct(deviceAddress, &Temp.ipAddress) != SUCCESS)
            {
                fprintf(stderr, "Erreur conversion IPv4 de string vers struct dans chargerparc()");
                fclose(f);
                return -1;
            }

            if(getDeviceIpv4FromStringToStruct(deviceSubnetMask, &Temp.subnet_mask) != SUCCESS)
            {
                fprintf(stderr, "Erreur conversion IPv4 de string vers struct dans chargerparc()");
                fclose(f);
                return -1;
            }

            if(addDeviceParkSortedByName(P, Temp) != 0)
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
