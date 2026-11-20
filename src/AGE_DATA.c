#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "AGE_DATA.h"


int CalculateAge(int accidentYear, int birthYear){
    return (accidentYear - birthYear);
}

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

    char line[2048];
    // Skip the header line
    if(fgets(line, sizeof(line), f) == NULL){
        free(head);
        fclose(f);
        return NULL;
    }

    char* separators = ";\n";

    // Read file line by line
    while(fgets(line, sizeof(line), f) != NULL) {
        int accidentYear = 0;
        int userType = 0;
        int gender = 0;
        int birthYear = 0;
        
        char* token = strtok(line, separators);
        int col = 0;
        while (token != NULL && col <= 7) {
            if (col == 0) accidentYear = atoi(token);
            else if (col == 4) userType = atoi(token);
            else if (col == 6) gender = atoi(token);
            else if (col == 7) birthYear = atoi(token);

            token = strtok(NULL, separators);
            col++;
        }

        // Validate extracted fields (skip missing/unknown values)
        if(col < 8 || birthYear <= 0) continue;
        if(gender != 1 && gender != 2) continue;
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

int getFilteredCount(AgeNode* node, Filter filter){
    int total = 0;
    if(filter.showMen){
        if(filter.showPedestrians) total += node->men.nbPedestrians;
        if(filter.showPassengers)  total += node->men.nbPassengers;
        if(filter.showDrivers)     total += node->men.nbDrivers;
    }
    if(filter.showWomen){
        if(filter.showPedestrians) total += node->women.nbPedestrians;
        if(filter.showPassengers)  total += node->women.nbPassengers;
        if(filter.showDrivers)     total += node->women.nbDrivers;
    }
    return total;
}

void displayAgePyramid(AgeNode* head, Filter filter){
    if(head == NULL) return;

    int bigTotal = getFilteredCount(head, filter);
    if(bigTotal == 0){
        printf("\n Aucune donnée ne correspond aux filtres sélectionnés.\n");
        return;
    }

    //TO FINISH
}