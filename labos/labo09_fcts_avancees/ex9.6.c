#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>
#include <windows.h>


// QSORT sur des STRUCTURES

// Trier une liste d'étudiants selon plusieurs critères

/*
   Par note décroissante
   Par nom alphabétique
   par note décroissante, puis par nom en cas d'égalité
*/

// Convertis d'abord const Etudiant *ea = a ; puis compare ea->note

typedef struct 
{
    char *nom;
    double note;
} Etudiant;


int parNoteDesc(const void *a, const void *b)
{
    assert(a != NULL && b != NULL);

    const Etudiant *ea = a;
    const Etudiant *eb  = b;

    double x = ea->note;
    double y = eb->note;

    // si notes égales on trie par nom croissant
    if (x == y)
        return strcmp(ea->nom, eb->nom);
    // sinon par notes
    else
        return (x < y) - (x > y); // -1 si on souhaite que x soit avant y
}


int parNom(const void *a, const void *b)
{
    assert(a != NULL && b != NULL);

    const Etudiant *ea = a;
    const Etudiant *eb  = b;

    return strcmp(ea->nom, eb->nom); // ordre croissant
}

void printTabEtudiant(Etudiant tab[], int n)
{
    assert (tab != NULL && n > 0);

    for(int i = 0; i < n; i++)
    {
        printf("%s %.f\n", tab[i].nom, tab[i].note);
    }
    putc('\n', stdout);
}


int main(void)
{
    SetConsoleOutputCP(CP_UTF8);
    
    Etudiant tab[5] = {
        {"Alice", 15},
        {"Emma", 17},
        {"Bilal", 9},
        {"Chloe", 12},
        {"Hugo", 12},

    };

    printTabEtudiant(tab, 5);
    
    qsort(tab, 5, sizeof *tab, parNoteDesc);
    printf("Tab après tri note décroissante, si égalité par nom (ordre alphabétique)\n");
    printTabEtudiant(tab, 5);

    qsort(tab, 5, sizeof tab[0], parNom);
    printf("Tab après tri par nom\n");
    printTabEtudiant(tab, 5);

    return 0;
}