#include <stdio.h>
#include <assert.h>

// construire à la main une liste de 3 noeuds à afficher

typedef struct Noeud 
{   
    int valeur; 
    struct Noeud *suivant; 
} Noeud;

void afficherListe(const Noeud *tete)
{    
    int i = 0;

    for (const Noeud *n = tete; n != NULL; n = n->suivant)
    {
        printf("Noeud %d | valeur = %d\n", ++i, n->valeur);
    }
}

int main(void)
{
    Noeud noeud3 = {8, NULL};
    Noeud noeud2 = {3, &noeud3};
    Noeud noeud1 = {5, &noeud2};

    afficherListe(&noeud1);

    return 0;
}