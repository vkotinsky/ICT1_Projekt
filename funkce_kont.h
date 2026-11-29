#pragma once

#include "funkce_cat.h"

#define DELKAJMENA 30
#define MAX 15





void add(const char* jmeno, const char* prijmeni, const char* druhe_jmeno, const char* telefon, const char* email, struct kontakt** prvni);
void del (struct kontakt* vy_kontakt, struct kontakt** prvni, int* pocet);
void show (struct kontakt* vy_kontakt, struct kontakt** prvni, int* pocet, char* kategorie[], int* pocet_cat);
void onadd(struct kontakt** prvni, int* pocet);
void edit(struct kontakt* vy_kontakt);
void vyhledej(struct kontakt* prvni);
void serad_kontakty(struct kontakt** prvni);