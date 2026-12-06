#ifndef YEARDATA_H
#define YEARDATA_H

#include "constant.h"

#define SIZE 20
#define FIRST_YEAR 2005
#define LAST_YEAR 2024

typedef struct{
    int year;
    int totalAccidents;
    Severity uninjured;
    Severity killed;
    Severity seriouslyInjured;
    Severity slightlyInjured;
} YearStats;

int selectYear();
void YEARDATAmenu(YearStats* stats);
YearStats* FillYearStats(char* filename);

void progressBar(float size, int total);
void displayLine();
void displayStat(YearStats* stats, int index);


#endif