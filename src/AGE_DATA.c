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
    if(head == NULL) return NULL;

    AgeNode* prev = head;
    AgeNode* current = prev;
    if(head->age < newNode->age){ // insert to start
        newNode->next = head;
        head = newNode;
        return newNode;
    }
    do{
        prev = current;
        if(current->age == newNode->age){
            if(newNode->men.nbPedestrians) current->men.nbPedestrians +=1;
            if(newNode->men.nbPassengers) current->men.nbPassengers +=1;
            if(newNode->men.nbDrivers) current->men.nbDrivers +=1;

            if(newNode->women.nbPedestrians) current->women.nbPedestrians +=1;
            if(newNode->women.nbPassengers) current->women.nbPassengers +=1;
            if(newNode->women.nbDrivers) current->women.nbDrivers +=1;
            
            free(newNode);
            return head;
        }
        current = current->next;
    }while(current->next != NULL && current->age > newNode->age);

    if(current->next == NULL){ // insert between 2 node
        current->next = newNode;
        return head;
    }
    prev->next = newNode; // insert to end
    newNode->next = current;
    return head;
}
