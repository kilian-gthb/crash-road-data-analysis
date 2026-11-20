#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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

    
    char str[2048];
    // Skip the header line 
    fgets(str, sizeof(str),f); 

    // Process the file line by line
    while(fgets(str, sizeof(str), f) != NULL){
        char * separators = ";\n";
        // Extract the first field of the line (year)
        char * strToken = strtok ( str, separators ); 

        // skip the line if the field is missing or the year of out range
        if(strToken == NULL || atoi(strToken) < FIRST_YEAR || atoi(strToken) > LAST_YEAR){
            continue;
        }

        int idx = atoi(strToken) - FIRST_YEAR;

        // Extract the second field (collision_ID)
        strToken = strtok ( NULL, separators );
        if(strToken == NULL){
            continue;
        }
        int collisionID = atoi(strToken);
         
        // Keep the highest collision_ID seen for this year (used as the accident count)
        stats[idx].totalAccidents = max(collisionID, stats[idx].totalAccidents);

        // Skip the next 4 field to land on the severity field
        for(int i = 0; i < 4; i++){
            strToken = strtok ( NULL, separators );
            if(strToken == NULL){
                break;
            }
        }
        if(strToken == NULL){
            continue;
        }
        
        // Increment the counter matching the severity code 
        switch (atoi(strToken)) {
            case 1 :
                stats[idx].uninjured++;
                break;
            case 2 :
                stats[idx].killed++;
                break;
            case 3 :
                stats[idx].seriouslyInjured++;
                break;
            case 4 :
                stats[idx].sightlyInjured++;
                break;
            default:
                break;
        }
    }

    fclose(f);
    return stats;
}

void displayStat(YearStats* tab, int indice){
    // To upgrade
    printf("\n Year : %d\n Number of accidents :%d;\n Number of deaths: %d;\n Number of seriously injured : %d;\n Number of slightly injured: %d;\n Number of uninjured : %d;\n",
    tab[indice].year,
    tab[indice].totalAccidents,
    tab[indice].killed,
    tab[indice].seriouslyInjured,
    tab[indice].sightlyInjured,
    tab[indice].uninjured);
}