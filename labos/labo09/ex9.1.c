#include <stdio.h>
#include <stdlib.h>
#include <windows.h>


// Premier pointeur de fonction
// int (*f)(int, int)

// stocker une fonction dans une variable et l'appeler

// écris addition, soustratction, multiplication
int addition (int a, int b)
{
    return a + b;
}

int soustraction(int a, int b)
{
    return a - b;
}

int multiplication (int a, int b)
{
    return a * b;
}


int main(void)
{
    SetConsoleOutputCP(CP_UTF8);

    int val1 = 5;
    int val2 = 3;

    int (*f)(int,int); 

    f = addition;
    printf(" %d + %d = %d\n", val1, val2, f(val1, val2));

    f = soustraction;
    printf(" %d - %d = %d\n", val1, val2, f(val1, val2));

    f = multiplication;
    printf(" %d * %d = %d\n", val1, val2, f(val1, val2));

    return 0;
}