#include <stdio.h>
#include <stdlib.h>

// Calculatrice à tableau de fonctions

// Un typedef  pour le type dʼopération.
// Un tableau de 4 podoubleeurs de fonctions indexé par le choix du menu.
// Le choix est vérifié avant lʼappel.

typedef double(*Operation)(double, double);

double addition (double a, double b)
{
    return a + b;
}

double soustraction(double a, double b)
{
    return a - b;
}

double multiplication (double a, double b)
{
    return a * b;
}

double division (double a, double b)
{
    if(b == 0)
    {
        fprintf(stderr, "Division par 0 impossible");
        exit(EXIT_FAILURE);
    }

    return a / b;
}


int main(void)
{
    double val1 = 3.2f;
    double val2= 0.f;

    Operation ops[4]= {addition, soustraction, multiplication, division};

   
    for(int i = 0; i < 4; i++)
    {
        printf("Choix (0-3) : %d\n", i);
        printf("%lf +-*/ %lf = %.2lf\n", val1, val2, ops[i](val1, val2));
    }

    return 0;
}