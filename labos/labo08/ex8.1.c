#include <assert.h>
#include <stdio.h>
#include <stdlib.h> // srand, rand
#include <time.h>
#include <windows.h>


// RECHERCHE LINEAIRE INSTRUMENTEE

// mesurer le travail d'une recherche en comptant les comparaisons

/*
    Remplis un tableau de 1000 entiers aléatoires
    la fonction renvoie l'indice trouvé ou -1 et compte les comparaisons
    teste une valeur présente au début, à la fin et absente
*/


// retourne le premier indice  du tab contenant la valeur v sinon -1
int rechercheLineaire(const int *t, int n, int v, int *nbComparaison)
{
    assert(t != NULL && nbComparaison != NULL && n > 0);

    // compteur mis à 0
    *nbComparaison = 0;

    // on itére pour chercher la valeur
    for (int i = 0; i < n ; i++)
    {
        (*nbComparaison)++;

        if(t[i] == v)
        {
            return i;
        }
    }

    // si rien trouvé
    return -1;
}

void genRandomNb(int *t, int n)
{
    assert(t!= NULL && n > 0);

    for(int i = 0; i < n ; i++)
        t[i] = rand() % 524; 
}

int main(void)
{
    SetConsoleOutputCP(CP_UTF8);

    int tab1[10000] = {0};
    int tab2[10000] = {0};

    int nbDeComparaison = 0;

    srand((unsigned)time(NULL));

    // on remplit le tab 1 de 0 à 9999
    for (int i = 0; i < 10000; i++)
        tab1[i] = i;

    // idem aléatoirement pour tab2
    genRandomNb(tab2, 10000);

    printf("10 premiers éléments des tableaux:\n");
    
    for (int i = 0; i < 10; i++)
        printf("%d ", tab1[i]);
    
    putc('\n', stdout);

    for (int i = 0; i < 10; i++)
        printf("%d ", tab2[i]);
    putc('\n', stdout);

    // test nbre de comparaison
    if(rechercheLineaire(tab1, 10000, 0, &nbDeComparaison) != -1)
        printf("Début: %d comparaison\n", nbDeComparaison);
    else
        puts("Valeur non trouvée\n");

    if(rechercheLineaire(tab1, 10000, 5000, &nbDeComparaison) != -1)
        printf("Milieu: %d comparaison\n", nbDeComparaison);
    else
        puts("Valeur non trouvée\n");
        
    if(rechercheLineaire(tab1, 10000, 9999, &nbDeComparaison) != -1)
        printf("Fin: %d comparaison\n", nbDeComparaison);
    else
        puts("Valeur non trouvée\n");

    if(rechercheLineaire(tab1, 10000, 10000, &nbDeComparaison) != -1)
        printf("Fin: %d comparaison\n", nbDeComparaison);
    else
        puts("Valeur non trouvée\n");


    // test tableau généré aléatoirement
    if(rechercheLineaire(tab2, 10000, 0, &nbDeComparaison) != -1)
        printf("Aléatoire: %d comparaison\n", nbDeComparaison);
    else
        puts("Valeur non trouvée\n");

    if(rechercheLineaire(tab2, 10000, 5876, &nbDeComparaison) != -1)
        printf("Aléatoire: %d comparaison\n", nbDeComparaison);
    else
        puts("Valeur non trouvée\n");

    return 0;
}