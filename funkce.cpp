#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "funkce.h"
#include <conio.h>

//Funkce na pridani kontaktu
void add(char* prezdivka, char* jmeno, char* prijmeni, char* telefon, char* email, struct kontakt** uk_prvni)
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



int show_cat(char* kategorie[], int* pocet_cat)
{

    int vybrany = 0;

     while (true)
    {
        //vymazani terminalu
        system("cls");
        printf("a: Pridani kategorie\nn: Zadna kategorie\nEnter: Vybrani kategorie\nEsc: Ukonceni\n\n");
        //posouvání "vybrany" pomocí šipek funguje jako index 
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

                // sipka nahoru
                if (klavesa == 72 && vybrany > 0) {
                    vybrany--; 
                }
                // sipka dolu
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

void add_cat(char* kategorie[], int* pocet_cat)
{
    char jmeno_cat[DELKAJMENA];

    if (*pocet_cat > MAX)
    {  
        printf("Max kategorii\n");
        return;
    }
    system("cls");
    printf("Zadejte jmeno nove kategorie\n");
    fgets(jmeno_cat, DELKAJMENA, stdin);
    jmeno_cat[strcspn(jmeno_cat, "\n")] = 0;

    kategorie[*pocet_cat] = (char*)malloc(strlen(jmeno_cat) + 1);
    strcpy(kategorie[*pocet_cat], jmeno_cat);  


    (*pocet_cat)++;

}



void cat_info(char* kategorie[], int index, struct kontakt* prvni)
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
                printf("%s (%s %s) \n", 
                       zacatek->prezdivka, zacatek->jmeno, zacatek->prijmeni);
                
            }
            zacatek = zacatek->dalsi;
        }

      

        printf("\n\nEsc: Vraceni zpet");
        
        int klavesa = _getch();
        if (klavesa == 27) // Esc
        {
            return;
        }
    }
}

//Filtrovani a vyhledavani
//uprava a odstranovani kategorii
//rozdeleni funkci do vice souboru
//pridani aspon 15 kontaktu s normalnim jmenem aspon 4 kategorie
