#ifndef CRASHDATA_H
#define CRASHDATA_H


typedef struct Victim{
    int age;
    int gender;
    int severity;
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
Crash * fillCrashData(char* filename, Crash* root);
long concatenateID(int year, int collision_id);
long selectCrashID();
int calculAge(int Birth_year, int crashYear);
void displayCrash(Crash* crash);
void CRASHDATAmenu(Crash* root);
void freeCrashAVL(Crash* root);

#endif