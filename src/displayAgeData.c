#include <stdio.h>

#include "AGE_DATA.h"

void displayLineSingle(float percentage, Filter filter, int* i, int nbVictims){
    if(percentage < 0.0 || percentage > 100.0) return;
    
    int halves = (int)((percentage / 100.0f) * (HASHTAG_MAX * 2));
    if(nbVictims > 0 && halves == 0) halves = 1;

    int fullBlocks = halves / 2;
    int halfBlock  = halves % 2;

    printf("%3d - %3d (%6d - %5.2f%%)|   ", *i, *i + filter.step - 1, nbVictims, percentage);
    for(int j = 0; j < fullBlocks; j++){
        printf("█");
    }
    if(halfBlock){
        printf("▌");
    }
    printf("\n");
    *i += filter.step;
}

void displayLineBoth(float pctM, float pctW, Filter filter, int* i, int nbVictimsM, int nbVictimsW){
    if(pctM < 0.0 || pctM > 100.0 || pctW < 0.0 || pctW > 100.0) return;

    // halves bars for men
    int halvesM = (int)((pctM / 100.0f) * (HASHTAG_MAX * 2));
    if(nbVictimsM > 0 && halvesM == 0) halvesM = 1;
    int fullM = halvesM / 2;
    int halfM = halvesM % 2;

    // halves bars for women
    int halvesW = (int)((pctW / 100.0f) * (HASHTAG_MAX * 2));
    if(nbVictimsW > 0 && halvesW == 0) halvesW = 1;
    int fullW = halvesW / 2;
    int halfW = halvesW % 2;

    // Men Age pyramid
    for(int j = 0; j < HASHTAG_MAX - fullM - halfM; j++){
        printf(" ");
    }
    if(halfM){
        printf("▐");
    }
    for(int k = 0; k < fullM; k++){
        printf("█");
    }

    printf(" |(%6d - %5.2f%%) %3d - %3d (%6d - %5.2f%%)| ", nbVictimsM, pctM, *i, *i + filter.step - 1, nbVictimsW, pctW);

    // Women Age pyramid
    for(int j = 0; j < fullW; j++){
        printf("█");
    }
    if(halfW){
        printf("▌");
    }
    printf("\n");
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
       

        float percentageMen = ( (float)sumMen / bigTotal ) * 100;
        float percentageWomen = ( (float)sumWomen / bigTotal ) * 100;

        if(both){
            displayLineBoth(percentageMen, percentageWomen, filter, &step, sumMen, sumWomen);
        } else {
            displayLineSingle(percentageMen + percentageWomen, filter, &step, sumMen + sumWomen);
        }
       
    }
}