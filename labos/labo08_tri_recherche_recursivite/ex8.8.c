#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <assert.h>

#include <ctype.h> // tolower

// PALINDROME RECURSIF

// Une chaine est un palindrome si ses extremités sont égales et si l'intérieur est une palindrome

/*
    Ecris la version récursive avec deux indices
    Ignore les espaces et la casse (bonus)

*/

// 1 si palindrome, 0 sinon
int estPalindrome(const char *s, int debut, int fin)
{
    assert (s != NULL);

    // sauter les espaces de début
    while(s[debut] == ' ')
        debut++;
    
    while (s[fin] == ' ')
        fin--;        

    if(debut >= fin) // cas de base il reste un caractère ou tout a été consommé
        return 1;
  

    // tolower nécessite un unsigned char
    if(tolower((unsigned char)s[debut]) == tolower((unsigned char)s[fin]) && estPalindrome(s, debut + 1 , fin - 1))
        return 1;
    else
        return 0;
}

int main(void)
{
    char string1[] = " radar";
    char string2[] = "kayAk";
    char string3[] = "network";

    if(estPalindrome(string1, 0, strlen(string1) - 1))
        printf("%s est un palindrome\n", string1);
    else
       printf("%s n'est pas un palindrome\n", string1); 

    if(estPalindrome(string2, 0, strlen(string2) - 1))
        printf("%s est un palindrome\n", string2);
    else
       printf("%s n'est pas un palindrome\n", string2); 

    if(estPalindrome(string3, 0, strlen(string3) - 1))
        printf("%s est un palindrome\n", string3);
    else
       printf("%s n'est pas un palindrome\n", string3); 
    return 0;
}