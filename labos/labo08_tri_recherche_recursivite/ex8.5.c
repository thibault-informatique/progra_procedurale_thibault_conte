#include <assert.h>
#include <stdio.h>
#include <stdlib.h> // srand, rand , clock
#include <time.h>
#include <windows.h>

#define DEBUG 1
// COMPARAISON TRI en ajoutant TRI PAR INSERTION

void echanger(int *t, int i, int j)
{
    assert(t != NULL);

    int temp = t[i];
    t[i] = t[j];
    t[j] = temp;
}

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

// coût = O(n)
// on cherche le plus petit dans le tableau pour le mettre à G
int triParSelection(int *t, int n)
{
    assert(t != NULL && n > 0);

    int nbDeComparaisons = 0;

    for (int i = 0; i < n - 1; i++)
    {
        nbDeComparaisons++;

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
        }
    }

    return nbDeComparaisons;
}

// On prend les éléments un par un et on insère chacun à sa place dans la partie déjà triée, en décalant les plus grands vers la droite
// on démarre du premier élément comme première valeur triée
int triParInsertion(int *t, int n)
{
    assert(t != NULL && n > 0);

    int nbDeComparaisons = 0;

    for (int i = 1; i < n ; i++)
    {
        // si l'élément examiné est plus petit que le plus grand de la partie triée, il faut l'insérer à la bonne place dans cette partie
        if(t[i] < t[ i - 1])
        {
            int temp = t[i]; // élément à insérer
            int pos = i;

            // on compare avec les élément triés dans un ordre décroissant pour trouver où l'insérer
            for(int j = i - 1; j >= 0 ; j--)
            {          
                nbDeComparaisons++;
                // si l'élément à insérer est plus petit, il faut continuer à reculer
                if(t[j] > temp)
                    pos = j;
                //sinon on est au bon endroit
                else
                    break;
            }

            // on décale les éléments vers la D 
            for(int h = i; h > pos ; h--)
            {
               t[h] = t[h - 1];
            }

            // on insère
            t[pos] = temp;
        }
        
    }
    return nbDeComparaisons;
}

void genRandomNb(int *t, int n)
{
    assert(t!= NULL && n > 0);

    for(int i = 0; i < n ; i++)
        t[i] = rand(); 
}

// copie les n éléments de src dans dest
void copierTab(const int *src, int *dest, int n)
{
    assert(src != NULL && dest != NULL && n > 0);

    for (int i = 0; i < n; i++)
        dest[i] = src[i];
}

int main(void)
{
    SetConsoleOutputCP(CP_UTF8);

    int tab1[20000] = {0};

    int tCopieSelec[20000] = {0};
    int tCopieBulles[20000] = {0};
    int tCopieInsertion[20000] = {0};

    int nbDeComparaisons = 0;
    
    clock_t debutTri = 0;
    clock_t finTri = 0;

    double tempsEcoule = 0.00;

    // init graine 
    srand((unsigned)time(NULL));

    // idem aléatoirement pour tab2
    genRandomNb(tab1, 20000);

    // copie dans les 3 tabs
    copierTab(tab1, tCopieBulles,20000);
    copierTab(tab1, tCopieSelec,20000);
    copierTab(tab1, tCopieInsertion,20000);


    printf("%-12s %12s %14s\n", "Tri", "Temps (s)", "Echanges");

    // Tri Sélection
    debutTri = clock();
    nbDeComparaisons = triParSelection(tCopieSelec, 20000);
    finTri = clock();
    
    tempsEcoule = (double)(finTri - debutTri) / CLOCKS_PER_SEC;

    printf("%-12s %12.3f %14d\n", "Selection", tempsEcoule, nbDeComparaisons);    
   
    // Tri Bulles

    debutTri = clock();
    nbDeComparaisons = triBulles(tCopieBulles, 20000);
    finTri = clock();
    
    tempsEcoule = (double)(finTri - debutTri) / CLOCKS_PER_SEC;
    
    printf("%-12s %12.3f %14d\n", "Bulles", tempsEcoule, nbDeComparaisons);

    // Tri Insertion

    debutTri = clock();
    nbDeComparaisons = triParInsertion(tCopieInsertion, 20000);
    finTri = clock();
    
    tempsEcoule = (double)(finTri - debutTri) / CLOCKS_PER_SEC;
    
    printf("%-12s %12.3f %14d\n", "Insertion", tempsEcoule, nbDeComparaisons);

   
    return 0;
}