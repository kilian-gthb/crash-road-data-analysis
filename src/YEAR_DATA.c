#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "YEAR_DATA.h"
#include "constant.h"

YearStats* InitializeYearStats(){

    YearStats* stats = calloc(SIZE, sizeof(YearStats));
    if(stats == NULL) return NULL;

    for(int i = 0; i < SIZE; i++){
        stats[i].year = FIRST_YEAR + i;
    }

    return stats;
}

int max(int collisionID, int currentID){
    if(currentID > collisionID) return currentID;
    return collisionID;
}


YearStats* FillYearStats(char* filename){
    if(filename == NULL) return NULL;

    FILE* f = fopen(filename, "r");
    if(f == NULL){ perror(filename); return NULL; }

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
        int accidentYear = 0;
        int collisionID = 0;
        int severity = 0;

        char* ptr = line;
        int col = 0;

        while(ptr != NULL && col <= NB_COLS - 4){
            char* next = strchr(ptr, ';');
            if (next != NULL) *next = '\0';

            if (col == 0) accidentYear = atoi(ptr);
            else if (col == 1) collisionID = atoi(ptr);
            else if (col == 5) severity = atoi(ptr);

            if(next != NULL) ptr = next + 1;
            else ptr = NULL;
            col++;
        }

        if(accidentYear < FIRST_YEAR || accidentYear > LAST_YEAR) continue;
        int index = accidentYear - FIRST_YEAR;

        stats[index].totalAccidents = max(collisionID, stats[index].totalAccidents);
        
        // Increment the counter matching the severity code 
        switch (severity) {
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
void progressBar(float size){
    for(int i = 0; i < (int)size; i ++){
        printf("█");
    }
    printf(" %0.1f %% ", size);
}
void displayStat(YearStats* tab, int indice){
    int total = tab[indice].killed + tab[indice].seriouslyInjured + tab[indice].slightlyInjured + tab[indice].uninjured;
    if(total == 0){ printf("\n Aucune donnée disponible pour cette année.\n"); return;}

    printf("\n              | Année : %d  -  Nombre d'accidents :%d |\n" , tab[indice].year, tab[indice].totalAccidents);
    
    printf("\n Nombre de morts : %-13d              🕊 |", tab[indice].killed);
    progressBar(((((float)tab[indice].killed) / total) * 100));
    
    printf("\n Nombre de blessés graves : %-17d 🏥|", tab[indice].seriouslyInjured);
    progressBar(((((float)tab[indice].seriouslyInjured) / total) * 100));
    
    printf("\n Nombre de blessés légers : %-15d   🤕|", tab[indice].slightlyInjured);
    progressBar(((((float)tab[indice].slightlyInjured) / total) * 100));
    
    printf("\n Nombre de personnes indemnes : %d         😇|", tab[indice].uninjured);
    progressBar(((((float)tab[indice].uninjured) / total) * 100));
    
    printf("\n");
}