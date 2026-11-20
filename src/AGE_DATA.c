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

AgeNode* insertAgeNode(AgeNode* head, AgeNode* newNode){
    if (newNode == NULL) return head;

    // Insert at the beginning if the list is empty or newNode is younger than head
    if(head == NULL || newNode->age < head->age){
        newNode->next = head;
        return newNode;
    } 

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
        return head;
    }

    // Otherwise, insert newNode right after current
    newNode->next = current->next;
    current->next = newNode;
    return head;
}
