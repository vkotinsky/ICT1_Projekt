#include <iostream>
#include "funkce_kont.h"
#include "vybirani.h"
#include "naplneni_kontaktu.h"

int main() {
    struct kontakt* prvni = NULL;
    char* kategorie[MAX];
    int pocet_cat = 0;

    naplneni(&prvni, kategorie, &pocet_cat);
    vyber_kontakt(&prvni, kategorie, &pocet_cat);

    uvolni_pamet(&prvni, kategorie, &pocet_cat);

    return 0;
}

