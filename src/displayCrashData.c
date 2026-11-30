#include <stdio.h>

#include "CRASH_DATA.h"
#include "constant.h"

void displayGender(Gender gender) {
    switch (gender) {
        case 1:  printf("Homme"); break;
        case 2:  printf("Femme"); break;
        default: printf("Inconnu"); break;
    }
}

void displaySeverity(Severity severity) {
    switch (severity) {
        case 1:  printf("Indemne"); break;
        case 2:  printf("Tué"); break;
        case 3:  printf("Blessé grave"); break;
        case 4:  printf("Blessé léger"); break;
        default: printf("Inconnu"); break;
    }
}

void displayPurpose(Purpose p){
    switch (p){
    case HOMETOWORK: printf("Domicile - travail"); break;
    case HOMETOSCHOOL: printf("Domicile - ecole"); break;
    case SHOPPING: printf("Courses"); break;
    case BUISNESSTRAVEL: printf("Deplacement professionnel"); break;
    case LEISURE: printf("Loisirs"); break;
    default: printf("Inconnu / Non renseigne"); break;
    }
}

void displayUser_type(User_type user_type) {
    switch (user_type) {
        case DRIVER:  printf("Conducteur"); break;
        case PASSENGER:  printf("Passager"); break;
        case PEDESTRIAN:  printf("Piéton"); break;
        default: printf("Inconnu"); break;
    }
}

void displayCrash(Crash* crash){
    if(crash == NULL){
        printf(" Accident introuvable.\n");
        return;
    }

    printf("\n === Accident n°%ld ===\n", crash->id);

    Vehicle* currentVehicle = crash->head_vehicle;
    while (currentVehicle != NULL) {
        printf(" Véhicule %d : ", currentVehicle->id);
        displayPurpose(currentVehicle->purpose);

        Victim* currentVictim = currentVehicle->head_victim;
        while (currentVictim != NULL) {
            printf("    - Âge : %d | Sexe : ", currentVictim->age);
            displayGender(currentVictim->gender);
            printf(" | Gravité : ");
            displaySeverity(currentVictim->severity);
            printf(" | Type de victime : ");
            displayUser_type(currentVictim->user_type);
            printf("\n");

            currentVictim = currentVictim->next;
        }
        currentVehicle = currentVehicle->next;
    }
}