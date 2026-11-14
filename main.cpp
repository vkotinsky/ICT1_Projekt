#include <iostream>
#include  <math.h>
#include <stdio.h>
#include "funkce.h"
#include "test_kontakty.h"

int main() {

    kontakt SeznamKontaktu[100];
    int pocetKontaktu = 0;

 
    nacti_testovaci_kontakty(SeznamKontaktu, &pocetKontaktu);

  
    load_kontakty(SeznamKontaktu, pocetKontaktu);

    return 0;
}