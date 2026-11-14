#include <stdio.h>
#include "funkce.h"

void test ()
{
    printf("Funguje");
}

void load_kontakty (kontakt seznam[], int delka)
{

    for (int i = 0; i < delka; i++)
    {
        printf("#%d %s\n", i, seznam[i].jmeno);
    }
}