#include <assert.h>
#include <stdio.h>
#include <stdlib.h> 
#include <windows.h>

// FACTORIELLE ET PUISSANCE RECURSIVE

/*
    Factorielle(n) avec unsigned long long
    puissance(x, n) en version rapide x^n = (x^(n/2))² si n est pair

*/

unsigned long long factorielle(int n)
{
    assert (n > 0);

    if (n == 1)
        return 1;
    
    return n * factorielle(n - 1);
}

double puissance(double x, int n)
{
    assert (n >= 0);

    if(n == 0)
        return 1;
    else if(n % 2 == 0)
    {
        double moitie = puissance(x, n / 2) ;
        return moitie * moitie;
    }
    else
        return x * puissance(x, n - 1);
}   

int main(void)
{
    SetConsoleOutputCP(CP_UTF8);

    int nbre = 2;

    int exposant = 10;

    printf("Factorielle de %d = %lld\n", nbre, factorielle(nbre));
    printf("Puissance de %d^%d = %.f\n", nbre, exposant, puissance((double)nbre, exposant));

    return 0;

}