#include <stdio.h>

#include "YEAR_DATA.h"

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
    
    printf("\n ACCIDENTS ROUTIERS • %d\n %d accidents recensés\n" , tab[indice].year, tab[indice].totalAccidents);
    
    displayLine();
    printf("  Catégorie              Nombre    Répartition                          Pourcentage\n");
    displayLine();
    
    printf("  🕊  %-16s   %7d    ", "Mort(s)", tab[indice].killed);
    progressBar((float)tab[indice].killed, total);
    
    printf("\n  🤕 %-16s    %7d    ", "Blessé(s) grave(s)", tab[indice].seriouslyInjured);
    progressBar((float)tab[indice].seriouslyInjured, total);
    
    printf("\n  🩹 %-16s     %7d    ", "Blessé(s) léger(s)", tab[indice].slightlyInjured);
    progressBar((float)tab[indice].slightlyInjured, total);
    
    printf("\n  😇 %-16s   %7d    ", "Indemne(s)", tab[indice].uninjured);
    progressBar((float)tab[indice].uninjured, total);

    printf("\n");
    displayLine();
    printf("  Total                 %7d\n", total);
}