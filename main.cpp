#include <iostream>
#include  <math.h>
#include <stdio.h>
#include "funkce.h"
#include "vybirani.h"


int main() {
    //Ukazatel na první kontakt (nikdy nemazat)
    struct kontakt* prvni = NULL;

    //Vytvoření 5 kontaktů kvuli testování
    char prezdivka[DELKAJMENA] = "Test";
    char prezdivka1[DELKAJMENA] = "Test1";
    char prezdivka2[DELKAJMENA] = "Test2";
    char prezdivka3[DELKAJMENA] = "Test3";
    char prezdivka4[DELKAJMENA] = "Test4";
    char jmeno[DELKAJMENA] = "Jan";
    char prijmeni[DELKAJMENA] = "Novak";
    int telefon = 123456789;
    char email[50] = "jan@novak.cz";

    
    add(prezdivka, jmeno, prijmeni, telefon, email, &prvni);
    add(prezdivka1, jmeno, prijmeni, telefon, email, &prvni);
    add(prezdivka2, jmeno, prijmeni, telefon, email, &prvni);
    add(prezdivka3, jmeno, prijmeni, telefon, email, &prvni);
    add(prezdivka4, jmeno, prijmeni, telefon, email, &prvni);





    struct kontakt* vybrany = vyber_kontakt(&prvni);



    
    //Test jestli vybrání funguje
    printf("\n\n\n\nVybrany kontakt je %s", vybrany->prezdivka);


    return 0;
}

