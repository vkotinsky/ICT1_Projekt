#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "funkce_kont.h"
#include "funkce_cat.h"
#include <conio.h>


//Zobrazeni vseh kategorii
int show_cat(char* kategorie[], int* pocet_cat)
{
    int vybrany = 0;

     while (true)
    {
        system("cls");
        printf("a: Pridani kategorie\nn: Zadna kategorie\nEnter: Vybrani kategorie\nEsc: Ukonceni\n\n");
        for(int i = 0; i < *pocet_cat; i++)
        {
            if (i == vybrany)
            {
                printf("\n%d. %s <--", i + 1, kategorie[i]);
            }
            else 
            {
                printf("\n%d. %s ", i + 1, kategorie[i]);
            }
        }

        int klavesa = _getch();
        switch (klavesa)
        {
            //sipky
            case 0:
            case 224:
            {
                klavesa = _getch();
                if (klavesa == 72 && vybrany > 0) {
                    vybrany--; 
                }
                else if (klavesa == 80 && vybrany < *pocet_cat - 1) {   
                    vybrany++;
                }
                break;
            }
            case 27:
                return -2;
            case 13:
            {
                return vybrany;
            }
            case 'a':
            {
                add_cat(kategorie, pocet_cat);
                break;
            }
            case 'n':
            {
                return -1;
            }
        }
    }
}
//Pridani kategorie
void add_cat(char* kategorie[], int* pocet_cat)
{
    char jmeno_cat[DELKAJMENA];

    if (*pocet_cat >= MAX)
    {
        printf("Max kategorii\n");
        return;
    }

    system("cls");
    printf("Zadejte jmeno nove kategorie\n");
    fgets(jmeno_cat, DELKAJMENA, stdin);
    jmeno_cat[strcspn(jmeno_cat, "\n")] = 0;

    if (strlen(jmeno_cat) == 0)
    {
        printf("Jmeno kategorie nesmi byt prazdne!\n");
        _getch();
        return;
    }

    kategorie[*pocet_cat] = (char*)malloc(strlen(jmeno_cat) + 1);
    strcpy_s(kategorie[*pocet_cat], strlen(jmeno_cat) + 1, jmeno_cat);

    (*pocet_cat)++;
}
//Zobrazeni vseh kontaktu ve vybrane kategorii
void cat_info(char* kategorie[], int index, struct kontakt* prvni, int* pocet_cat)
{
    while (true)
    {
        system("cls");
        printf("Kontakty v kategorii: %s\n\n", kategorie[index]);
        struct kontakt* zacatek = prvni;
        
        while (zacatek)
        {
            if (strcmp(zacatek->kategorie, kategorie[index]) == 0)
            {
                printf("%s (%s %s) \n", zacatek->prezdivka, zacatek->jmeno, zacatek->prijmeni);  
            }
            zacatek = zacatek->dalsi;
        }
        printf("\n\nd: Odstraneni kategorie");
        printf("\nu: Uprava kategorie");
        printf("\nEsc: Vraceni zpet");

        int klavesa = _getch();
        switch (klavesa)
        {
        case 27:
            {
            return;
            }
        case 'u':
            {
            edit_cat(kategorie, index, prvni);
            break;
            }
        case 'd':
            {
            del_cat(kategorie, index, prvni, pocet_cat);
            return;
            }
        }
        

        }
}
//funkce pro přejmenování kategorie
void edit_cat(char* kategorie[], int index, struct kontakt* prvni)
{
    char stary_nazev[50];
    strcpy_s(stary_nazev, kategorie[index]);

    system("cls");
    printf("Puvodni nazev kategorie: %s\n", stary_nazev);
    printf("Zadej novy nazev kategorie: ");

    char novy_nazev[50];
    fgets(novy_nazev, 50, stdin);
    novy_nazev[strcspn(novy_nazev, "\n")] = 0;

    free(kategorie[index]);
    kategorie[index] = (char*)malloc(strlen(novy_nazev) + 1);
    strcpy_s(kategorie[index], strlen(novy_nazev) + 1, novy_nazev);

    struct kontakt* aktualni = prvni;
    while (aktualni != NULL)
    {
        if (strcmp(aktualni->kategorie, stary_nazev) == 0)
        {
            strcpy_s(aktualni->kategorie, novy_nazev);
        }
        aktualni = aktualni->dalsi;
    }

    printf("\nKategorie byla úspěšně přejmenována!\n");
    return;
}

// Funkce na odstraneni kategorie
void del_cat(char* kategorie[], int index, struct kontakt* prvni, int* pocet_cat)
{
    struct kontakt* aktualni = prvni;

    while (aktualni != NULL)
    {
        if (strcmp(aktualni->kategorie, kategorie[index]) == 0)
        {
            aktualni->kategorie[0] = '\0';
        }

        aktualni = aktualni->dalsi;
    }

    free(kategorie[index]);

    for (int i = index; i < *pocet_cat - 1; i++)
    {
        kategorie[i] = kategorie[i + 1];
    }

    (*pocet_cat)--;
    kategorie[*pocet_cat] = NULL;
}