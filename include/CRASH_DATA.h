#ifndef CRASHDATA_H
#define CRASHDATA_H

#include "constant.h"

typedef struct Victim{
    int age;
    Gender gender;
    Severity severity;
    User_type user_type;
    struct Victim* next;
}Victim; 

typedef struct Vehicle{
    int purpose;
    int id;
    Victim* head_victim;
    struct Vehicle* next;
}Vehicle;

typedef struct Crash{
    long id;
    struct Crash* lc;
    struct Crash* rc;
    Vehicle* head_vehicle;
    int balance; 
}Crash;

typedef enum{
    HOMETOWORK = 1,
    HOMETOSCHOOL = 2,
    SHOPPING = 3,
    BUISNESSTRAVEL = 4,
    LEISURE = 5
} Purpose;

Crash* balanceAVL(Crash* root);
Crash* searchCrash(Crash* root, long crashID);
Crash* fillCrashData(char* filename);
long selectCrashID();
void searchCrashMaxID(Crash* root, int year, int* MaxCollisonIDPerYear);
void displayCrash(Crash* crash);
void CRASHDATAmenu(Crash* root, int year);
void freeCrashAVL(Crash* root);

#endif