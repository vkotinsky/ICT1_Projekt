#pragma once

#define DELKAJMENA 30


struct kontakt
{
    char prezdivka[DELKAJMENA];
    char jmeno[DELKAJMENA];
    char prijmeni[DELKAJMENA];
    int telefon;
    char email[50];
    struct kontakt* dalsi;
};



void add(char* prezdivka, char* jmeno, char* prijmeni, int telefon, char* email, struct kontakt** uk_prvni);
void del (struct kontakt* vy_kontakt, struct kontakt** prvni, int* pocet);
void show (struct kontakt* vy_kontakt, struct kontakt** prvni, int* pocet);
void onadd(struct kontakt** prvni, int* pocet);
void edit (struct kontakt* vy_kontakt);