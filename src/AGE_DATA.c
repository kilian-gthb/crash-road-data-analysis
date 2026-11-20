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

AgeNode* insertAgeNode(AgeNode* head, AgeNode* ready){
    if(head == NULL) return NULL;

    AgeNode* before = head;
    AgeNode* courant = before;
    if(head->age < ready->age){ // insert to start
        ready->next = head;
        head = ready;
        return ready;
    }
    do{
        before = courant;
        if(courant->age == ready->age){
            if(ready->men.nbPedestrians) courant->men.nbPedestrians +=1;
            if(ready->men.nbPassagengers) courant->men.nbPassagengers +=1;
            if(ready->men.nbDriver) courant->men.nbDriver +=1;

            if(ready->women.nbPedestrians) courant->women.nbPedestrians +=1;
            if(ready->women.nbPassagengers) courant->women.nbPassagengers +=1;
            if(ready->women.nbDriver) courant->women.nbDriver +=1;
            
            free(ready);
            return head;
        }
        courant = courant->next;
    }while(courant->next != NULL && courant->age > ready->age);

    if(courant->next == NULL){ // insert betwen 2 node
        courant->next = ready;
        return head;
    }
    before->next = ready; // insert to end
    ready->next = courant;
    return head;
}
