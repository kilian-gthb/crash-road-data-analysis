#ifndef AGEDATA_H
#define AGEDATA_H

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


#endif