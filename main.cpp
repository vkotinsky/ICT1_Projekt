#include <iostream>
#include "funkce_kont.h"
#include "vybirani.h"


int main() {
    //Ukazatel na první kontakt (nikdy nemazat)
    struct kontakt* prvni = NULL;
    char* kategorie[MAX] = {(char*)"Pratele", (char*)"Rodina"};
    int pocet_cat = 2;

    //Vytvoření 5 kontaktů kvuli testování
    char prezdivka[DELKAJMENA] = "Test";
    char prezdivka1[DELKAJMENA] = "Test1";
    char prezdivka2[DELKAJMENA] = "Test2";
    char prezdivka3[DELKAJMENA] = "Test3";
    char prezdivka4[DELKAJMENA] = "Test4";
    char jmeno[DELKAJMENA] = "Jan";
    char prijmeni[DELKAJMENA] = "Novak";
    char telefon[DELKAJMENA] = "123456789";
    char email[50] = "jan@novak.cz";

    
    add(prezdivka, jmeno, prijmeni, telefon, email, &prvni);
    add(prezdivka1, jmeno, prijmeni, telefon, email, &prvni);
    add(prezdivka2, jmeno, prijmeni, telefon, email, &prvni);
    add(prezdivka3, jmeno, prijmeni, telefon, email, &prvni);
    add(prezdivka4, jmeno, prijmeni, telefon, email, &prvni);





    vyber_kontakt(&prvni, kategorie, &pocet_cat);



    return 0;
}

