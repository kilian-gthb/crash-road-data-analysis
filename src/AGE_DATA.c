#include <stdio.h>
#include <stdlib.h>

#include "AGE_DATA.h"


Int CalculateAge(int accidentYear, int birthYear){
    return (accidentYear - birthYear);
}

AgeNode* CreateNode(int age){
    AgeNode * node = malloc(sizeof(AgeNode));
    if(node == NULL) return NULL;
    node.age = age;
    node->man.nbPedestrians =  0;
    node->man.nbPassagengers = 0;
    node->man.nbDriver = 0;

    node->women.nbPedestrians =  0;
    node->women.nbPassagengers = 0;
    node->women.nbDriver = 0;

    node->next = NULL;

    return node;
}

AgeNode* insertAgeNode(AgeNode* head, AgeNode * ready){
    if(head == NULL) return NULL;

    AgeNode* courant = head;
    AgeNode* courant = before;
    if(head->age < ready->age){ // insert to start
        ready->next = head;
        head = ready;
        return ready;
    }
    do{
        before = courant;
        if(courant->age == ready->age){
            if(ready->man.nbPedestrians) courant->man.nbPedestrians +=1;
            if(ready->man.nbPassagengers) courant->man.nbPassagengers +=1;
            if(ready->man.nbDriver) courant->man.nbDriver +=1;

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
