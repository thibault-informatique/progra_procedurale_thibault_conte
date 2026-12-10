#include <assert.h>
#include <stdio.h>
#include <windows.h>

//RECHERCHE DICHOTOMIQUE

// via tableau trié en coupant l'intervalle en deux

/*
    Version itérative avec debut, fin, milieu
    Compte les comparaisons et compare avec l'exercice 1 sur 1000 valeurs
*/

// Recherche Linéaire : retourne le premier indice  du tab contenant la valeur v sinon -1
int rechercheLineaire(const int *t, int n, int v, int *nbComparaisons)
{
    assert(t != NULL && nbComparaisons != NULL && n > 0);

    // compteur mis à 0
    *nbComparaisons = 0;

    // on itére pour chercher la valeur
    for (int i = 0; i < n ; i++)
    {
        (*nbComparaisons)++;

        if(t[i] == v)
        {
            return i;
        }
    }

    // si rien trouvé
    return -1;
}

// Recherche Dichotomique : retourne le premier indice  d'un tab TRIE contenant la valeur v sinon -1
// on divise à chaque itération le tableau par 2
int rechercherDichotomique(const int *t, int n, int v, int *nbComparaisons)
{
    assert(t != NULL && nbComparaisons != NULL && n > 0);

    int debut = 0;
    int fin = n - 1;
    

    // compteur mis à 0
    *nbComparaisons = 0;

    // on cherche la valeur
    // si on ne met pas le = on ne teste pas le dernier élément
    while (debut <= fin)
    {
        int milieu = debut + (fin - debut) / 2; // evite un dépassement sur les grands tableaux
        (*nbComparaisons)++;

        // si bonne valeur, retourne indice
        if (t[milieu] == v)
            return milieu;
        // si plus petit, fin vaut milieu - 1
        else if(v < t[milieu])        
            fin = milieu - 1;
        // si plus grand, début vaut milieu + 1
        else
            debut = milieu + 1;
    }
    // si aucune valeur trouvée
    return -1;
}

int main(void)
{
    SetConsoleOutputCP(CP_UTF8);

    int tab1[1000] = {0};
    int nbDeComparaisons = 0;
    int indiceValeur = -2;

    // on remplit le tab 1 de 0 à 9999
    for (int i = 0; i < 1000; i++)
        tab1[i] = i;

    indiceValeur = rechercherDichotomique(tab1, 1000, 742, &nbDeComparaisons);

    if(indiceValeur != -1)
        printf("Trouvé à l'indice: %d en %d comparaisons\n",indiceValeur, nbDeComparaisons);        
    else
        puts("Valeur non trouvée\n");

    if(rechercheLineaire(tab1, 1000, 742, &nbDeComparaisons) != -1)
        printf("(Linéaire : %d comparaisons\n", nbDeComparaisons);
    else
        puts("Valeur non trouvée\n");
    return 0;
}