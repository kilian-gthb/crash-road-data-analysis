#ifndef CONSTANT_H
#define CONSTANT_H

#define FIRST_YEAR 2005
#define LAST_YEAR 2024
#define MAX_LINE_SIZE 2048
#define MAX_LINE_SIZE_YEAR_DATA 89
#define BAR_LENGTH 40
#define MAX_COLLISION_ID 99999999
#define COLLISION_ID_FACTOR 100000000

typedef enum {
    COL_YEAR = 0,
    COL_COLLISION_ID,
    COL_VEHICLE_ID,
    COL_LOCATION,
    COL_USER_TYPE,
    COL_SEVERITY,
    COL_GENDER,
    COL_BIRTH_YEAR,
    COL_PURPOSE,
    NB_COLS
} CsvColumn;

typedef enum{
    DRIVER = 1,
    PASSENGER = 2,
    PEDESTRIAN = 3
}User_type;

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

typedef enum{
    HOMETOWORK = 1,
    HOMETOSCHOOL = 2,
    SHOPPING = 3,
    BUISNESSTRAVEL = 4,
    LEISURE = 5
} Purpose;

#endif