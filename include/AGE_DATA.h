#ifndef AGEDATA.H
#define AGEDATA.H

typedef struct{
    int nbPedestrians;
    int nbPassagengers;
    int nbDriver;
}Person;

typedef struct AgeNode{
    int age;
    struct AgeNode* next;
    Person men;
    Person women;
}AgeNode;

typedef enum{
    INVALIDE_MODE = -1,
    YEAR_DATA,
    AGE_DATA,
    CRASH_DATA
} Mode;

#endif