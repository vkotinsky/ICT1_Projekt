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

int show_cat(char* kategorie[], int* pocet_cat);
void add_cat(char* kategorie[], int* pocet_cat);
void cat_info(char* kategorie[], int index, struct kontakt* prvni, int* pocet_cat);
void edit_cat(char* kategorie[], int index, struct kontakt* prvni);
void del_cat(char* kategorie[], int index, struct kontakt* prvni, int* pocet_cat);