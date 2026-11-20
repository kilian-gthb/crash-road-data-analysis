#ifndef CRASHDATA_H
#define CRASHDATA_H


typedef struct Victim{
    struct Victim * next;
    int age;
    int gender;
    int severity;
}Victim;

typedef struct Vehicle{
    struct Vehicle * next;
    int purpose;
    Victim * head_victime;
}Vehicle; 

typedef struct Crash{
    int id;
    struct * Crash fg;
    struct * Crash fd;
    Vehicle * head_vehicle;
    int balance; 
}Crash;


#endif