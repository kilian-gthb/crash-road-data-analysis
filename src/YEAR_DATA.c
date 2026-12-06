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

void progressBar(float size, int total){
    float ratio = size / total;
    int filled = (int)(ratio * BAR_LENGTH);
    if(size > 0 && filled == 0) filled = 1;
    for(int i = 0; i < filled; i++){
        printf("█");
    }
    for(int i = 0; i < BAR_LENGTH - filled; i++){
        printf(" ");
    }
    printf(" %5.1f %% ", ratio * 100.0f);
}

void displayLine(){
    for(int j = 0; j < MAX_LINE_SIZE_YEAR_DATA; j++){
        printf("─");
    }
    printf("\n");
}

void displayStat(YearStats* tab, int indice){
    int total = tab[indice].killed + tab[indice].seriouslyInjured + tab[indice].slightlyInjured + tab[indice].uninjured;
    if(total == 0){ 
        printf("\n Aucune donnée disponible pour cette année.\n"); 
        return;
    }
    
    printf("\nACCIDENTS ROUTIERS • %d\n%d accidents recensés\n" , tab[indice].year, tab[indice].totalAccidents);
    
    displayLine();
    printf("  Catégorie              Nombre    Répartition                          Pourcentage\n");
    displayLine();
    
    printf("  🕊  %-16s   %7d    ", "Morts", tab[indice].killed);
    progressBar((float)tab[indice].killed, total);
    
    printf("\n  🏥 %-16s    %7d    ", "Blessés graves", tab[indice].seriouslyInjured);
    progressBar((float)tab[indice].seriouslyInjured, total);
    
    printf("\n  🤕 %-16s     %7d    ", "Blessés légers", tab[indice].slightlyInjured);
    progressBar((float)tab[indice].slightlyInjured, total);
    
    printf("\n  😇 %-16s   %7d    ", "Indemnes", tab[indice].uninjured);
    progressBar((float)tab[indice].uninjured, total);

    printf("\n");
    displayLine();
    printf("  Total                 %7d\n", total);
}
