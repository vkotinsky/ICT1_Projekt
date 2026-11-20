#include <stdio.h>
#include <stdlib.h>
#include <conio.h>

#include "funkce.h"


void vyber_kontakt(struct kontakt** prvni)
{
    int pocet = 0;

    struct kontakt* zacatek = *prvni;

    //zjisteni poctu kontaktu
    while (zacatek)
    {
        pocet++;
        zacatek = zacatek->dalsi;
    }


    int vybrany = 0;


    while (true)
    {
        //vymazani terminalu
        system("cls");

        zacatek = *prvni;

        printf("a: Pridani kontaktu\nEnter: Vybrani kontaktu\nEsc: Ukonceni\n\n");
        //posouvání "vybrany" pomocí šipek funguje jako index 
        for(int i = 0; i < pocet; i++)
        {
            if (i == vybrany)
            {
                printf("\n%s, [%s %s] <--", zacatek->prezdivka, zacatek->jmeno, zacatek->prijmeni);
            }
            else 
            {
                printf("\n%s, [%s %s]", zacatek->prezdivka, zacatek->jmeno, zacatek->prijmeni);
            }
            zacatek = zacatek->dalsi;
        }





        int klavesa = _getch();
        
        switch (klavesa)
        {
            //sipky
            case 0:
            case 224:
            {
                klavesa = _getch();

                // sipka nahoru
                if (klavesa == 72 && vybrany > 0) {
                    vybrany--; 
                }
                // sipka dolu
                else if (klavesa == 80 && vybrany < pocet - 1) {   
                    vybrany++;
                }
                break;
            }
            // Enter
            case 13:
            {
                struct kontakt* uk_vybrany = *prvni;
                for (int i = 0; i < vybrany; i++) {
                    uk_vybrany = uk_vybrany->dalsi;
                }

                show(uk_vybrany, prvni, &pocet);
                break;
            }
            //Esc
            case 27:
                return;
            //a
            case 97:
            {  
                onadd(prvni, &pocet);
                break;
            }

            default:
                break;
        }
    }
}