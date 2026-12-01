#include <stdio.h>
#include <stdlib.h>
#include <windows.h>
#include <assert.h>
#include <time.h>

#define LOG_FILE_PATH "journal.log"

void journaliser(const char*message)
{
    char buffer[256] = {'\0'};
    time_t t = time(NULL);

    // ouverture fichier en mode écriture "append"
    FILE *file = fopen(LOG_FILE_PATH, "a");
    
    if(file == NULL) { perror(LOG_FILE_PATH); return;}

    // récup date et heure
    if(strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", localtime(&t)))
    {    
        // écriture dans le fichier
        fprintf(file, "%s - %s\n", buffer, message);
        fclose(file);  
    }
    else 
        fprintf(stderr,"Erreur récupération jour heure via fct strftime()\n");
}


int main(void)
{
    SetConsoleOutputCP(CP_UTF8);

    journaliser("Démarrage");

    return EXIT_SUCCESS;
}