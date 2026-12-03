#include <stdio.h>
#include <assert.h>
#include <stdlib.h>
#include <windows.h>


// Supprimer le premier noeud qui contient une valeur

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

// retourne 1 si élément supprimé - 0 sinon
int supprimer(Noeud **tete, int valeur)
{
    assert(tete != NULL);

    // cas liste vide
    if(*tete == NULL)
    {
        printf("Liste vide\n");
        return 0;
    }

    //  cas la valeur est dans l'élément de tête
    if((*tete)->valeur == valeur)
    {
        Noeud *aSupp = *tete;
        *tete = (*tete)->suivant;
        free(aSupp);
        return 1;
    }
    
    // cas où la valeur est après l'élément de tête
    // l'élément précédent celui à supprimer doit pointer sur l'élément d'après suppression

    Noeud *noeudPrec = NULL;

    for(noeudPrec= *tete; noeudPrec->suivant != NULL; noeudPrec = noeudPrec->suivant)
        if(noeudPrec->suivant->valeur == valeur)
            break;

    // si noeudPrec est devenu le dernier élément de la liste 
    // alors c'est que la valeur du dernier élément ne correspondait pas à la valeur recherchée
    // car cela a été testé à l'itération précédente
    // et alors noeudPrec serait à l'avant-dernière position de la liste donc le if ne serait pas vrai ici
    if(noeudPrec->suivant == NULL)
        return 0;

    Noeud *noeudASupp = noeudPrec->suivant;

    // on attribue au noeud précédent l'adresse du noeud après celui à supprimer
    noeudPrec->suivant = noeudASupp->suivant;

    // on free le noeud à supprimer
    free(noeudASupp);    
    return 1;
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
    
    supprimer(&tete, 30);

    putc('\n', stdout);
    afficherListe(tete);

    libererListe(&tete);

    return 0;
}