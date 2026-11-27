#include <stdio.h>
#include <stdlib.h>

#include "YEAR_DATA.h"
#include "AGE_DATA.h"
#include "CRASH_DATA.h"
#include "mode.h"
#include "display.h"


int main(int argc, char** argv){

    if(argc != 3) {
        printf(" Usage : ./CrashTech <YEAR_DATA|AGE_DATA|CRASH_DATA> <fichier.csv>\n");  
        return 1;
    }

    Mode mode = getMode(argv[1]);

    displayHeader();
    
    switch(mode){
        
        case YEAR_DATA: {
            YearStats* stats = FillYearStats(argv[2]);
            if(stats == NULL){
                printf(" Erreur : impossible de charger les donnees depuis %s\n", argv[2]);
                return 1;
            }

            YEARDATAmenu(stats);
            free(stats);
            break;
        }
        
        case AGE_DATA: {
            AgeNode* head = fillAgeData(argv[2]);
            if(head == NULL){
                printf(" Erreur : impossible de charger les donnees depuis %s\n", argv[2]);
                return 1;
            }

            AGEDATAmenu(head);
            freeAgeList(head);
            break;
        
        }

        case CRASH_DATA: {
            Crash* root = fillCrashData(argv[2]);
            if(root == NULL){
                printf(" Erreur : impossible de charger les donnees depuis %s\n", argv[2]);
                return 1;
            }

            CRASHDATAmenu(root);
            freeCrashAVL(root);
            break;
        }

        default: {
            printf(" Mode invalide\n");
            return 1;
        }
    }

    return 0;
}