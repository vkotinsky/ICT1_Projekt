#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "funkce.h"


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


void show (struct kontakt* prvni)
{
    struct kontakt* aktKontakt = prvni;

    while (aktKontakt)
    {
        printf("%s\n", aktKontakt->prezdivka);
        aktKontakt = aktKontakt->dalsi;
    }
}


void del (char* prezdivka, struct kontakt** prvni)
{
    struct kontakt* aktKontakt = *prvni;
    struct kontakt* pomocna = NULL;


    while (aktKontakt)
    {

        if (strcmp(aktKontakt->prezdivka, prezdivka) == 0)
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
            return;
        }

        pomocna = aktKontakt;
        aktKontakt = aktKontakt->dalsi;
    }
}