#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

#include "CRASH_DATA.h"
#include "constant.h"
#include "utils.h"

Victim* CreateVictim(int age, Gender gender, Severity severity, User_type user_type){
    Victim* new = malloc(sizeof(Victim));
    if(new == NULL) return NULL;

    new->age = age;
    new->gender = gender;
    new->severity = severity;
    new->user_type = user_type; 
    new->next = NULL;

    return new;
}

Vehicle* CreateVehicle(Purpose purpose, int ID, Victim* victim){
    Vehicle* new = malloc(sizeof(Vehicle));
    if(new == NULL) return NULL;

    new->purpose = purpose;
    new->id = ID;
    new->head_victim = victim;
    new->next = NULL;

    return new;
}

Crash* CreateCrash(long id, Vehicle* vehicle){
    Crash* new = calloc(1, sizeof(Crash));
    if(new == NULL) return NULL;

    new->id = id;
    new->head_vehicle = vehicle;

    return new;
}

// Add the victim in the right vehicle (or create the vehicle if it doesn't exist yet)
int addVehicleOrVictim(Crash* crash, int vehicleID, Purpose purpose, Victim* victim){
    if(crash == NULL || victim == NULL) return 0;

    Vehicle* cur = crash->head_vehicle;
    while(cur != NULL) {
        if(cur->id == vehicleID){
            // Vehicle already exist
            victim->next = cur->head_victim;
            cur->head_victim = victim;
            return 1;
        }
        cur = cur->next;
    }

    // Otherwise, we create a new vehicule and insert it at the start of the list
    Vehicle* newVehicle = CreateVehicle(purpose, vehicleID, victim);
    if(newVehicle == NULL){
        free(victim);
        return 0;
    }

    newVehicle->next = crash->head_vehicle;
    crash->head_vehicle = newVehicle;
    return 1;
}

Crash* findOrInsertCrash(Crash* root, Purpose purpose, Victim* victim, long crashID, int vehicleID, int* h, int* error){
    // Crash doesn't exist yet
    if(root == NULL){
        Vehicle* vehicle = CreateVehicle(purpose, vehicleID, victim);
        if(vehicle == NULL){ 
            free(victim);
            *h = 0;
            *error = 1;
            return NULL;
        }
        Crash* newCrash = CreateCrash(crashID, vehicle);
        if(newCrash == NULL){ 
            free(vehicle);
            free(victim);
            *h = 0;
            *error = 1;
            return NULL;
        } 
        *h = 1;
        return newCrash;
    }
    if(crashID > root->id) root->rc = findOrInsertCrash(root->rc, purpose, victim, crashID, vehicleID, h, error);
    else if(crashID < root->id){
        root->lc = findOrInsertCrash(root->lc, purpose, victim, crashID, vehicleID, h, error);
        *h = -*h;
    }
    else{
        // Crash already exist
        *h = 0;
        if(addVehicleOrVictim(root, vehicleID, purpose, victim) == 0) *error = 1;
        return root;
    }

    if(*h != 0){
        root->balance += *h;
        root = balanceAVL(root);
        if(root->balance == 0) *h = 0;
        else *h = 1;
    }
    return root;
}

Crash* fillCrashData(char* filename){
    if(filename == NULL) return NULL;

    FILE* file = fopen(filename, "r");
    if(file == NULL){
        fprintf(stderr, " Erreur d'ouverture du fichier '%s' : %s\n", filename, strerror(errno)); 
        return NULL; 
    }

    Crash* root = NULL;
    char line[MAX_LINE_SIZE];
    if(fgets(line, sizeof(line), file) == NULL){
        fclose(file);
        return NULL;
    }

    Victim* victim = NULL;
    int h = 0;
    int error = 0;

    while(fgets(line, sizeof(line), file) != NULL){
        int fields[NB_COLS] = {0};
        char* ptr = line;
        int col = 0;

        while (ptr != NULL && col < NB_COLS) {
            char* next = strchr(ptr, ';');
            if(next != NULL) *next = '\0';

            fields[col] = atoi(ptr);
            if(next != NULL) ptr = next + 1;
            else ptr = NULL;
            col++;
        }

        if(col < NB_COLS) continue;
        if(fields[COL_YEAR] < FIRST_YEAR || fields[COL_YEAR] > LAST_YEAR) continue;
        
        int age = -1;
        if(fields[COL_BIRTH_YEAR] > 0){
            int calculatedAge = CalculateAge(fields[COL_YEAR], fields[COL_BIRTH_YEAR]);
            if(calculatedAge >= 0 || calculatedAge <= 200) age = calculatedAge;
        }

        victim = CreateVictim(age, fields[COL_GENDER], fields[COL_SEVERITY], fields[COL_USER_TYPE]);
        if(victim == NULL){
            fprintf(stderr, " Erreur d'allocation mémoire (Victim).\n");
            freeCrashAVL(root);
            fclose(file);
            return NULL;
        }
        
        long crashID = concatenateID(fields[COL_YEAR], fields[COL_COLLISION_ID]);
        root = findOrInsertCrash(root, fields[COL_PURPOSE], victim, crashID, fields[COL_VEHICLE_ID], &h, &error);
        if(error){
            fprintf(stderr, " Erreur d'allocation mémoire lors de l'insertion.\n");
            freeCrashAVL(root);
            fclose(file);
            return NULL;
        }
    }

    fclose(file);
    return root;
}