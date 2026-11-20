#include <stdio.h>

#include "YEAR_DATA.h"

void YEARDATAmenu(YearStats* stats){
    int choice;

    while(1){
        choice = selectYear();

        if(choice == 0){
            printf(" Fin du programme.\n");
            break;
        }

        printf(" Année choisie : %d\n", choice);
        displayStat(stats, choice - FIRST_YEAR);
    }
    
}

void AGEDATAmenu(){

}

void CRASHDATAmenu(){

}
