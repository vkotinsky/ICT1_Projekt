#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "funkce.h"
#include <conio.h>

//Funkce na pridani kontaktu
void add(char* prezdivka, char* jmeno, char* prijmeni, int telefon, char* email, struct kontakt** uk_prvni)
{
    struct kontakt* novyKontakt;
    struct kontakt* aktKontakt;

    novyKontakt = (struct kontakt*) malloc(sizeof(struct kontakt));

    strcpy(novyKontakt->prezdivka, prezdivka);
    strcpy(novyKontakt->jmeno, jmeno);
    strcpy(novyKontakt->prijmeni, prijmeni);
    strcpy(novyKontakt->email, email);
    novyKontakt->telefon = telefon;
    novyKontakt->dalsi = NULL;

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
    int telefon;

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

    printf("Zadejte telefon:");
    scanf("%d", &telefon);
    while (getchar() != '\n');

    add(prezdivka, jmeno, prijmeni, telefon, email, prvni);

    (*pocet)++;
}

//Funkce na vypsani vsech informaci o kontaktu
void show (struct kontakt* vy_kontakt, struct kontakt** prvni, int* pocet)
{
    while (true)
    {
        system("cls");

        printf("Informace o zvolenem kontaktu:\n\n\n");
        printf("Prezdivka: %s\n", vy_kontakt->prezdivka);
        printf("Jmeno: %s\n", vy_kontakt->jmeno);
        printf("Prijmeni: %s\n", vy_kontakt->prijmeni);
        printf("Telefon: %d\n", vy_kontakt->telefon);
        printf("Email: %s\n", vy_kontakt->email);
        printf("\n\nd: Smazani Kontaktu");
        printf("\ne: Uprava Kontaktu");
        printf("\nb: Vraceni zpet");

        int klavesa = _getch();    
        switch (klavesa)
        {
            //Zmacknuti b = vraceni do funkce vybirani
            case 98:
                return;
            //delete
            case 100:
            {
                del(vy_kontakt, prvni, pocet);
                return;
            }
            //u 
            case 101:
            {
                edit(vy_kontakt);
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

    
    printf("Zadejte novy telefon (puvodni: %d): ", vy_kontakt->telefon);
    fgets(temp, 50, stdin);
    temp[strcspn(temp, "\n")] = 0;
    if (strlen(temp) > 0) {
        
        int nove_cislo;
        if (sscanf(temp, "%d", &nove_cislo) == 1) {
            vy_kontakt->telefon = nove_cislo;
        }
    }
}
