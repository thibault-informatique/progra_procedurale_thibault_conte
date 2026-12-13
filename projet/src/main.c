#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#ifdef _WIN32
    #include <windows.h>
#endif

#include "../include/display.h"
#include "../include/device.h"
#include "../include/manager.h"
#include "../include/network.h"
#include "../include/constants.h"

#define NB_OF_DEVICES 3

 // TODO fct pour convertir de IP 4 Bytes vers binaires et vice versa

int main (void)
{
     #ifdef _WIN32
    // permet d'afficher les accents,... via encodage UTF8
        SetConsoleOutputCP(CP_UTF8);
    #endif

    // DECLARATION

    bool runProg = true;
    int userChoice = -1;

    // allocation statique car header d'une liste chainée qui sera constituée de Device crée par des allocations dynamiques
    Park park;

    initParkList(&park);

    // Ipv4 mask = {.address = IPV4(128,0,1,0)};    

    // DATA test sans lecture écriture dans fichier csv
    /* Device routeur1 = {{"Routeur maison"}, ROUTER, {.address = IPV4(192,168,1,1)}, {.address = IPV4(255,255,255,0)}, STATUS_ONLINE};
    Device switch1 = {{"Switch maison"}, SWITCH, {.address = IPV4(192,168,1,2)}, {.address = IPV4(255,255,255,0)}, STATUS_ONLINE};
    Device pc1 = {{"PC bureau"}, WORKSTATION, {.address = IPV4(192,168,1,10)}, {.address = IPV4(255,255,255,0)}, STATUS_OFFLINE};
    Device printer1 = {{"Imprimante brother DCP-L3560CDW"}, PRINTER, {.address = IPV4(192,168,1,254)}, {.address = IPV4(255,255,255,0)}, STATUS_MAINTENANCE};
    Device server1 = {{"NAS"}, SERVER, {.address = IPV4(192,168,1,2)}, {.address = IPV4(255,255,255,0)}, STATUS_FAILED};
*/

    // MENU PRINCIPAL
    do
    {
       displayMainPage();

#if DEBUG
        getUserChoice(0,7, &userChoice);           
#else
       getUserChoice(0,6, &userChoice);            
#endif
        cleanBuffer();

        switch(userChoice)
        {
            case 0 : 
                runProg = false;
                displayEndMessage();               
                break;
            case 1 :                
                handleDeviceMenu(&park);
                break;
            case 2 : 
                handleSortSearchMenu(&park);
                break;
            case 3 :
                handleNetworkCalculMenu(&park);
                break;
            case 4 :
                // stats
                break;
            case 5 :
                if(saveParkInCsv(&park, PATH_CSV_FILE) == 0)
                    puts("\nSauvegarde du parc réussie");
                else
                    puts("\nEchec de la sauvegarde");
                break;
            case 6 :
                int nbOfLoadedDevices = loadParkFromCsv(&park, PATH_CSV_FILE);
                if( nbOfLoadedDevices > -1)
                    printf("Chargement réussi de %d appareil(s)\n", nbOfLoadedDevices);
                else
                    puts("\nEchec du chargement");
                break;

#if DEBUG
            case 7:                
                puts("\nTest isValidMask \n"); 
                printDecimalIpv4((Ipv4){.address = IPV4(255,255,255,255)});
                printf("masque de sous réseau: %s\n", isValidMask((Ipv4){.address= IPV4(255,255,255,255)})? "valide": "invalide");

                printf("masque de sous réseau: %s\n", isValidMask((Ipv4){.address= IPV4(256,0,255,255)})? "valide": "invalide");
                
                break;
#endif
            default :
                fprintf(stderr, "Erreur dans le choix du Menu principal\n");
        }

    } while (runProg);   
    
    return EXIT_SUCCESS;
}
