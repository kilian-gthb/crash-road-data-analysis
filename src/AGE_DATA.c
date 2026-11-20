#include <stdio.h>
#include <stdlib.h>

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
