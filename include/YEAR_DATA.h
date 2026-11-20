#ifndef YEARDATA_H
#define YEARDATA_H

#include "mode.h"

#define SIZE 20
#define FIRST_YEAR 2005
#define LAST_YEAR 2024

typedef struct{
    int year;
    int totalAccidents;
    int uninjured;
    int killed;
    int seriouslyInjured;
    int sightlyInjured;
} YearStats;

typedef enum{ 
    UNINJURED = 1, 
    KILLED = 2, 
    SERIOUSLYINJURED = 3,
    SLIGHTINJURED = 4
} Severity; 

int selectYear();
Mode getMode(char* mode);
void YEARDATAmenu(YearStats* stats);
YearStats* FillYearStats(char* filename);
void displayStat(YearStats* stats, int index);

#endif