#include <assert.h>
#include <stdio.h>
#include <windows.h>

#define DEBUG 1

//TRI A BULLES OPTIMISE 

// le tri à bulles s'arrête dès qu'un passage ne fait aucun échange

/*
    Implémente la version avec drapeau "echange"
    Affiche le nbre de passages pour un tableau déjà trié et pour un tableau inversé de 6 éléments
*/

// échange les valeurs aux indices i et j du tableau
// NB : pas de vérification ici de la validité des indices fournis
void echanger(int *t, int i, int j)
{
    assert(t != NULL);

    int temp = t[i];
    t[i] = t[j];
    t[j] = temp;
}

void printTab(int *t, int n)
{
    assert(t != NULL && n > 0);

    for (int i = 0; i < n; i++)
        printf("%d ", t[i]);

    putc('\n', stdout);
}


// renvoie le nbre de passages
// fait remonter l'élément le plus grand tout "en haut" (vers la droite) sauf si drapeau
//  compare les éléments deux à deux adjacents et les échange au fil de l'eau, ce qui fait « remonter » le plus grand comme une bulle.
int triBulles(int *t, int n)
{
    assert(t != NULL && n > 0);

    int nbDeComparaisons = 0;

    int echange;

    do{
        echange = 0;
        nbDeComparaisons++;

        for (int i = 0; i < n - nbDeComparaisons ; i++)
            if (t[i] > t[i + 1])
            {
                echanger(t, i, i + 1);
                echange = 1;
            }


    } while (echange); // arret si aucun échange

    return nbDeComparaisons;
}

int main(void)
{
    SetConsoleOutputCP(CP_UTF8);

    int tab[6] = {10,13,14,29,37,44};

    int tabInv[6] = {44,37,29,14,13,10};

    printf("Déjà trié: %d passage(s)\n", triBulles(tab, 6));

    printf("Inversé: %d passage(s)\n", triBulles(tabInv, 6));

    
    return 0;
}