#include <stdio.h>
#include <assert.h>
#include <stdlib.h>
#include <windows.h>
#include <stdbool.h>

#define MAX 100
// LIFO application

// vérifier qu'une experssion a des parenthèses, crochets et accolades bien imbriqués

// Empiler chaque symbole ouvrant
// Dépiler pour chaque symbole fermant et vérifier la correspondance
// expression correcte si la pile est vide à la fin

typedef struct Pile
{
    int tab[MAX];
    int sommet;
} Pile;

bool estPleine(const Pile *p)
{
    return p->sommet == MAX;
}

bool estVide(const Pile *p)
{
    return p->sommet == 0;
}

int sommet(const Pile *p, int *v)
{
    assert(p != NULL && v != NULL);

    if (estVide(p))
        return -1;

    *v = p->tab[p->sommet - 1];
    return 0;
}


int empiler(Pile *p, int v)
{
    assert( p != NULL);

    // pas possible d'empiler si au sommet de la pile
    if(estPleine(p))
        return -1;
    
    p->tab[p->sommet++] = v;

    return 0;
}

int depiler(Pile *p, int *v)
{
    assert (p != NULL && v != NULL);

    // pas possible de dépiler si la pile est vide
    if(estVide(p))
        return -1;
    
    *v = p->tab[--p->sommet];

    return 0;    
}

void afficherPile(const Pile *p)
{
    assert(p != NULL);
    
    if(p->sommet == 0)
    {
        puts("La pile est vide");
        return;
    }

    for (int i = 0; i < p->sommet; i++)
        printf("Elément %d de la pile | valeur = %d\n", i + 1, p->tab[i]);
}

// Empiler chaque symbole ouvrant
// Dépiler pour chaque symbole fermant et vérifier la correspondance
// expression correcte si la pile est vide à la fin
int estEquilibree(const char *expr)
{
    assert (expr != NULL);

    Pile symboles = {0};

    int avantDernierSymbole;

    for (int i = 0; expr[i] != '\0'; i++)
    {
        // gestion symboles ouvrants => on empile tant qu'il y a de la place
        if (expr[i] == '(' || expr[i] == '{' ||expr[i] == '[')
        {
            if(empiler(&symboles, expr[i]) != 0)
            {
                fprintf(stderr, "Expression avec trop de symboles / pile pleine\n");
                return -1;
            }
        }
        // gestion symboles fermants => on dépile et on vérifie correspondance
        else if(expr[i] == ')' || expr[i] == '}' || expr[i] == ']')
        {   
            // on depile et on vérifie que la liste n'est pas vide
            if(depiler(&symboles, &avantDernierSymbole) == 0)
            {
                // on teste chaque symbole fermant pour voir s'il correspond à l'avant dernier symbole mémorisé dans la pile
                if ((avantDernierSymbole != '(' && expr[i] == ')') ||
                    (avantDernierSymbole != '{' && expr[i] == '}') ||
                    (avantDernierSymbole != '[' && expr[i] == ']') )
                {
                    fprintf(stdout, "Erreur concordance des symboles ouvrants/fermants\n");
                    return 1;
                }
            }
            // sinon on reporte l'erreur pile vide depiler (...) != 0 donc erreur
            else
            {
                fprintf(stderr, "Expression avec trop peu de symboles/ pile vide\n");
                return -1;
            }
        }
    }

    // à la fin de l'expression => si la pile est vide et que pas d'erreur détectée alors l'expression est correcte

    if(estVide(&symboles))
        return 0;
    else
    {
        fprintf(stdout, "Erreur concordance des symboles ouvrants/fermants\n");
        return 1;
    }
}

int main(void)
{
    SetConsoleOutputCP(CP_UTF8);

    const char *expressions[] = {
        "{t[i] = (a + b);}",
        "( [ a + b ) ]",
        "((a)"
    };

    for (int i = 0; i < 3; i++)
        printf("%-20s -> %s\n", expressions[i],
               estEquilibree(expressions[i]) == 0 ? "équilibrée" : "NON équilibrée");


    return EXIT_SUCCESS;
}