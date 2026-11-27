#ifndef CONSTANT_H
#define CONSTANT_H

#define MAX_LINE_SIZE 2048
#define MAX_COLLISION_ID 99999999
#define COLLISION_ID_FACTOR 100000000
#define NB_COLS 9

typedef enum{ 
    UNINJURED = 1, 
    KILLED = 2, 
    SERIOUSLYINJURED = 3,
    SLIGHTLYINJURED = 4
} Severity; 

typedef enum{
    MEN = 1,
    WOMEN = 2
} Gender;

#endif