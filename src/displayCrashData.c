#include <stdio.h>

#include "CRASH_DATA.h"
#include "constant.h"
#include "display.h"  

void displayGender(Gender gender) {
    switch (gender) {
        case MEN:   printf("Homme 🔵"); break;
        case WOMEN: printf("Femme 🟣"); break;
        default:    printf("%8s","Inconnu"); break;
    }
}

void displaySeverity(Severity severity) {
    switch (severity) {
        case UNINJURED:         printf("%17s","Indemne 😇"); break;
        case KILLED:            printf("%19s","Tué 🕊 "); break;
        case SERIOUSLYINJURED:  printf("%17s","Blessé grave 🤕"); break;
        case SLIGHTLYINJURED:   printf("%17s","Blessé léger 🩹"); break;
        default:                printf("%15s","Inconnu"); break;
    }
}

void displayPurpose(Purpose p){
    switch (p){
    case HOMETOWORK:        printf("Domicile - travail"); break;
    case HOMETOSCHOOL:      printf("Domicile - école"); break;
    case SHOPPING:          printf("Courses"); break;
    case BUISNESSTRAVEL:    printf("Déplacement professionnel"); break;
    case LEISURE:           printf("Loisirs"); break;
    default:                printf("Inconnu / Non renseigné"); break;
    }
}

void displayUser_type(User_type user_type) {
    switch (user_type) {
        case DRIVER:        printf("Conducteur 🚗"); break;
        case PASSENGER:     printf("Passager 💺"); break;
        case PEDESTRIAN:    printf("Piéton 🚶"); break;
        default:            printf("Inconnu"); break;
    }
}

void displayCrash(Crash* crash){
    if(crash == NULL){
        printf(" Accident introuvable.\n");
        return;
    }

    printf("\n                       💥💥💥 Accident n°%ld 💥💥💥\n \n\n", crash->id);

    Vehicle* currentVehicle = crash->head_vehicle;
    while (currentVehicle != NULL) {
        printf(" Véhicule %d 🚘:  ", currentVehicle->id);
        displayPurpose(currentVehicle->purpose);
        printf("\n");
        Victim* currentVictim = currentVehicle->head_victim;
        while (currentVictim != NULL) {
            if(currentVictim->age >= 0){
                printf("    - Âge : %3d | Sexe : ", currentVictim->age);
            }
            else printf("    - Âge : N/A | Sexe : ");
            displayGender(currentVictim->gender);
            printf(" | Gravité : ");
            displaySeverity(currentVictim->severity);
            printf(" | Type de victime : ");
            displayUser_type(currentVictim->user_type);
            printf("\n");

            currentVictim = currentVictim->next;
        }
        printf("\n");
        currentVehicle = currentVehicle->next;
    }
}