
#include <stdlib.h>
#include <string.h>
#include "funkce_kont.h"
#include "funkce_cat.h"



void naplneni(struct kontakt** prvni, char* kategorie[], int* pocet_cat)
{
    add("Honza", "Jan", "Novak", "643 675 754", "jannovak@gmail.com", prvni);
    add("Dan", "Daniel", "Tomes", "643 643 789", "dantomes@gmail.com", prvni);
    add("Kuba", "Jakub", "Svoboda", "721 554 889", "jakub.svoboda@seznam.cz", prvni);
    add("Pepa", "Josef", "Dvorak", "602 111 222", "josef.dvorak@gmail.com", prvni);
    add("Katka", "Katerina", "Cerna", "732 445 667", "katka.cerna@centrum.cz", prvni);
    add("Barca", "Barbora", "Kucerova", "605 987 321", "barbora.kucerova@gmail.com", prvni);
    add("Tonda", "Antonin", "Prochazka", "777 888 999", "antonin.prochazka@email.cz", prvni);
    add("Misa", "Michal", "Vesely", "604 123 789", "michal.vesely@gmail.com", prvni);
    add("Adel", "Adela", "Kralova", "723 456 789", "adela.kralova@seznam.cz", prvni);
    add("Matej", "Matej", "Marek", "608 333 444", "matej.marek@gmail.com", prvni);
    add("Lucka", "Lucie", "Pospisilova", "739 112 233", "lucie.pospisilova@centrum.cz", prvni);
    add("Tom", "Tomas", "Hajek", "606 555 666", "tomas.hajek@gmail.com", prvni);
    add("Veru", "Veronika", "Jelinekova", "725 667 788", "veronika.jelinekova@seznam.cz", prvni);
    add("David", "David", "Kolar", "603 444 555", "david.kolar@gmail.com", prvni);
    add("Nikca", "Nikola", "Nedomova", "731 222 333", "nikola.nedomova@email.cz", prvni);

    *pocet_cat = 4;
    kategorie[0] = (char*)malloc(9); strcpy_s(kategorie[0], 9, "Oblibene");
    kategorie[1] = (char*)malloc(7); strcpy_s(kategorie[1], 7, "Rodina");
    kategorie[2] = (char*)malloc(6); strcpy_s(kategorie[2], 6, "Prace");
    kategorie[3] = (char*)malloc(6); strcpy_s(kategorie[3], 6, "Skola");
}

// Funkce na uvolneni pameti
void uvolni_pamet(struct kontakt** prvni, char* kategorie[], int* pocet_cat)
{
    struct kontakt* aktualni = *prvni;
    struct kontakt* dalsi = NULL;

    while (aktualni != NULL)
    {
        dalsi = aktualni->dalsi; 
        free(aktualni);          
        aktualni = dalsi;        
    }

    for (int i = 0; i < *pocet_cat; i++)
    {
        if (kategorie[i] != NULL)
        {
            free(kategorie[i]);
            kategorie[i] = NULL;
        }
    }
    *pocet_cat = 0;
}