#include <stdio.h>
#include <assert.h>
#include <stdlib.h>
#include <windows.h>


// libérer la liste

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

// longueur de la liste
int longueur(const Noeud *tete)
{
    assert (tete != NULL);

    int compteur = 0;

    for(const Noeud *n = tete; n != NULL; n = n->suivant)
        compteur++;

    return compteur;
}

Noeud *chercher(Noeud *tete, int valeur)
{
    assert(tete != NULL);


    for(Noeud *n = tete; n != NULL; n = n->suivant)
        if(n->valeur ==  valeur)
            return n;

    // si pas trouvé NULL renvoyé
    return NULL;
}

void libererListe(Noeud **tete)
{
    assert(tete != NULL);

    for(Noeud *n = *tete; n != NULL;)
    {
        Noeud *suivant = n->suivant;

        free(n);

        n = suivant;
    }

    *tete = NULL;

    printf("\nListe libérée\n");
}

int main(void)
{
    SetConsoleOutputCP(CP_UTF8);
    
    Noeud *tete = NULL;

    insererTete(&tete, 10);
    insererQueue(&tete, 20);
    insererTete(&tete, 5);
    insererQueue(&tete, 30);

    afficherListe(tete);
    
    libererListe(&tete);

    return 0;
}