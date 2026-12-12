#ifndef YEARDATA_H
#define YEARDATA_H

#include "constant.h"

#define SIZE (LAST_YEAR - FIRST_YEAR + 1)

typedef struct{
    int year;
    int totalAccidents;
    int uninjured;
    int killed;
    int seriouslyInjured;
    int slightlyInjured;
} YearStats;

int selectYear();
void YEARDATAmenu(YearStats* stats);
YearStats* FillYearStats(char* filename);
void progressBar(float size, int total);
void displayLine();
void displayStat(YearStats* tab, int index);

#endif