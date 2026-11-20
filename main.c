#include <stdio.h>
#include <stdlib.h>

#include "YEAR_DATA.h"
#include "AGE_DATA.h"
#include "mode.h"
#include "display.h"


int main(int argc, char** argv){

    if(argc != 3) {
        printf(" Pas assez d'arguments\n");  
        return 1;
    }

    Mode mode = getMode(argv[1]);

    switch(mode){
        
        case YEAR_DATA: {
            CLEAR_SCREEN();
            displayHeader();
            YearStats* stats = FillYearStats(argv[2]);
            if(stats == NULL){
                printf(" Erreur : impossible d'ouvrir le fichier %s\n", argv[2]);
                return 1;
            }

            YEARDATAmenu(stats);
            free(stats);
            break;
        }
        
        case AGE_DATA: {
            CLEAR_SCREEN();
            displayHeader();
            AgeNode* head = fillAgeData(argv[2]);
            if(head == NULL){
                printf(" Erreur : impossible d'ouvrir le fichier %s\n", argv[2]);
                return 1;
            }

            AGEDATAmenu(head);
            freeAgeList(head);
            break;
        
        }

        case CRASH_DATA: {
            break;

        }

        default: {
            printf(" Mode invalide\n");
            return 1;
        }
    }

    return 0;
}