#include <stdio.h>
#include <assert.h>
#include <stdlib.h>
#include <windows.h>
#include <stdbool.h>

#define MAX 100
// LIFO push/ pop

// pile d'entiers de capacité fixe

// sommet = prochaine case libre dans le tableau
// estPleine() vérifie si taille max atteinte

// A FAIRE: struct Pile : tab de 100 entiers et sommet
// empiler, depiler, sommet , est vide
// si erreur empiler pile pleine ou dépiler pile vide => return -1
// sinon return 0 

typedef struct Pile
{
    int tab[MAX];
    int sommet;
} Pile;

bool estPleine(const Pile *p)
{
    return p->sommet == MAX;
}

bool estVide(const Pile *p)
{
    return p->sommet == 0;
}

int sommet(const Pile *p, int *v)
{
    assert(p != NULL && v != NULL);

    if (estVide(p))
        return -1;

    *v = p->tab[p->sommet - 1];
    return 0;
}


int empiler(Pile *p, int v)
{
    assert( p != NULL);

    // pas possible d'empiler si au sommet de la pile
    if(estPleine(p))
        return -1;
    
    p->tab[p->sommet++] = v;

    return 0;
}

int depiler(Pile *p, int *v)
{
    assert (p != NULL && v != NULL);

    // pas possible de dépiler si la pile est vide
    if(estVide(p))
        return -1;
    
    *v = p->tab[--p->sommet];

    return 0;    
}


void afficherPile(const Pile *p)
{
    assert(p != NULL);
    
    if(p->sommet == 0)
    {
        puts("La pile est vide");
        return;
    }

    for (int i = 0; i < p->sommet; i++)
        printf("Elément %d de la pile | valeur = %d\n", i + 1, p->tab[i]);
}

int main(void)
{
    SetConsoleOutputCP(CP_UTF8);
  
    Pile pileTest = {
        .tab = {0 ,1},
        .sommet = 2
        };

    int temp = 0;

    afficherPile(&pileTest);

    for (int i = 0; i < 3; i++)
        if(depiler(&pileTest, &temp) != 0)
            fprintf(stderr, "Erreur dépilage - pile vide\n");

    afficherPile(&pileTest);

    for (int i = 0; i < 5; i++)
        if(empiler(&pileTest, i * i) != 0)
            fprintf(stderr, "Erreur empilage - pile pleine");

    afficherPile(&pileTest);

    return 0;
}