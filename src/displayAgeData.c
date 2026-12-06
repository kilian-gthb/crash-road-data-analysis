#include <stdio.h>

#include "AGE_DATA.h"  
#include "display.h"  

void displayLineSingle(float percentage, Filter filter, int* i, int nbVictims){
    if(percentage < 0.0 || percentage > 100.0) return;
    
    int bars = (int)((percentage / (filter.step * 4.5f)) * (HASHTAG_MAX * 2));
    if(bars  > (HASHTAG_MAX * 2)) bars = HASHTAG_MAX * 2;
    if(nbVictims > 0 && bars == 0) bars = 1;

    printf("%3d - %3d (%6d - %5.2f%%)|   ", *i, *i + filter.step - 1, nbVictims, percentage);
    
    if(filter.showMen) printf(BLUE);
    else if(filter.showWomen) printf(MAGENTA);

    for(int j = 0; j < bars; j++){
        printf("█");
    }
    
    printf(RESET"\n");
    *i += filter.step;
}

void displayLineBoth(float pctM, float pctW, Filter filter, int* i, int nbVictimsM, int nbVictimsW){
    if(pctM < 0.0 || pctM > 100.0 || pctW < 0.0 || pctW > 100.0) return;

    // bars for men
    int barsM = (int)((pctM / (filter.step * 2.5f)) * HASHTAG_MAX);
    if(barsM > HASHTAG_MAX) barsM = HASHTAG_MAX;
    if(nbVictimsM > 0 && barsM == 0) barsM = 1;

    // bars for women
    int barsW = (int)((pctW / (filter.step * 2.5f)) * HASHTAG_MAX);
    if(barsW > HASHTAG_MAX) barsW = HASHTAG_MAX;
    if(nbVictimsW > 0 && barsW == 0) barsW = 1;

    // Men Age pyramid
    for(int j = 0; j < HASHTAG_MAX - barsM; j++){
        printf(" ");
    }
    printf(BLUE);
    for(int k = 0; k < barsM; k++){
        printf("█");
    }

    printf(RESET" |(%6d - %5.2f%%) %3d - %3d (%6d - %5.2f%%)| "MAGENTA, nbVictimsM, pctM, *i, *i + filter.step - 1, nbVictimsW, pctW);

    // Women Age pyramid
    for(int j = 0; j < barsW; j++){
        printf("█");
    }
    
    printf(RESET"\n");
    *i += filter.step;
}



void displayAgePyramid(AgeNode* head, Filter filter){
    if(head == NULL) return;

    int bigTotal = getFilteredCount(head, filter);
    if(bigTotal == 0){
        printf("\n Aucune donnée ne correspond aux filtres sélectionnés.\n");
        return;
    }

    AgeNode* current = head->next;
    int step = 0;
    int both = filter.showMen && filter.showWomen;
    if(both){
        printf("%*sHommes%*sFemmes\n\n", HASHTAG_MAX - 5, "", 47, "");
    } else {
        if(filter.showMen){
            printf(" Hommes\n\n");
        } else {
            printf(" Femmes\n\n");
        }
    }

    while(current != NULL){
        int rangeEnd = step + filter.step - 1;
        int sumMen = 0, sumWomen = 0; 
        while(current != NULL && current->age <= rangeEnd){
            if(filter.showMen) sumMen += getGenderCount(current->men, filter);
            if(filter.showWomen) sumWomen += getGenderCount(current->women, filter);
            current = current->next;
        }

        float percentageMen = ( (float)sumMen / bigTotal ) * 100.0f;
        float percentageWomen = ( (float)sumWomen / bigTotal ) * 100.0f;

        if(both){
            displayLineBoth(percentageMen, percentageWomen, filter, &step, sumMen, sumWomen);
        } else {
            displayLineSingle(percentageMen + percentageWomen, filter, &step, sumMen + sumWomen);
        }
    }
}

void displayFilterChoice(Filter filter){
    printf("\n Modifier les filtres :\n");
    printf("  1. Hommes       [%s]\n", filter.showMen ? "ON" : "OFF");
    printf("  2. Femmes       [%s]\n", filter.showWomen ? "ON" : "OFF");
    printf("  3. Conducteurs  [%s]\n", filter.showDrivers ? "ON" : "OFF");
    printf("  4. Passagers    [%s]\n", filter.showPassengers ? "ON" : "OFF");
    printf("  5. Piétons      [%s]\n", filter.showPedestrians ? "ON" : "OFF");
    printf("  6. Changer le pas (actuel : %d)\n", filter.step);
    printf("  0. Quitter\n");
}