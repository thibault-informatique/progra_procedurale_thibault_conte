#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#ifdef _WIN32
    #include <windows.h>
#endif

#include "../include/constants.h"
#include "../include/display.h"
#include "../include/park.h"
#include "../include/manager.h"
#include "../include/network.h"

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
    Park MainPark;

    initParkList(&MainPark);

    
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
                handleDeviceMenu(&MainPark);
                break;
            case 2 : 
                handleSortSearchMenu(&MainPark);
                break;
            case 3 :
                handleNetworkCalculMenu(&MainPark);
                break;
            case 4 :
                displayStat(&MainPark);
                break;
            case 5 :
                handleSavePark(&MainPark);
                break;
            case 6 :
                handleLoadPark(&MainPark);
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
