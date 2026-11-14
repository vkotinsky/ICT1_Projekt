#pragma once
#include <cstring>
#include "funkce.h"



//AI slop, na vytvoreni 10 kontaktu 





inline void nacti_testovaci_kontakty(kontakt seznam[], int *delka) {
    strcpy(seznam[0].jmeno, "Jan Novak");
    strcpy(seznam[1].jmeno, "Petr Svoboda");
    strcpy(seznam[2].jmeno, "Jana Dvorakova");
    strcpy(seznam[3].jmeno, "Eva Cerna");
    strcpy(seznam[4].jmeno, "Tomas Prochazka");
    strcpy(seznam[5].jmeno, "Katerina Vesela");
    strcpy(seznam[6].jmeno, "Pavel Kriz");
    strcpy(seznam[7].jmeno, "Lucie Maly");
    strcpy(seznam[8].jmeno, "Martin Koneny");
    strcpy(seznam[9].jmeno, "Hana Ruzickova");

    *delka = 10; 
}