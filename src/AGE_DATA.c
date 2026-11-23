#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "AGE_DATA.h"
#include "constant.h"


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

    char line[MAX_LINE_SIZE];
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

void displayLineSingle(float percentage, Filter filter, int* i, int nbVictims){
    if(percentage < 0.0 || percentage > 100.0) return;
    
    int halves = (int)((percentage / 100.0f) * (HASHTAG_MAX * 2));
    if(nbVictims > 0 && halves == 0) halves = 1;

    int fullBlocks = halves / 2;
    int halfBlock  = halves % 2;

    printf("%3d - %3d (%6d - %5.2f%%)|   ", *i, *i + filter.step - 1, nbVictims, percentage);
    for(int j = 0; j < fullBlocks; j++){
        printf("█");
    }
    if(halfBlock){
        printf("▌");
    }
    printf("\n");
    *i += filter.step;
}

void displayLineBoth(float pctM, float pctW, Filter filter, int* i, int nbVictimsM, int nbVictimsW){
    if(pctM < 0.0 || pctM > 100.0 || pctW < 0.0 || pctW > 100.0) return;

    // halves bars for men
    int halvesM = (int)((pctM / 100.0f) * (HASHTAG_MAX * 2));
    if(nbVictimsM > 0 && halvesM == 0) halvesM = 1;
    int fullM = halvesM / 2;
    int halfM = halvesM % 2;

    // halves bars for women
    int halvesW = (int)((pctW / 100.0f) * (HASHTAG_MAX * 2));
    if(nbVictimsW > 0 && halvesW == 0) halvesW = 1;
    int fullW = halvesW / 2;
    int halfW = halvesW % 2;

    // Men Age pyramid
    for(int j = 0; j < HASHTAG_MAX - fullM - halfM; j++){
        printf(" ");
    }
    if(halfM){
        printf("▐");
    }
    for(int k = 0; k < fullM; k++){
        printf("█");
    }

    printf(" |(%6d - %5.2f%%) %3d - %3d (%6d - %5.2f%%)| ", nbVictimsM, pctM, *i, *i + filter.step - 1, nbVictimsW, pctW);

    // Women Age pyramid
    for(int j = 0; j < fullW; j++){
        printf("█");
    }
    if(halfW){
        printf("▌");
    }
    printf("\n");
    *i += filter.step;
}



void displayAgePyramid(AgeNode* head, Filter filter){
    if(head == NULL) return;

    int bigTotal = getFilteredCount(head, filter);
    if(bigTotal == 0){
        printf("\n Aucune donnée ne correspond aux filtres sélectionnés.\n");
        return;
    }

    AgeNode* current = head->next;
    int step = 0;
    int both = filter.showMen && filter.showWomen;
    if(both){
        printf("%*sHommes%*sFemmes\n\n", HASHTAG_MAX - 5, "", 47, "");
    } else {
        if(filter.showMen){
            printf("Men\n\n");
        } else {
            printf("Women\n\n");
        }
    }

    while(current != NULL){
        int rangeEnd = step + filter.step - 1;
        int sumMen = 0, sumWomen = 0; 
        while(current != NULL && current->age <= rangeEnd){
            if(filter.showMen) sumMen += getGenderCount(current->men, filter);
            if(filter.showWomen) sumWomen += getGenderCount(current->women, filter);
            current = current->next;
        }
       

        float percentageMen = ( (float)sumMen / bigTotal ) * 100;
        float percentageWomen = ( (float)sumWomen / bigTotal ) * 100;

        if(both){
            displayLineBoth(percentageMen, percentageWomen, filter, &step, sumMen, sumWomen);
        } else {
            displayLineSingle(percentageMen + percentageWomen, filter, &step, sumMen + sumWomen);
        }
       
    }
}