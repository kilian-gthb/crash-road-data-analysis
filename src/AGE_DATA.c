#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "AGE_DATA.h"
#include "constant.h"
#include "utils.h"


AgeNode* InitAgeNode(int age){

    AgeNode* node = calloc(1,sizeof(AgeNode));
    if(node == NULL) return NULL;

    node->age = age;
    return node;
}

void insertAgeNode(AgeNode* head, AgeNode* newNode){
    if (head == NULL || newNode == NULL) return;

    // Always update the global totals stored in the first node (age == -1)
    head->men.nbPedestrians += newNode->men.nbPedestrians;
    head->men.nbPassengers  += newNode->men.nbPassengers;
    head->men.nbDrivers     += newNode->men.nbDrivers;

    head->women.nbPedestrians += newNode->women.nbPedestrians;
    head->women.nbPassengers  += newNode->women.nbPassengers;
    head->women.nbDrivers     += newNode->women.nbDrivers;

    // Find the right position (stop just before a node with a greater age)
    AgeNode* current = head;
    while(current->next != NULL && current->next->age <= newNode->age){
        current = current->next;
    }

    // If the age already exists, merge statistics and free newNode    
    if(current->age == newNode->age){
        current->men.nbPedestrians += newNode->men.nbPedestrians;
        current->men.nbPassengers  += newNode->men.nbPassengers;
        current->men.nbDrivers     += newNode->men.nbDrivers;

        current->women.nbPedestrians += newNode->women.nbPedestrians;
        current->women.nbPassengers  += newNode->women.nbPassengers;
        current->women.nbDrivers     += newNode->women.nbDrivers;
        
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
    if(f == NULL) return NULL;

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
        int accidentYear = 0;
        int userType = 0;
        int gender = 0;
        int birthYear = 0;
        
        char* ptr = line;
        int col = 0;
        while (ptr != NULL && col <= NB_COLS - 2) {
            char* next = strchr(ptr, ';');
            if(next != NULL) *next = '\0';
            if (col == 0) accidentYear = atoi(ptr);
            else if (col == 4) userType = atoi(ptr);
            else if (col == 6) gender = atoi(ptr);
            else if (col == 7) birthYear = atoi(ptr);

            if(next != NULL){
                ptr = next + 1;
            }
            else ptr = NULL;
            col++;
        }

        // Validate extracted fields (skip missing/unknown values)
        if(col < NB_COLS - 1 || birthYear <= 0) continue;
        if(gender != MEN && gender != WOMEN) continue;
        if(userType < 1 || userType > 3) continue;

        int age = CalculateAge(accidentYear, birthYear);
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
        if(gender == 1) target = &newNode->men;
        else target = &newNode->women;

        switch(userType){
            case DRIVER: target->nbDrivers = 1; break;
            case PASSENGER: target->nbPassengers = 1; break;
            case PEDESTRIAN: target->nbPedestrians = 1; break;
        }

        // Insert into the sorted linked list
        insertAgeNode(head, newNode);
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