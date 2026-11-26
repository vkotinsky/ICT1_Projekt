#pragma once

#define DELKAJMENA 30
#define MAX 15


struct kontakt
{
    char prezdivka[DELKAJMENA];
    char jmeno[DELKAJMENA];
    char prijmeni[DELKAJMENA];
    char telefon[DELKAJMENA];
    char email[50];
    char kategorie[50];
    struct kontakt* dalsi;
};



void add(char* prezdivka, char* jmeno, char* prijmeni, char* telefon, char* email, struct kontakt** uk_prvni);
void del (struct kontakt* vy_kontakt, struct kontakt** prvni, int* pocet);
void show (struct kontakt* vy_kontakt, struct kontakt** prvni, int* pocet, char* kategorie[], int* pocet_cat);
void onadd(struct kontakt** prvni, int* pocet);
void edit(struct kontakt* vy_kontakt);
int show_cat(char* kategorie[], int* pocet_cat);
void add_cat(char* kategorie[], int* pocet_cat);
void cat_info(char* kategorie[], int index, struct kontakt* prvni);
