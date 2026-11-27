#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#include "CRASH_DATA.h"
#include "constant.h"
#include "utils.h"

Victim* CreateVictim(int age, Gender gender, Severity severity){
    Victim* new = malloc(sizeof(Victim));
    if(new == NULL) return NULL;

    new->age = age;
    new->gender = gender;
    new->severity = severity;
    new->next = NULL;

    return new;
}

Vehicle* CreateVehicle(Purpose purpose, long ID, Victim* victim){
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
    if(newVehicle == NULL) return 0;

    newVehicle->next = crash->head_vehicle;
    crash->head_vehicle = newVehicle;
    return 1;
}

Crash* findOrInsertCrash(Crash* root, Purpose purpose, Victim* victim, long crashID, int vehicleID, int* h){
    // Crash doesn't exist yet
    if(root == NULL){
        Vehicle* vehicle = CreateVehicle(purpose, vehicleID, victim);
        if(vehicle == NULL){ *h = 0; return NULL;}
        Crash* newCrash = CreateCrash(crashID, vehicle);
        if(newCrash == NULL){ free(vehicle); *h = 0; return NULL;} 
        *h = 1;
        return newCrash;
    }
    if(crashID > root->id) root->rc = findOrInsertCrash(root->rc, purpose, victim, crashID, vehicleID, h);
    else if(crashID < root->id){
        root->lc = findOrInsertCrash(root->lc, purpose, victim, crashID, vehicleID, h);
        *h = -*h;
    }
    else{
        // Crash already exist
        *h = 0;
        addVehicleOrVictim(root, vehicleID, purpose, victim);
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

long concatenateID(int year, int collision_id){ // Create crash id
    return ((long)year * COLLISION_ID_FACTOR) + collision_id;
}


Crash* fillCrashData(char* filename){
    if(filename == NULL) return NULL;

    FILE* file = fopen(filename, "r");
    if(file == NULL) return NULL;

    Crash* root = calloc(1, sizeof(Crash));
    char line[MAX_LINE_SIZE];
    if(fgets(line, sizeof(line), file) == NULL){
        fclose(file);
        free(root);
        return NULL;
    }

    int field[NB_COLS];
    Victim* victim = NULL;
    int h = 0;

    while(fgets(line, sizeof(line), file) != NULL){
        char* ptr = line;
        int col = 0;
        while (ptr != NULL && col < NB_COLS) {
            char* next = strchr(ptr, ';');
            if(next != NULL){
                *next = '\0';
            }
            field[col] = atoi(ptr);
            if(next != NULL) ptr = next + 1;
            else ptr = NULL;
            col++;
        }

        int age = CalculateAge(field[0], field[7]);
        victim = CreateVictim(age, field[6], field[5]);
        long crashID = concatenateID(field[0],field[1]);
       
        
        if(victim == NULL) printf("error victim \n");
        root = findOrInsertCrash(root, field[8], victim, crashID, field[2], &h);
    }

    fclose(file);
    return root;
}