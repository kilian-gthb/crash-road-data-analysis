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
    YEAR_DATA,
    AGE_DATA,
    CRASH_DATA
} Mode;

int selectYear();

#endif