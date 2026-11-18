#ifndef YEARDATA_H
#define YEARDATA_H

#define SIZE 20

typedef struct{
    int year;
    int totalAccidents;
    int uninjured;
    int killed;
    int seriouslyInjured;
    int sightlyInjured;
} YearStats;

typedef enum{
    INVALIDE_MODE = -1,
    YEAR_DATA,
    AGE_DATA,
    CRASH_DATA
} Mode;

int selectYear();
Mode getMode(char* mode);
void YEARDATAmenu();
YearStats* FillYearStats(char* file);

#endif