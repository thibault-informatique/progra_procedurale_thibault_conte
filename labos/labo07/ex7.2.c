#include <stdio.h>
#include <assert.h>
#include <stdlib.h>

// Insérer en tête et en queue

typedef struct Noeud 
{   
    int valeur; 
    struct Noeud *suivant; 
} Noeud;

int insererTete(Noeud **tete, int valeur)
{
    assert(tete != NULL);

    Noeud *new = (Noeud*) malloc(sizeof(*new));

    if (new == NULL) 
        return -1;    

    new->valeur = valeur;
    new->suivant = *tete; // NULL si liste vide, ancienne tête sinon

    *tete = new;

    return 0;
}

int insererQueue(Noeud **tete, int valeur)
{
    assert(tete != NULL);

    // creation nouvel élément
    Noeud *new = (Noeud*) malloc(sizeof(*new));

    if (new == NULL) 
        return -1;    

    new->valeur = valeur;
    new->suivant = NULL; // car dernier élément de la liste

    // si liste initiale vide
    if(*tete == NULL)
        *tete = new;
    // sinon on parcourt la liste jusqu'au dernier élément où .suivant = NULL
    else
    {

        Noeud *dernierNoeud = *tete;

        for(; dernierNoeud->suivant != NULL; dernierNoeud = dernierNoeud->suivant);

        // insertion de ce nouvel élément dans la liste
        dernierNoeud->suivant = new;
    }

    return 0;
}


void afficherListe(const Noeud *tete)
{
    assert(tete != NULL);
    
    int i = 0;

    for (const Noeud *n = tete; n != NULL; n = n->suivant)
    {
        printf("Noeud %d | valeur = %d\n", ++i, n->valeur);
    }
}


int main(void)
{
    Noeud *tete = NULL;

    insererTete(&tete, 10);
    insererQueue(&tete, 20);
    insererTete(&tete, 5);
    insererQueue(&tete, 30);

    afficherListe(tete);

    return 0;
}