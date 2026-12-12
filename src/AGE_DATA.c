#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

#include "AGE_DATA.h"
#include "constant.h"
#include "utils.h"


AgeNode* InitAgeNode(int age){

    AgeNode* node = calloc(1,sizeof(AgeNode));
    if(node == NULL) return NULL;

    node->age = age;
    return node;
}

void mergeAgeStats(AgeNode* dest, AgeNode* src){
    if(dest == NULL || src == NULL) return;

    dest->men.nbPedestrians   += src->men.nbPedestrians;
    dest->men.nbPassengers    += src->men.nbPassengers;
    dest->men.nbDrivers       += src->men.nbDrivers;

    dest->women.nbPedestrians += src->women.nbPedestrians;
    dest->women.nbPassengers  += src->women.nbPassengers;
    dest->women.nbDrivers     += src->women.nbDrivers;
}

void insertOrMergeAgeNode(AgeNode* head, AgeNode* newNode){
    if (head == NULL || newNode == NULL) return;

    // Always update the global totals stored in the first node (age == -1)
    mergeAgeStats(head, newNode);

    // Find the right position (stop just before a node with a greater age)
    AgeNode* current = head;
    while(current->next != NULL && current->next->age <= newNode->age){
        current = current->next;
    }

    // If the age already exists, merge statistics and free newNode    
    if(current->age == newNode->age){
        mergeAgeStats(current, newNode);
        free(newNode);
        return;
    }

    // Otherwise, insert newNode right after current
    newNode->next = current->next;
    current->next = newNode;
}

void freeAgeList(AgeNode* head) {
    AgeNode* current = head;
    while (current != NULL) {
        AgeNode* next = current->next;
        free(current);
        current = next;
    }
}

AgeNode* fillAgeData(char* filename){
    if(filename == NULL) return NULL;

    FILE* f = fopen(filename, "r");
    if(f == NULL){
        fprintf(stderr, " Erreur d'ouverture du fichier '%s' : %s\n", filename, strerror(errno));
        return NULL;
    }

    // Create the first node (age == -1)
    AgeNode* head = InitAgeNode(-1);
    if(head == NULL){
        fclose(f);
        return NULL;
    }

    char line[MAX_LINE_SIZE];
    // Skip the header line
    if(fgets(line, sizeof(line), f) == NULL){
        free(head);
        fclose(f);
        return NULL;
    }

    // Read file line by line
    while(fgets(line, sizeof(line), f) != NULL) {
        int fields[NB_COLS] = {0};
        char* ptr = line;
        int col = 0;

        while (ptr != NULL && col <= COL_BIRTH_YEAR) {
            char* next = strchr(ptr, ';');
            if(next != NULL) *next = '\0';

            fields[col] = atoi(ptr);
            if(next != NULL) ptr = next + 1;
            else ptr = NULL;
            col++;
        }

        // Validate extracted fields (skip missing/unknown values)
        if(col <= COL_BIRTH_YEAR || fields[COL_BIRTH_YEAR] <= 0) continue;
        if(fields[COL_GENDER] != MEN && fields[COL_GENDER] != WOMEN) continue;
        if(fields[COL_USER_TYPE] < DRIVER || fields[COL_USER_TYPE] > PEDESTRIAN) continue;

        int age = CalculateAge(fields[COL_YEAR], fields[COL_BIRTH_YEAR]);
        if(age < 0 || age > 200) continue;

        // Create temp node for this user
        AgeNode* newNode = InitAgeNode(age);
        if(newNode == NULL){
            freeAgeList(head);
            fclose(f);
            return NULL;
        }

        // Fill the right counter according to gender and user_type
        Person* target = NULL;
        if(fields[COL_GENDER] == MEN) target = &newNode->men;
        else target = &newNode->women;

        switch(fields[COL_USER_TYPE]){
            case DRIVER: target->nbDrivers = 1; break;
            case PASSENGER: target->nbPassengers = 1; break;
            case PEDESTRIAN: target->nbPedestrians = 1; break;
        }

        // Insert into the sorted linked list
        insertOrMergeAgeNode(head, newNode);
    }

    fclose(f);
    return head;
}


int getGenderCount(Person p, Filter filter){
    int total = 0;
    if(filter.showPedestrians) total += p.nbPedestrians;
    if(filter.showPassengers)  total += p.nbPassengers;
    if(filter.showDrivers)     total += p.nbDrivers;
    return total;
}


int getFilteredCount(AgeNode* node, Filter filter){
    int total = 0;
    if(filter.showMen)   total += getGenderCount(node->men, filter);
    if(filter.showWomen) total += getGenderCount(node->women, filter);
    return total;
}