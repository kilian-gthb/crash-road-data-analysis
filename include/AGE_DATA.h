#ifndef AGEDATA_H
#define AGEDATA_H

#define HASHTAG_MAX 35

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

typedef enum{
    DRIVER = 1, 
    PASSENGER = 2, 
    PEDESTRIAN = 3 
} UserType; 


int CalculateAge(int accidentYear, int birthYear);
AgeNode* InitAgeNode(int age);
void insertAgeNode(AgeNode* head, AgeNode* newNode);
AgeNode* fillAgeData(char* filename);
int getGenderCount(Person p, Filter filter);
int getFilteredCount(AgeNode* node, Filter filter);
void freeAgeList(AgeNode* head);
void AGEDATAmenu(AgeNode* head);
int selectStep();
int selectFilter();
void displayAgePyramid(AgeNode* head, Filter filter);

#endif