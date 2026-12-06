#ifndef AGEDATA_H
#define AGEDATA_H

#define HASHTAG_MAX 30

typedef struct{
    int nbPedestrians;
    int nbPassengers;
    int nbDrivers;
} Person;

typedef struct AgeNode{
    int age;
    Person men;
    Person women;
    struct AgeNode* next;
} AgeNode;

typedef struct{
    int showMen;
    int showWomen;
    int showPedestrians;
    int showPassengers;
    int showDrivers;
    int step; // 1 to 20
} Filter;

AgeNode* InitAgeNode(int age);
void insertOrMergeAgeNode(AgeNode* head, AgeNode* newNode);
AgeNode* fillAgeData(char* filename);
int getGenderCount(Person p, Filter filter);
int getFilteredCount(AgeNode* node, Filter filter);
void freeAgeList(AgeNode* head);
void AGEDATAmenu(AgeNode* head);
int selectStep();
int selectFilter();

void displayAgePyramid(AgeNode* head, Filter filter);
void displayFilterChoice(Filter filter);

#endif