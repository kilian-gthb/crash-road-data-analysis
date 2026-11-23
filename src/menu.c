#include <stdio.h>

#include "YEAR_DATA.h"
#include "AGE_DATA.h"
#include "CRASH_DATA.h"
#include "display.h"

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

void AGEDATAmenu(AgeNode* head){
    int step = selectStep();
    if (step <= 0) {
        printf(" Fin du programme.\n");
        return;
    }

    // All filters enabled by default
    Filter filter = {.showMen = 1, .showWomen = 1, .showPedestrians = 1, .showPassengers = 1, .showDrivers = 1, .step = step};

    while(1){
        displayHeader();
        displayAgePyramid(head, filter);

        printf("\n Modifier les filtres :\n");
        printf("  1. Hommes       [%s]\n", filter.showMen ? "ON" : "OFF");
        printf("  2. Femmes       [%s]\n", filter.showWomen ? "ON" : "OFF");
        printf("  3. Conducteurs  [%s]\n", filter.showDrivers ? "ON" : "OFF");
        printf("  4. Passagers    [%s]\n", filter.showPassengers ? "ON" : "OFF");
        printf("  5. Piétons      [%s]\n", filter.showPedestrians ? "ON" : "OFF");
        printf("  6. Changer le pas (actuel : %d)\n", filter.step);
        printf("  0. Quitter\n");

        int choice = selectFilter();
        if(choice <= 0){
            printf(" Fin du programme.\n");
            break;
        }
        else if(choice == 1){
            filter.showMen = !filter.showMen;
        } 
        else if(choice == 2){
            filter.showWomen = !filter.showWomen;
        } 
        else if(choice == 3){
            filter.showDrivers = !filter.showDrivers;
        } 
        else if(choice == 4){
            filter.showPassengers = !filter.showPassengers;
        } 
        else if(choice == 5){
            filter.showPedestrians = !filter.showPedestrians;
        } 
        else if(choice == 6){
            int newStep = selectStep();
            if (newStep <= 0) {
                printf(" Fin du programme.\n");
                break;
            }
            filter.step = newStep;
        }
    }
}

void CRASHDATAmenu(Crash* root){
    while(1){
        unsigned long crashID = selectCrashID();
        if (crashID <= 0) {
            printf(" Fin du programme.\n");
            break;
        }
        Crash* found = searchCrash(root, crashID);
        displayCrash(found);
    }
}
