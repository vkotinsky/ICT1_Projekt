#include <iostream>
#include  <math.h>
#include <stdio.h>
#include "funkce.h"


int main() {
    struct kontakt* prvni = NULL;

    char prezdivka[DELKAJMENA] = "Test";
    char jmeno[DELKAJMENA] = "Jan";
    char prijmeni[DELKAJMENA] = "Novak";
    int telefon = 123456789;
    char email[DELKAJMENA] = "jan@novak.cz";

    
    add(prezdivka, jmeno, prijmeni, telefon, email, &prvni);
    add(prezdivka, jmeno, prijmeni, telefon, email, &prvni);
    add(prezdivka, jmeno, prijmeni, telefon, email, &prvni);
    add(prezdivka, jmeno, prijmeni, telefon, email, &prvni);
    add(prezdivka, jmeno, prijmeni, telefon, email, &prvni);

    show(prvni);

    return 0;
}