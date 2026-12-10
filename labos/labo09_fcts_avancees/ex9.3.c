#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <windows.h>

// CALLBACK | MAP

// appliquer à tout un tableau

// Une fonction générique qui applique une transformation à chaque élément.

// Écris appliquer qui reçoit le tableau et la fonction.
// Teste avec doubler, carre et oppose

typedef int (*Operation)(int *, int);

int doubler(int *t, int n)
{
    if (t == NULL || n <= 0)
        return -1;

    for (int i = 0; i < n; i++)
    {
        t[i] = t[i] * 2;
    }

    return 0;
}

int carre(int *t, int n)
{
    
    if (t == NULL || n <= 0)
        return -1;

    for (int i = 0; i < n; i++)
    {
        t[i] = t[i] * t[i];
    }

    return 0;
}

int oppose(int *t, int n)
{
    
    if (t == NULL || n <= 0)
        return -1;

    for (int i = 0; i < n; i++)
    {
        t[i] = -t[i];
    }

    return 0;
}

void appliquer(int *t, int n, Operation f)
{
    assert ( t != NULL && n > 0);

    f(t, n);
}


int main(void)
{
    SetConsoleOutputCP(CP_UTF8);

    Operation ops[3] = {doubler, carre, oppose};

    int tab[4] = {1,2,3,4};

    puts("\nTableau du départ: ");
    for (int j = 0; j < 4; j++)
    {
        printf("%3d ", tab[j]);
    }
    putc('\n', stdout);

    puts("\nDoubler | carré | opposé");
    // boucle externe , on fait 1x chaque opération
    for (int i = 0; i < 3; i++)
    {
        // une opération à la fois sur tous les éléments du tab
        appliquer(tab, 4, ops[i]);
        for (int j = 0; j < 4; j++)
        {
            printf("%3d ", tab[j]);
        }
        putc('\n', stdout);
    }
    printf("\n\n");

    return 0;
}