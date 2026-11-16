#include <stdio.h>

#include "YEAR_DATA.h"

Mode getMode(char* mode){
    if(mode == NULL) return -1;

    if(mode != YEAR_DATA && mode != AGE_DATA && mode != CRASH_DATA) return -2;
    
    return mode;
}

/* --YEAR_DATA-- */

int selectYear(){

    int choice = 0;
    int itemsRead;
    char nextChar;
    int error = 0;

    do {
        if(error == 1){
            printf(" Saisie invalide. Veuillez entrer une année valide (2005-2024).\n");
        }

        error = 0;

        printf("\n Choisissez une année entre 2005 et 2024 : ");

        nextChar = '\0'; // To avoid infinity loop
        
        itemsRead = scanf("%d%c", &choice, &nextChar);

        if (itemsRead == 2 && nextChar == '\n' && choice >= 2005 && choice <= 2024){
            break;
        }

        if (itemsRead != 2 || nextChar != '\n'){
            while(getchar() != '\n');
        }

        error = 1;

    } while(1);

    return choice;
}

/* --AGE_DATA-- */

/* --CRASH_DATA-- */
