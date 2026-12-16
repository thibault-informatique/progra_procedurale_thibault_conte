#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

#include "../include/display.h"
#include "../include/park.h"
#include "../include/network.h"

#define GREEN "\033[32m"
#define CYAN  "\033[36m"
#define BOLD  "\033[1m"
#define DIM   "\033[2m"
#define RESET "\033[0m"

/*** AFFICHAGE message Return_code ***/

void displayMessageReturnCode(Return_code code)
{
    switch(code)
    {
        case SUCCESS :
            fprintf(stdout, "Adresse et masque encodés avec succès!\n");
            break;
        case ERR_STR_LENGTH :
            fprintf(stdout, "L'adresse saisie est trop longue\n");
            break;
        case ERR_INVALID_DECIMAL_ADDRESS :
            fprintf(stdout, "L'adresse encodée en décimale est incorrecte\n");
            break;
        case ERR_INVALID_HEXA_ADDRESS :
            fprintf(stdout, "L'adresse encodée en hexadécimale est incorrecte\n");
            break;
        case ERR_OCTET_SIZE :
            fprintf(stdout, "Un des 4 octets de l'adresse n'est pas compris entre 0 et 255\n");
            break;
        case ERR_INVALID_MASK :
            fprintf(stdout, "Masque non valide (bits à 1 contigus attendus)\n");
            break;
        case ERR_PUBLIC_IP :
            fprintf(stdout, "L'adresse doit appartenir à une plage privée\n");
            break;
        case ERR_IS_NETWORK_ADDRESS :
            fprintf(stdout, "Cette adresse est celle du réseau\n");
            break;
        case ERR_IS_BROADCAST :
            fprintf(stdout, "Cette adresse est celle de broadcast\n");
            break;
        default :
            fprintf(stdout, "La modification a échouée\n");
    }

}


/***  AFFICHAGE DES MENUS ***/


// creation via IA de la bannière PROJET
// programme en CLI "figlet" => transforme le texte en grand caractères dessinés
// ASCII Art
void displayMainPage(void)
{
    printf_s("\n" GREEN BOLD
        "  ____     ____      ___         _    _____    _____\n"
        " |  _ \\   |  _ \\    / _ \\       | |  | ____|  |_   _|\n"
        " | |_) |  | |_) |  | | | |   _  | |  |  _|      | |\n"
        " |  __/   |  _ <   | |_| |  | |_| |  | |___     | |\n"
        " |_|      |_| \\_\\   \\___/    \\___/   |_____|    |_|\n" RESET);

    printf_s(CYAN BOLD "\t\t   Network Manager\n" RESET);
    printf_s(CYAN "----------------------------------------------------\n" RESET);
    printf_s(DIM "  Progra Procédurale | Décembre 26 | Thibault Conte\n\n" RESET); 
    printf_s(BOLD "\t\t    [ Menu ]\n" RESET);
    printf_s("   1) Gestion du parc     2) Recherche (filtre/tri)\n");
    printf_s("   3) Calculs réseau      4) Statistiques \n");
    printf_s("   5) Sauvegarde          6) Charger le parc \n");
#if DEBUG
    puts("   7) test debug");
#endif 
    printf_s("   0) Quitter\n\n");

      /* Banniere Network (figlet standard) - conservee pour usage futur
    printf_s("\n" GREEN BOLD
        "  _   _            _                                   _\n"
        " | \\ | |    ___   | |_   __      __    ___     _ __   | | __\n"
        " |  \\| |   / _ \\  | __|  \\ \\ /\\ / /   / _ \\   | '__|  | |/ /\n"
        " | |\\  |  |  __/  | |_    \\ V  V /   | (_) |  | |     |   <
        " |_| \\_|   \\___|   \\__|    \\_/\\_/     \\___/   |_|     |_|\\_\\\n" RESET);
    */
}

void displayDevicesMenu(const Park *ParkPtr)
{
    assert(ParkPtr != NULL);

    puts(CYAN BOLD "\n\t\t Gestion des appareils réseaux\n" RESET);

    if(ParkPtr->nbOfDevice == 0)
        puts("Le parc est vide\n");

    puts("   1) Ajouter un équipement    \t 2) Afficher un équipement");
    puts("   3) Modifier un équipement     4) Supprimer un équipement");
    puts("   5) Afficher le parc réseau");
    puts("\t\t 0) Revenir au menu principal");
}

void displayCrudMenu(Crud_display_choice crud)
{
    switch(crud)
    {
        case DISPLAY_CREATE:
            puts("Ajout d'un nouvel équipement");
            break;
        case DISPLAY_READ:
            puts("Quel équipement réseau voulez-vous afficher?");
            break;
        case DISPLAY_UPDATE:
            puts("Quel équipement réseau voulez-vous modifier?");
            break;
        case DISPLAY_DELETE:
            puts("Quel équipement réseau voulez-vous supprimer?");
            break;
        default :
            fprintf(stderr, "Erreur switchcase displayCrudMenu\n");
    }
     
}

void displaySortSearchMenu(const Park *ParkPtr)
{
    assert(ParkPtr != NULL);

    puts(CYAN BOLD "\n\t\t Recherche / Tri / Filtre\n" RESET);

    if(ParkPtr->nbOfDevice == 0)
    {
        puts("Le parc est vide\n");
        return;
    }

    puts("   1) Rechercher par nom          \t 2) Rechercher par adresse IP");
    puts("   3) Filtrer par type            \t 4) Filtrer par statut");
    puts("   5) Trier par adresse IP        \t 6) Afficher équipements (parc normal si pas de tri) ");
    puts("   7) Trier par nom");
    puts("\t\t 0) Revenir au menu principal");
}



void displayNetworkCalculMenu(const Park *ParkPtr)
{
    assert(ParkPtr != NULL);

    puts(CYAN BOLD "\n\t\t Calculs réseaux\n" RESET);

    puts("   1) Depuis un équipement ");
    puts("   2) Depuis une adresse\n");

}

void displayCreateDeviceMenu(int milestone)
{
    if(milestone <= 0 || milestone > 3)
    {
        fprintf(stderr, "Erreur milestone doit être compris entre [1-3], fct displayCreateDevice()\n");
        return;
    }

    switch(milestone)
    {
        case 1:
            printf("\nNom: ");
            break;
        case 2:
            printf("\nType: ");
            break;
        case 3:
            printf("\nStatut: ");
            break;
        default: 
            fprintf(stderr, "Erreur switchcase displayCreateDevice\n");
    }
}

void displayAddDeviceMenu()
{
    puts(BOLD CYAN "\n\t\tAjout d'un nouvel appareil au parc"RESET); 
}

void displayChoosePartOfDeviceToUpdate()
{
    printf_s(BOLD "\nChoix de l'élément à modifier\n\n" RESET);    
    puts("1) nom      2) type");
    puts("3) adresse et masque");
    puts("4) Statut");
    puts("0) Revenir au menu précédent\n");
}

void displayDeviceType()
{
    printf(BOLD"\nChoisissez un type d'appareil :\n"RESET);
    puts("- ROUTER      [1]");
    puts("- SWITCH      [2]");
    puts("- FIREWALL    [3]");
    puts("- SERVER      [4]");
    puts("- WORKSTATION [5]");
    puts("- PRINTER     [6]");
    puts("- ACCES_POINT [7]");
    puts("- OTHER       [8]");
    puts("- UNKNOWN     [9]");
}

void displayDeviceStatus()
{
    printf(BOLD"\nChoisissez un état/statut pour l'appareil:\n"RESET);
    puts("- ONLINE      [1]");
    puts("- OFFLINE     [2]");
    puts("- MAINTENANCE [3]");
    puts("- FAILED      [4]");
    puts("- UNKNOWN     [5]");
}

void displayChooseDeviceForNetworkCalcul(void)
{
    puts("\n1) Entrer le nom de l'équipement");
    puts("2) Afficher les équipements du parc (+ adresse)");
    puts("0) Revenir au menu précédent.\n");

}
void displayEndMessage()
{
    puts("\n*** Fin du programme ***\n");
}
/***  AFFICHAGE AUTRE***/


static void printDeviceType(Device_type type)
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

static void printDeviceStatus(Device_status status)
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

void displaySetHexaIpv4Address()
{
    printf("\nEncodez une adresse IPv4 en hexadécimal (ex: C0A80101):\n");
    printf("Les 0 de poids fort peuvent être omis (ex: FF pour O0...fF): ");
}

void displaySetDecimalIpv4Address()
{
    printf("\nEncodez une adresse IPv4 en décimal de type (ex: 192.168.0.0):\n");
}

void printAddressError(Return_code code)
{
    switch(code)
    {
        case ERR_PUBLIC_IP:
            fprintf(stdout,"Erreur: c'est une adresse IPv4 publique.\n"); 
            break;
        case ERR_IS_NETWORK_ADDRESS:
            fprintf(stdout,"Erreur: c'est l'adresse du réseau.\n");
            break;
        case ERR_IS_BROADCAST:
            fprintf(stdout,"Erreur: c'est l'adresse de broadcast.\n");
            break;
        case ERR_INVALID_MASK:
            fprintf(stdout,"Erreur masque réseau invalide\n");
            break;
        default :
            fprintf(stderr,"Erreur switchase printAddressError()\n");
    }
}

void printTryAgainChoice()
{
    printf("Voulez-vous retenter la mise à jour? \n");
    puts("[1] réessayer");
    puts("[0] annuler");
}

void printAskConfirmation()
{
    printf("Voulez-vous valider ? [o]/[n]: ");
}

// conversion ipv4 32 bits ou Hexxa en base 10, human readable
// A revoir les conditions binaires
// >> fait descendre les bits de gauche vers la D
// & 0xFF (Mask) ne garde que les 8 derniers bits (sécurité si il y avait malgré tout des bits de poids forts parasites suppl)
void printDecimalIpv4(const Ipv4 Ip)
{
    printf("%u.%u.%u.%u", 
          (Ip.address >> 24) & 0xFFu,
          (Ip.address >> 16) & 0xFFu,
          (Ip.address >> 8)  & 0xFFu,
           Ip.address        & 0xFFu);
}

void printHexaIpv4(const Ipv4 Ip)
{
    printf("%02X.%02X.%02X.%02X",
          (Ip.address >> 24) & 0xFFu,
          (Ip.address >> 16) & 0xFFu,
          (Ip.address >> 8)  & 0xFFu,
           Ip.address        & 0xFFu);

    // variante
    // printf("%#x", Ip.address);
}

void printDevice(const Device *DevicePtr)
{    
    assert(DevicePtr != NULL);

    printf("\nNom:     %s\n", DevicePtr->name);
    printf("Type:    ");
    printDeviceType(DevicePtr->type);
    printf("Adresse: ");
    printDecimalIpv4(DevicePtr->ipAddress);
    printf("\nMasque:  ");
    printDecimalIpv4(DevicePtr->subnetMask);
    printf("\nStatut:  ");
    printDeviceStatus(DevicePtr->status);
    putc('\n', stdout);
}

void printDeviceNameAndAddress(const Device *DevicePtr)
{
    assert(DevicePtr != NULL);

    printf("\nNom: %-50s| ", DevicePtr->name);
    printf("IP: ");
    printDecimalIpv4(DevicePtr->ipAddress);
    printf(" | Masque:  ");
    printDecimalIpv4(DevicePtr->subnetMask);
    putc('\n', stdout);
}

void displayPark(Park *ParkPtr)
{
    assert(ParkPtr != NULL);

    if(ParkPtr->nbOfDevice == 0)
    {
        puts("Le parc est vide\n");
        return;
    }

    int nb = 1;
    for(const Device *Temp = ParkPtr->header; Temp != NULL; Temp = Temp->suivant)
    {
        printf(BOLD "Equipement n°%d\n" RESET, nb++);
        printDevice(Temp);
    }
}

void displayNameAndAddressFromPark(Park *ParkPtr)
{
    assert(ParkPtr != NULL);

    if(ParkPtr->nbOfDevice == 0)
    {
        puts("Le parc est vide");
        return;
    }

    int nb = 1;
    for(const Device *Temp = ParkPtr->header; Temp != NULL; Temp = Temp->suivant)
    {
        printf(BOLD "Equipement n°%d\n" RESET, nb++);
        printDeviceNameAndAddress(Temp);
    }
}

void displayStat(const Park *ParkPtr)
{
    assert(ParkPtr != NULL);

    puts(CYAN BOLD "\n\t\t Statistiques du parc\n" RESET);

    if(ParkPtr->nbOfDevice == 0)
    {
        puts("Le parc est vide\n");
        return;
    }

    // calculs délégués à park.c
    ParkStats Stats;
    computeParkStats(ParkPtr, &Stats);

    SubnetStat *Subs = malloc(ParkPtr->nbOfDevice * sizeof(*Subs));
    if(Subs == NULL)
    {
        fprintf(stderr, "Erreur allocation dans displayStat()\n");
        return;
    }
    int nbSubnets = collectSubnetStats(ParkPtr, Subs);

    // 1) nombre total d'équipements
    printf("\nNombre total d'équipements : %d\n", Stats.totalDevices);

    // 2) répartition par type
    puts("\n--- Répartition par type ---");
    for(int t = ROUTER; t <= UNKNOWN; t++)
    {
        if(Stats.byType[t] == 0)
            continue; // seuls les types présents sont affichés

        char label[20];
        getDeviceTypeFromEnumToString((Device_type)t, label);
        printf("  %-14s : %d\n", label, Stats.byType[t]);
    }

    // 3) actifs / inactifs
    int active   = Stats.byStatus[STATUS_ONLINE];
    int inactive = Stats.totalDevices - active;

    puts("\n--- Statut (actifs / inactifs) ---");
    for(int s = STATUS_ONLINE; s <= STATUS_UNKNOWN; s++)
    {
        if(Stats.byStatus[s] == 0)
            continue;

        char label[30];
        getDeviceStatusFromEnumToString((Device_status)s, label);
        printf("  %-12s : %d\n", label, Stats.byStatus[s]);
    }
    printf("  Actifs (ONLINE)   : %d\n", active);
    printf("  Inactifs (autres) : %d\n", inactive);
    printf("  Taux de disponibilité : %.1f %%\n", 100.0 * active / Stats.totalDevices);

    // 4) répartition par sous-réseau
    puts("\n--- Répartition par sous-réseau ---");
    printf("  Nombre de sous-réseaux distincts : %d\n", nbSubnets);
    for(int i = 0; i < nbSubnets; i++)
    {
        printf("  ");
        printDecimalIpv4(Subs[i].networkAddress);
        printf("/%u : %d équipement(s)\n", getPrefix(Subs[i].mask), Subs[i].nbDevices);
    }

    free(Subs);
}

void displayNetworkCalculResults(Ipv4 Address, Ipv4 Mask, const NetworkCalcul *Results)
{
    assert(Results != NULL);

    printf("Adresse saisie   : ");
    printDecimalIpv4(Address);
    putchar('\n');
    printf("Masque           : ");
    printDecimalIpv4(Mask);
    printf("  (/%u)\n", Results->prefix);
    printf("Adresse réseau   : ");
    printDecimalIpv4(Results->networkAddress);
    putchar('\n');
    printf("Adresse broadcast: ");
    printDecimalIpv4(Results->broadcastAddress);
    putchar('\n');
}