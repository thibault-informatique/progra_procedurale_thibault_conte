#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <windows.h>


// qsort sur des entiers

// utiliser le tri de la bibliothèque standard

/*
    Ecirs un comparateur croissant et un comparateur décroissant
    trie le même tableau dans les 2 sens
*/

// Évite return x - y;  (risque de dépssement) : préfère (x > y) - (x < y)



int comparerCroissant(const void *a, const void *b)
{
    assert(a != NULL && b != NULL);

    int x = *(const int *) a;
    int y = *(const int*) b;

    return (x > y) - (x < y); // -1 si x < y -> a avant b -> croissant
}

// qsort 1 si vrai, 0 si égal, -1 si faux
int comparerDecroissant(const void *a, const void *b)
{
    assert(a != NULL && b != NULL);

    int x = *(const int *) a;
    int y = *(const int*) b;

    return (x < y) - (x > y); // +1 si x < y  →  a après b  →  décroissant
}


void printTab(int tab[], int n)
{
    assert (tab != NULL && n > 0);

    for(int i = 0; i < n; i++)
        printf("%d ", tab[i]);
    
    putc('\n', stdout);
}


int main(void)
{
    SetConsoleOutputCP(CP_UTF8);
    
    int tab[5] = {3, 14, 9, 41, 27};

    printf("Tab avant modif\n");
    printTab(tab, 5);

    qsort(tab, 5, sizeof *tab, comparerCroissant);

    printf("Tab après comparaison croissante\n");
    printTab(tab, 5);

    qsort(tab, 5, sizeof *tab, comparerDecroissant);

    printf("Tab après comparaison décroissante\n");
    printTab(tab, 5);


    return 0;
}