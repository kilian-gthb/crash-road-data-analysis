#include <stdlib.h>

#include "YEAR-DATA.h"
#include "constants.h"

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