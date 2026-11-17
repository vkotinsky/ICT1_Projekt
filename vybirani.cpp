#include <stdio.h>
#include <stdlib.h>
#include <conio.h>

#include "funkce.h"


struct kontakt* vyber_kontakt(struct kontakt** prvni)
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

        printf("a: Pridani kontaktu\nEnt: Vybrani kontaktu\nEsc: Ukonceni\n\n");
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
        
            case 13:
            {
                // Enter
                zacatek = *prvni;
                for (int i = 0; i < vybrany; i++) {
                    zacatek = zacatek->dalsi;
                }
                return zacatek;
            }

            //Esc
            case 27:
                return NULL;
            
            case 97:
            {
                
                onadd(prvni, &pocet);


            }

            default:
                break;
        }
            

        
       
    }
}