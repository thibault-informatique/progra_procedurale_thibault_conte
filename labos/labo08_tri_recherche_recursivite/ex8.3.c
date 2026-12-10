#include <assert.h>
#include <stdio.h>
#include <windows.h>

#define DEBUG 1

//TRI PAR SELECTION  (plus efficace que TRI PAR ECHANGE voir ci-dessous)

// Chercher le minimum de la partie non triée et le placer au début

/*
    Trie {29,10,14,37,13} et affiche le tableau après chaque passage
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

// + coûteux O(n²), plus d'échange
// on échange chaque voisin entre eux
void triParEchange(int *t, int n)
{
    assert(t != NULL && n > 0);

    for (int i = 0; i < n - 1; i++)
        for (int j = i + 1; j < n; j++)
         // si l'élément de D est plus petit, on permute
            if (t[j] < t[i])
            {
                echanger(t, i, j); 
#if DEBUG  
                printTab(t,n);
#endif
            }
}

// coût = O(n)
// on cherche le plus petit dans le tableau pour le mettre à G
void triParSelection(int *t, int n)
{
    assert(t != NULL && n > 0);

    for (int i = 0; i < n - 1; i++)
    {
        int min = i;

        for (int j = i + 1; j < n; j++)
        {
         // on recherche le plus petit pour le mettre à G (en partant de l'indice i)
            if (t[j] < t[min]) // t[min] pour comparer au min courant
            {
                min = j;
            }
        }

        // si le min n'est pas tout à G, on permute; sinon, il est déjà à la bonne place
        if(min != i)
        {
            echanger(t, i, min); 
#if DEBUG  
        printTab(t,n);
#endif
        }
    }
}

int main(void)
{
    SetConsoleOutputCP(CP_UTF8);

    int tab[5] = {29,10,14,37,13};

    triParSelection(tab, 5);

    return 0;
}