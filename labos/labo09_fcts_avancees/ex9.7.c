#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>
#include <windows.h>

// !!! PAS ACQUIS !!!

// RECHERCHE avec BSEARCH

// = la recherche dichotomique de la bibli standard

/*
    Trie un tableau de mots avec qsort et strcmp
    Recherche plusieurs mots avec bsearch
*/

// Indice Pour un tableau de char *, le comparateur reçoit des char ** : strcmp(*(char **)a, *(char **)b)


void *bsearch(const void *cle, const void *base, size_t n,
              size_t taille, int (*cmp)(const void *, const void *));
              

int cmp_string(const void *a, const void *b)
{
    return strcmp(*((char * const *)a), *((char * const *)b));
}


int main(void)
{
    char *tabNom[4] = {"switch", "routeur", "imprimante", "firewall"};
    
    char *cle1 = "switch";
    char *cle2 = "modem";

    // 1 tri du tableau de string
    qsort(tabNom, 4, sizeof *tabNom, cmp_string);

    if(bsearch(&cle1, tabNom, 4, sizeof *tabNom, cmp_string) != NULL)
        printf("%s -> trouvé\n", cle1);
    else
        printf("%s -> absent\n", cle1);

    if(bsearch(&cle2, tabNom, 4, sizeof *tabNom, cmp_string) != NULL)
        printf("%s -> trouvé\n", cle2);
    else
        printf("%s -> absent\n", cle2);

    return 0;
}


