#include <stdio.h>
#include <stdlib.h>
#include <conio.h>

#include "funkce_kont.h"
#include "funkce_cat.h"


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

        printf("a: Pridani kontaktu\n");
        printf("h: Vyhledavani\n");
        printf("k: Seznam kategorii\n");
        printf("s: Serazeni kontaktu\n");
        printf("Enter: Vybrani kontaktu\n");
        printf("Esc: Ukonceni\n\n");
        //posouvání "vybrany" pomocí šipek funguje jako index 
    for(int i = 0; i < pocet; i++)
    {
        // Zjistíme, zda kategorie existuje a není prázdná
        int ma_kategorii = (zacatek->kategorie[0] != '\0' && zacatek->kategorie[0] != ' ');

        // Vypsání řádku podle toho, zda jde o vybraný kontakt
        if (i == vybrany)
        {
            if (ma_kategorii)
            {
                printf("%s |%s %s| [%s]  <--\n", zacatek->prezdivka, zacatek->jmeno, zacatek->prijmeni, zacatek->kategorie);
            }
            else
            {
                printf("%s |%s %s|  <--\n", zacatek->prezdivka, zacatek->jmeno, zacatek->prijmeni);
            }
        }
        else 
        {
            if (ma_kategorii)
            {
                printf("%s |%s %s| [%s]\n", zacatek->prezdivka, zacatek->jmeno, zacatek->prijmeni, zacatek->kategorie);
            }
            else
            {
                printf("%s |%s %s|\n", zacatek->prezdivka, zacatek->jmeno, zacatek->prijmeni);
            }
        }
    
        zacatek = zacatek->dalsi;
    }

        int klavesa = _getch();
        
        switch (klavesa)
        {
            case 'h':
            {
                vyhledej(*prvni);
                break;
            }
            case 's':
            {
                serad_kontakty(prvni);
                break;
            }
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

                serad_kontakty(prvni);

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
                serad_kontakty(prvni);
                break;
            }
            case 'k':
            {
                int index = show_cat(kategorie, pocet_cat);
                    
                if (index >= 0)
                {
                    cat_info(kategorie, index, *prvni);
                }
                break;
            }

            default:
                break;
        }
    }
}