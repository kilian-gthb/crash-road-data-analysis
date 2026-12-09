#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

#include "YEAR_DATA.h"
#include "constant.h"
#include "utils.h"

YearStats* InitializeYearStats(){

    YearStats* stats = calloc(SIZE, sizeof(YearStats));
    if(stats == NULL) return NULL;

    for(int i = 0; i < SIZE; i++){
        stats[i].year = FIRST_YEAR + i;
    }

    return stats;
}

YearStats* FillYearStats(char* filename){
    if(filename == NULL) return NULL;

    FILE* f = fopen(filename, "r");
    if(f == NULL){
        fprintf(stderr, " Erreur d'ouverture du fichier '%s' : %s\n", filename, strerror(errno));
        return NULL;
    }

    YearStats* stats = InitializeYearStats();
    if(stats == NULL){
        fclose(f);
        return NULL;
    } 

    
    char line[MAX_LINE_SIZE];
    // Skip the header line 
    if(fgets(line, sizeof(line),f) == NULL){
        free(stats);
        fclose(f);
        return NULL;
    }

    // Process the file line by line
    while(fgets(line, sizeof(line), f) != NULL){
        int fields[NB_COLS] = {0};
        char* ptr = line;
        int col = 0;

        while(ptr != NULL && col <= COL_SEVERITY){
            char* next = strchr(ptr, ';');
            if (next != NULL) *next = '\0';

            fields[col] = atoi(ptr);
            if(next != NULL) ptr = next + 1;
            else ptr = NULL;
            col++;
        }

        if(fields[COL_YEAR] < FIRST_YEAR || fields[COL_YEAR] > LAST_YEAR) continue;
        int index = fields[COL_YEAR] - FIRST_YEAR;

        stats[index].totalAccidents = max(fields[COL_COLLISION_ID], stats[index].totalAccidents);
        
        // Increment the counter matching the severity code 
        switch (fields[COL_SEVERITY]) {
            case UNINJURED : stats[index].uninjured++; break;
            case KILLED : stats[index].killed++; break;
            case SERIOUSLYINJURED : stats[index].seriouslyInjured++; break;
            case SLIGHTLYINJURED : stats[index].slightlyInjured++; break;
            default: break;
        }
    }

    fclose(f);
    return stats;
}
