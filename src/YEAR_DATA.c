#include <stdio.h>
#include <stdlib.h>

#include "YEAR_DATA.h"

YearStats* InitializeYearStats(){

    YearStats* stats = calloc(SIZE, sizeof(YearStats));
    if(stats == NULL) return NULL;

    for(int i = 0; i < SIZE; i++){
        stats[i].year = 2005 + i;
    }

    return stats;
}

int max(int collisionID, int currentID){
    if(currentID > collisionID) return currentID;
    return collisionID;
}

YearStats* FillYearStats(char* file){
    if(file == NULL) return NULL;
    FILE* f = fopen(file, "r");
    if(f == NULL) return NULL;

    YearStats* stats = InitializeYearStats();
    if(stats == NULL) return NULL;

    // To finish

    fclose(f);

    return stats;
}