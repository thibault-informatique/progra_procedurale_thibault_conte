#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>
#include <assert.h>

#define NB_ETUDIANTS 5

#define CHEMIN_FICHIER "result_etudiants_binaire"
typedef struct 
{
    // remplacement du pointeur par un tab de char car sinon on sauve des adresses via pointeurs et pas des données
    char nom[32];
    double note;
} Etudiant;

int exporterCsv(const char *chemin, const Etudiant *t, int n, long long int *taille_fichier)
{
    if (chemin == NULL || t == NULL || taille_fichier == NULL) { fprintf(stderr, "exporterCsv(): arguments NULL\n"); return EXIT_FAILURE;}
    
    if (n <= 0) {fprintf(stderr, "le tableau doit contenir au moins un élève\n"); return EXIT_FAILURE;}

    FILE *f = fopen(chemin, "w");

    if(f == NULL) { perror(chemin); return EXIT_FAILURE;}

    // 1) en tête

    fprintf(f, "nom;notes\n");

    // 2) les valeurs

    for(int i = 0; i < n; i++)
        fprintf(f, "%s;%.2f\n", t[i].nom, t[i].note);

    *taille_fichier = ftell(f);

    fclose(f);

    return EXIT_SUCCESS;
}




int main(void)
{
    SetConsoleOutputCP(CP_UTF8);

    // utiliser pour fwrite et fread
    int nbrEtudiant = NB_ETUDIANTS;
    long long int taille_fichier = 0;

    Etudiant tab[NB_ETUDIANTS] = {{"Alice", 15.00f},{"Bilal", 9.00f}, {"Chloé", 12.00f}, {"Arthur", 15.50f}, {"Nicolas", 7.00f}}; 

    Etudiant tabRetour[NB_ETUDIANTS] = {0};
    

    // affichage
    putc('\n', stdout);
    puts("*** Affichage AVANT écriture - lecture dans un fichier binaire ***");
    for(int i = 0; i < nbrEtudiant; i++)
        printf("Nom : %-30s| Note : %.2lf\n", tab[i].nom, tab[i].note);
    putc('\n', stdout);
    

    /**************
        ECRITURE
        BINAIRE
     *************/
    FILE *f = fopen(CHEMIN_FICHIER, "wb");

    if (f == NULL) { perror(CHEMIN_FICHIER); return EXIT_FAILURE;}
    
  
    // écrire l'en-tête => le nbre d'éléments ici d'étudiants
    fwrite(&nbrEtudiant, sizeof(nbrEtudiant), 1,f);

    // écrire chaque étudiant
    fwrite(tab, sizeof(tab[0]), nbrEtudiant, f);

    
    taille_fichier = ftell(f);

    fclose(f);

    printf("Ecrit(binaire): %d étudiants (%lld octets)\n\n", nbrEtudiant, taille_fichier);

     /**************
        ECRITURE
          CSV
     *************/
    if (exporterCsv("comparaison_tabcsv_vs_binaire.csv", tab, NB_ETUDIANTS, &taille_fichier) == EXIT_FAILURE)
    {
        fprintf(stderr, "exportation ratée\n");
        return EXIT_FAILURE;
    }
  
    printf("Ecrit(csv): %d étudiants (%lld octets)\n\n", nbrEtudiant, taille_fichier);

    /**************
       LECTURE
     *************/
    f = fopen(CHEMIN_FICHIER, "rb");

    if (f == NULL) { perror(CHEMIN_FICHIER); return EXIT_FAILURE;}

    // récupération de l'en-tête
    fread(&nbrEtudiant, sizeof(nbrEtudiant), 1, f);

    if(nbrEtudiant <= 0) { fprintf(stdout, "le fichier ne contient pas d'étudiant\n"); return EXIT_FAILURE;}
    if(nbrEtudiant > NB_ETUDIANTS) { fprintf(stdout, "le fichier contient plus d'étudiants que de places dans le tableau\n"); return EXIT_FAILURE;}
    
    // récupération des étudiants
    fread(tabRetour, sizeof(tab[0]), nbrEtudiant, f);

    fclose(f);

    // affichage
    puts("*** Affichage APRES écriture - lecture dans un fichier binaire ***");
    for(int i = 0; i < nbrEtudiant; i++)
        printf("Nom : %-30s| Note : %.2lf\n", tabRetour[i].nom, tabRetour[i].note);
    putc('\n', stdout);
    
    
    return 0;

}