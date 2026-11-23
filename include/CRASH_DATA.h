#ifndef CRASHDATA_H
#define CRASHDATA_H


typedef struct Victim{
    struct Victim* next;
    int age;
    int gender;
    int severity;
}Victim;

typedef struct Vehicle{
    struct Vehicle * next;
    int purpose;
    int ID;
    Victim* head_victime;
}Vehicle;

typedef struct Crash{
    unsigned long id;
    struct Crash* lc;
    struct Crash* rc;
    Vehicle* head_vehicle;
    int balance; 
}Crash;


#endif