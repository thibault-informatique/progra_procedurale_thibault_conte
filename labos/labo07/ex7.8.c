#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <windows.h>
#include <assert.h>

// une file d'entiers sans limite de taille
// FIFO tete/queue

// test avec auto-completion (inline suggestions)

typedef struct File
{
    int valeur;

    struct File *tete;
    struct File *queue;

} File;

bool estVide(const File *f)
{
    return f->tete == NULL;
}


// ajouter en queue
int enfiler(File *f, int v)
{
    assert(f != NULL);

    File *nouveau = malloc(sizeof(File));
    assert(nouveau != NULL);

    nouveau->valeur = v;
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
int defiler(File *f, int *v)
{
    assert(f != NULL && v != NULL);

    if (estVide(f))
        return -1;
    
    File *temp = f->tete;
    *v = temp->valeur;
    
    f->tete = f->tete->queue;

    free(temp);
    return 0;
}

void libererFile(File *f)
{
    while (!estVide(f))
    {
        int v;
        defiler(f, &v);
    }

    free(f);
}

int main(void)
{
    SetConsoleOutputCP(CP_UTF8);

    // Enfiler 1 2 3 et défiler 1 2 3 et l'afficher
    File *f = malloc(sizeof(File));
    assert(f != NULL);
    f->tete = NULL;
    f->queue = NULL;

    enfiler(f, 1);
    printf("Enfile : 1\n");
    enfiler(f, 2);
    printf("Enfile : 2\n");
    enfiler(f, 3);
    printf("Enfile : 3\n");

    int v;
    defiler(f, &v);
    printf("Valeur défilée : %d\n", v);
    defiler(f, &v);
    printf("Valeur défilée : %d\n", v);
    defiler(f, &v);
    printf("Valeur défilée : %d\n", v);

    libererFile(f);

    return EXIT_SUCCESS;
}