#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <windows.h>
#include <assert.h>

// Une imprimante réseau traite les documents dans lʼordre dʼarrivée.

// Chaque travail : nom du document, nombre de pages.
// Un menu : ajouter un travail, imprimer le suivant, afficher la file.
// Affiche le nombre total de pages en attente.


typedef struct
{
    char docName[30];
    int nbOfPages;
} PrinterJob;


typedef struct File
{
    PrinterJob job;

    struct File *tete;
    struct File *queue;

} File;


bool estVide(const File *f)
{
    return f->tete == NULL;
}


// ajouter en queue
int enfiler(File *f, const PrinterJob *newJob)
{
    assert(f != NULL && newJob != NULL);

    File *nouveau = malloc(sizeof(File));
    assert(nouveau != NULL);

    nouveau->job = *newJob;

    nouveau->queue = NULL;

    if (estVide(f))
    {
        f->tete = nouveau;
    }
    else
    {
        File *temp = f->tete;
        while (temp->queue != NULL)
        {
            temp = temp->queue;
        }
        temp->queue = nouveau;
    }

    return 0;
}

// retirer en tete
int defiler(File *f, PrinterJob *getPrinterJob)
{
    assert(f != NULL && getPrinterJob != NULL);

    if (estVide(f))
        return -1;
    
    File *temp = f->tete;
    *getPrinterJob = temp->job;
    
    f->tete = f->tete->queue;

    free(temp);
    return 0;
}

void libererFile(File *f)
{
    while (!estVide(f))
    {
        PrinterJob job;
        defiler(f, &job);
    }

    free(f);
}

void printMenu()
{
    puts(" [1] Ajouter un travail");
    puts(" [2] Imprimer le suivant dans la file");
    puts(" [3] Afficher la file");
    puts(" [0] Quitter");
}


int main(void)
{
    SetConsoleOutputCP(CP_UTF8);

    int nbOfPages = 0;

    PrinterJob job1 = {"rapport.pdf", 12};
    PrinterJob job2 = {"cv.doc", 2};
    PrinterJob job3 = {"plan.png", 1};

    PrinterJob temp = {0};

    File *printerQueue = malloc(sizeof(*printerQueue));
    printerQueue->tete = NULL;   // file vide au départ

    if(printerQueue == NULL)
    {
        libererFile(printerQueue);
        return EXIT_FAILURE;

    }
    printMenu();

    // simulation de 3 ajouts et d'une impression
    puts("\nSimulation\n");

    enfiler(printerQueue, &job1);
    enfiler(printerQueue, &job2);
    enfiler(printerQueue, &job3);

    puts("Contenu de la file:");
    for(const File *temp = printerQueue->tete; temp != NULL; temp = temp->queue)
    {
        printf("%s\t", temp->job.docName);
        nbOfPages += temp->job.nbOfPages;
    }

    printf("\nNombre de pages en attente : %d\n", nbOfPages);


    if(defiler(printerQueue, &temp) != 0)
    {
        fprintf(stderr, "Erreur defiler()\n");
        libererFile(printerQueue);
        return EXIT_FAILURE;
    }
    printf("Impression de %s\n\n", temp.docName);

    libererFile(printerQueue);
    

    return 0;
}
