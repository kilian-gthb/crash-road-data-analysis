#include <stdio.h>
#include <string.h>

#include "YEAR_DATA.h"
#include "constant.h"
#include "mode.h"
#include "utils.h"
#include "CRASH_DATA.h"

Mode getMode(char* mode){
    if(mode == NULL) return INVALIDE_MODE;

    if(strcmp(mode, "YEAR_DATA") == 0) return YEAR_DATA;
    if(strcmp(mode, "AGE_DATA") == 0) return AGE_DATA;
    if(strcmp(mode, "CRASH_DATA") == 0) return CRASH_DATA;
    
    return INVALIDE_MODE;
}

/* --YEAR_DATA-- */

int selectYear(){

    int choice = 0;
    int itemsRead;
    char nextChar;
    int error = 0;

    do {
        if(error == 1){
            printf(" Saisie invalide. Veuillez entrer une année valide (2005-2024) ou 0 pour quitter.\n");
        }

        error = 0;

        printf("\n Choisissez une année entre %d et %d (0 pour quitter) : ", FIRST_YEAR, LAST_YEAR);
        nextChar = '\0'; // To avoid infinity loop
        
        itemsRead = scanf("%d%c", &choice, &nextChar);

        if(itemsRead == 2 && nextChar == '\n' && (choice == 0 || (choice >= FIRST_YEAR && choice <= LAST_YEAR))){
            break;
        }

        if(itemsRead != 2 || nextChar != '\n'){
            int c;
            while((c = getchar()) != '\n' && c != EOF);
            if(c == EOF) return 0;
        }

        error = 1;

    } while(1);

    return choice;
}

/* --AGE_DATA-- */

int selectStep(){

    int step = -1;
    int itemsRead;
    char nextChar;
    int error = 0;

    do {
        if(error == 1){
            printf(" Saisie invalide. Veuillez entrer un pas d'intervalle valide [1-20] ou 0 pour quitter.\n");
        }

        error = 0;

        printf("\n Choisissez un pas entre 1 et 20 (0 pour quitter) : ");
        nextChar = '\0'; // To avoid infinity loop
        
        itemsRead = scanf("%d%c", &step, &nextChar);

        if(itemsRead == 2 && nextChar == '\n' && (step >= 0 && step <= 20)){
            break;
        }

        if(itemsRead != 2 || nextChar != '\n'){
            int c;
            while((c = getchar()) != '\n' && c != EOF);
            if(c == EOF) return 0;
        }

        error = 1;

    } while(1);

    return step;
}

int selectFilter(){

    int filter = -1;
    int itemsRead;
    char nextChar;
    int error = 0;

    do {
        if(error == 1){
            printf(" Saisie invalide. Veuillez choisir un filtre valide.\n");
        }

        error = 0;

        printf("\n Choisissez un filtre entre 1 et 5 ou 6 pour changer de pas (0 pour quitter) : ");
        nextChar = '\0'; // To avoid infinity loop
        
        itemsRead = scanf("%d%c", &filter, &nextChar);

        if(itemsRead == 2 && nextChar == '\n' && (filter >= 0 && filter <= 6)){
            break;
        }

        if(itemsRead != 2 || nextChar != '\n'){
            int c;
            while((c = getchar()) != '\n' && c != EOF);
            if(c == EOF) return 0;
        }

        error = 1;

    } while(1);

    return filter;
}

/* --CRASH_DATA-- */

long selectCrashID(Crash* root){

    int year = selectYear();
    if(year <= 0) return 0;

    int maxCollisionID = getMaxCollisionIDForYear(root, year);
    if(maxCollisionID <= 0){
        printf(" Aucun accident recensé pour l'année %d.\n", year);
        return 0;
    }

    int collisionID = -1;
    int itemsRead;
    char nextChar;
    int error = 0;

    do {
        if(error == 1){
            printf(" Saisie invalide. Veuillez saisir un identifiant valide.\n");
        }

        error = 0;

        printf("\n Choisissez un ID de collision (1-%d, 0 pour quitter) : ", maxCollisionID);
        nextChar = '\0'; // To avoid infinity loop
        
        itemsRead = scanf("%d%c", &collisionID, &nextChar);

        if(itemsRead == 2 && nextChar == '\n' && (collisionID >= 0 && collisionID <= maxCollisionID)){
            break;
        }

        if(itemsRead != 2 || nextChar != '\n'){
            int c;
            while((c = getchar()) != '\n' && c != EOF);
            if(c == EOF) return 0;
        }

        error = 1;

    } while(1);

    if(collisionID == 0) return 0;

    return concatenateID(year, collisionID);
}