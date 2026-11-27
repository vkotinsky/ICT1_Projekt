#include <iostream>
#include "funkce_kont.h"
#include "vybirani.h"
#include "naplneni_kontaktu.h"

int main() {
    //Ukazatel na první kontakt (nikdy nemazat)
    struct kontakt* prvni = NULL;
    char* kategorie[MAX] = {(char*)"Oblibene", (char*)"Rodina", (char*)"Prace", (char*)"Skola"};
    int pocet_cat = 4;

    naplneni(&prvni);
    vyber_kontakt(&prvni, kategorie, &pocet_cat);

    return 0;
}

