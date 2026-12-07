#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <windows.h>

// CALLBACK | PREDICAT

//Compter ou extraire les éléments qui respectent une condition.

// Un prédicat renvoie 1 ou 0 : estPair, estPositif, estPremier.
// "compterSi" compte les éléments qui satisfont le prédicat.

int estPair(int n)
{
    return n % 2 == 0;
}

int estPositif(int n)
{
    return n >= 0; 
}

// récupérer du ppt algorithmie
int estPremier(int n) 
{
    if (n < 2) return 0;
    if (n % 2 == 0) return n == 2;          /* seul pair premier : 2 */
    for (int d = 3; d * d <= n; d += 2) {   /* diviseurs impairs ≤ √n */
        if (n % d == 0) return 0;
    }
    return 1;
}



int compterSi(const int *t, int n, int (*pred)(int))
{
    assert (t != NULL && pred != NULL);

    int resultat = 0;

    for(int i = 0; i < n; i++)
        if(pred(t[i]))
            resultat++;

    return resultat;
}

int main(void)
{
    int nbDePositifs = 0, nbDePair = 0, nbDePremiers = 0;
    int tab[6] = {-3, 2, 7, 8, -10, 13};


    nbDePair     = compterSi(tab, 6, estPair);
    nbDePositifs = compterSi(tab, 6, estPositif);
    nbDePremiers = compterSi(tab, 6, estPremier);

    printf("Tableau : ");

    for(int i = 0; i < 6; i++)
        printf("%d ", tab[i]);

    printf("\nPairs : %d   Positifs : %d   Premiers : %d\n",
        nbDePair, nbDePositifs, nbDePremiers);

    return 0;
}