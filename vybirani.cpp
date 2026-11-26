#include <stdio.h>
#include <stdlib.h>
#include <conio.h>

#include "funkce.h"


void vyber_kontakt(struct kontakt** prvni, char* kategorie[], int* pocet_cat)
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

        printf("a: Pridani kontaktu\nk: Seznam kategorii\nEnter: Vybrani kontaktu\nEsc: Ukonceni\n\n");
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
                if (pocet == 0)
                    {
                        break;
                    }
                zacatek = *prvni;
                for (int i = 0; i < vybrany; i++) 
                {
                    zacatek = zacatek->dalsi;
                }
                show(zacatek, prvni, &pocet, kategorie, pocet_cat);
                if (vybrany >= pocet && vybrany > 0)
                {   
                    vybrany = pocet - 1;
                }
                break;
            }
            //Esc
            case 27:
                return;
            //a
            case 'a':
            {  
                onadd(prvni, &pocet);
                break;
            }
            case 'k':
            {
                int klavesa = show_cat(kategorie, pocet_cat);
                    switch (klavesa)
                    {
                         case 'a':
                        {
                            add_cat(kategorie, pocet_cat);
                            show_cat(kategorie, pocet_cat);
                            break;
                        }
                    }
                break;
            }

            default:
                break;
        }
    }
}