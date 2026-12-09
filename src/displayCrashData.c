#include <stdio.h>

#include "CRASH_DATA.h"
#include "constant.h"
#include "display.h"  

void displayGender(Gender gender) {
    switch (gender) {
        case 1:  printf("Homme 🔵"); break;
        case 2:  printf("Femme 🟣"); break;
        default: printf(RED "Inconnu" RESET); break;
    }
}

void displaySeverity(Severity severity) {
    switch (severity) {
        case 1:  printf("%17s","Indemne 😇"); break;
        case 2:  printf("%17s","Tué 🕊"); break;
        case 3:  printf("%17s","Blessé grave 🤕"); break;
        case 4:  printf("%17s","Blessé léger 🩹"); break;
        default: printf("%17s","Inconnu"); break;
    }
}

void displayPurpose(Purpose p){
    switch (p){
    case HOMETOWORK: printf("Domicile - travail"); break;
    case HOMETOSCHOOL: printf("Domicile - école"); break;
    case SHOPPING: printf("Courses"); break;
    case BUISNESSTRAVEL: printf("Déplacement professionnel"); break;
    case LEISURE: printf("Loisirs"); break;
    default: printf("Inconnu / Non renseigné"); break;
    }
}

void displayUser_type(User_type user_type) {
    switch (user_type) {
        case DRIVER:  printf("Conducteur 🚗"); break;
        case PASSENGER:  printf("Passager 💺"); break;
        case PEDESTRIAN:  printf("Piéton 🚶"); break;
        default: printf("Inconnu"); break;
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
            printf("    - Âge : %3d | Sexe : ", currentVictim->age);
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