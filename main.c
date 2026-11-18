#include <stdio.h>
#include <stdlib.h>

#include "YEAR_DATA.h"

int main(int argc, char** argv){

    if(argc != 3) {
        printf(" Pas assez d'arguments\n");  
        return 1;
    }

    Mode mode = getMode(argv[1]);
    
    switch (mode)
    {
    case YEAR_DATA:
        YEARDATAmenu();
        YearStats* stats = FillYearStats(argv[2]);

        free(stats);
        break;
    
    case AGE_DATA:
        break;

    case CRASH_DATA:
        break;

    default:
        printf(" Mode invalide\n");
        return 1;
    }

    return 0;
}