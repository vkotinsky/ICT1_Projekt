#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "funkce_kont.h"
#include "funkce_cat.h"
#include <conio.h>

//Funkce na pridani kontaktu
void add(const char* prezdivka, const char* jmeno, const char* prijmeni, const char* telefon, const char* email, struct kontakt** uk_prvni)
{
    struct kontakt* novyKontakt;
    struct kontakt* aktKontakt;

    novyKontakt = (struct kontakt*) malloc(sizeof(struct kontakt));

    strcpy(novyKontakt->prezdivka, prezdivka);
    strcpy(novyKontakt->jmeno, jmeno);
    strcpy(novyKontakt->prijmeni, prijmeni);
    strcpy(novyKontakt->email, email);
    strcpy(novyKontakt->telefon, telefon);
    novyKontakt->dalsi = NULL;
    strcpy(novyKontakt->kategorie, "");

    if (*uk_prvni == NULL)
    {
        *uk_prvni = novyKontakt;
        return;
    }

    aktKontakt = *uk_prvni;

    while (aktKontakt->dalsi != NULL)
    {
        aktKontakt = aktKontakt->dalsi;
    }   

    aktKontakt->dalsi = novyKontakt;
    novyKontakt->dalsi = NULL;
}

//Funkce na odstraneni kontaktu
void del (struct kontakt* vy_kontakt, struct kontakt** prvni, int* pocet)
{
    struct kontakt* aktKontakt = *prvni;
    struct kontakt* pomocna = NULL;


    while (aktKontakt)
    {
        if (aktKontakt == vy_kontakt)
        {
            if (pomocna == NULL)
            {
                *prvni = aktKontakt->dalsi;
            }
            else
            {
                pomocna->dalsi = aktKontakt->dalsi;
            }
            free(aktKontakt);
            (*pocet)--;
            return;
        }

        pomocna = aktKontakt;
        aktKontakt = aktKontakt->dalsi;
    }
}

//Funkce na napsani parametru noveho kontaktu a pridani jej
void onadd(struct kontakt** prvni, int* pocet)
{
    char prezdivka[DELKAJMENA];
    char jmeno[DELKAJMENA];
    char prijmeni[DELKAJMENA];
    char email[50];
    char telefon[DELKAJMENA];

    printf("\n\n\nZadejte prezdivku: ");
    fgets(prezdivka, DELKAJMENA, stdin);
    prezdivka[strcspn(prezdivka, "\n")] = 0; 

    printf("Zadejte jmeno: ");
    fgets(jmeno, DELKAJMENA, stdin);
    jmeno[strcspn(jmeno, "\n")] = 0;

    printf("Zadejte prijmeni: ");
    fgets(prijmeni, DELKAJMENA, stdin);
    prijmeni[strcspn(prijmeni, "\n")] = 0;

    printf("Zadejte email: ");
    fgets(email, 50, stdin);
    email[strcspn(email, "\n")] = 0;

    printf("Zadejte telefon: ");
    fgets(telefon, 20, stdin);
    telefon[strcspn(telefon, "\n")] = 0;

    add(prezdivka, jmeno, prijmeni, telefon, email, prvni);

    (*pocet)++;
}

//Funkce na vypsani vsech informaci o kontaktu
void show (struct kontakt* vy_kontakt, struct kontakt** prvni, int* pocet, char* kategorie[], int* pocet_cat)
{
    while (true)
    {
        system("cls");

        printf("Informace o zvolenem kontaktu:\n\n\n");
        printf("Prezdivka: %s\n", vy_kontakt->prezdivka);
        printf("Jmeno: %s\n", vy_kontakt->jmeno);
        printf("Prijmeni: %s\n", vy_kontakt->prijmeni);
        printf("Telefon: %s\n", vy_kontakt->telefon);
        printf("Email: %s\n", vy_kontakt->email);
        if (vy_kontakt->kategorie[0] != '\0')
            {
                printf("Kategorie: %s\n", vy_kontakt->kategorie);
            }
        printf("\n\nd: Smazani Kontaktu");
        printf("\ne: Uprava Kontaktu");
        printf("\nk: Zvoleni kategorie");
        printf("\nEsc: Vraceni zpet");

        int klavesa = _getch();    
        switch (klavesa)
        {
            //Zmacknuti b = vraceni do funkce vybirani
            case 27:
                return;
            //d = smazani kontaktu
            case 'd':
            {
                del(vy_kontakt, prvni, pocet);
                return;
            }
            //u = uprava kontaktu
            case 'e':
            {
                edit(vy_kontakt);
                break;

            }
			//h = vyhledavani kontaktu podle prijmeni
            case 'h':
            {
                vyhledej(*prvni);
                break;
            }
            //k = Zarazeni do kategorie
            case 'k':
            {
                int index = show_cat(kategorie, pocet_cat);\
                if (index == -1)
                {
                    strcpy(vy_kontakt->kategorie, "");
                }
                
                else if (index >= 0)
                {
                    strcpy(vy_kontakt->kategorie, kategorie[index]);
                }
                break;
            }
        }
    }   
}


//Funkce na upravu kontaktu
void edit(struct kontakt* vy_kontakt)
{
    char temp[50]; 

    system("cls");
    printf("Uprava kontaktu (stisknutim Enteru ponechate puvodni hodnotu)\n\n");

    
    printf("Zadejte novou prezdivku (puvodni: %s): ", vy_kontakt->prezdivka);
    fgets(temp, DELKAJMENA, stdin);
    temp[strcspn(temp, "\n")] = 0;
    if (strlen(temp) > 0) { 
        strcpy(vy_kontakt->prezdivka, temp);
    }

    
    printf("Zadejte nove jmeno (puvodni: %s): ", vy_kontakt->jmeno);
    fgets(temp, DELKAJMENA, stdin);
    temp[strcspn(temp, "\n")] = 0;
    if (strlen(temp) > 0) {
        strcpy(vy_kontakt->jmeno, temp);
    }

   
    printf("Zadejte nove prijmeni (puvodni: %s): ", vy_kontakt->prijmeni);
    fgets(temp, DELKAJMENA, stdin);
    temp[strcspn(temp, "\n")] = 0;
    if (strlen(temp) > 0) {
        strcpy(vy_kontakt->prijmeni, temp);
    }

    
    printf("Zadejte novy email (puvodni: %s): ", vy_kontakt->email);
    fgets(temp, 50, stdin);
    temp[strcspn(temp, "\n")] = 0;
    if (strlen(temp) > 0) {
        strcpy(vy_kontakt->email, temp);
    }

    
    printf("Zadejte novy telefon (puvodni: %s): ", vy_kontakt->telefon);
    fgets(temp, DELKAJMENA, stdin);
    temp[strcspn(temp, "\n")] = 0;
    if (strlen(temp) > 0) {
        strcpy(vy_kontakt->telefon, temp);
    }
}





//Filtrovani a vyhledavani
//uprava a odstranovani kategorii
//rozdeleni funkci do vice souboru
//pridani aspon 15 kontaktu s normalnim jmenem aspon 4 kategorie

//Funkce na vyhledani kontaktu podle prijmeni
void vyhledej(struct kontakt* prvni)
{
    char hledane[DELKAJMENA];
    struct kontakt* aktKontakt = prvni;
    int nalezeno = 0;

    if (prvni == NULL)
    {
        printf("\nSeznam kontaktu je prazdny.\n");
        _getch();
        return;
    }

    printf("\nZadejte prijmeni pro vyhledani: ");
    fgets(hledane, DELKAJMENA, stdin);
    hledane[strcspn(hledane, "\n")] = 0;

    system("cls");

    printf("Vysledky vyhledavani:\n\n");

    while (aktKontakt != NULL)
    {
        if (strcmp(aktKontakt->prijmeni, hledane) == 0)
        {
            printf("Prezdivka: %s\n", aktKontakt->prezdivka);
            printf("Jmeno: %s\n", aktKontakt->jmeno);
            printf("Prijmeni: %s\n", aktKontakt->prijmeni);
            printf("Telefon: %s\n", aktKontakt->telefon);
            printf("Email: %s\n", aktKontakt->email);

            if (aktKontakt->kategorie[0] != '\0')
            {
                printf("Kategorie: %s\n", aktKontakt->kategorie);
            }

            printf("\n-------------------------\n");

            nalezeno++;
        }

        aktKontakt = aktKontakt->dalsi;
    }

    if (nalezeno == 0)
    {
        printf("Kontakt nebyl nalezen.\n");
    }
    else
    {
        printf("Pocet nalezenych kontaktu: %d\n", nalezeno);
    }

    printf("\nStisknete Esc pro navrat.");
    _getch();
}
// Funkce na serazeni kontaktu podle prijmeni
void serad_kontakty(struct kontakt** prvni)
{
    struct kontakt* aktualni;
    struct kontakt* dalsi;
    struct kontakt* predchozi;
    struct kontakt* docasny;

    if (*prvni == NULL || (*prvni)->dalsi == NULL)
    {
        return;
    }

    int vymena;

    do
    {
        vymena = 0;
        aktualni = *prvni;
        predchozi = NULL;

        while (aktualni->dalsi != NULL)
        {
            dalsi = aktualni->dalsi;

            if (strcmp(aktualni->prijmeni, dalsi->prijmeni) > 0)
            {
                aktualni->dalsi = dalsi->dalsi;
                dalsi->dalsi = aktualni;

                if (predchozi == NULL)
                {
                    *prvni = dalsi;
                }
                else
                {
                    predchozi->dalsi = dalsi;
                }

                predchozi = dalsi;
                vymena = 1;
            }
            else
            {
                predchozi = aktualni;
                aktualni = aktualni->dalsi;
            }
        }

    } while (vymena);
}