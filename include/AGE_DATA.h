#ifndef AGEDATA_H
#define AGEDATA_H

typedef struct{
    int nbPedestrians;
    int nbPassagengers;
    int nbDriver;
}Person;

typedef struct agenode{
    int age;
    Person men;
    Person women;
    struct agenode* next;
}AgeNode;

#endif