#include "constant.h"

int CalculateAge(int accidentYear, int birthYear){
    return (accidentYear - birthYear);
}

long concatenateID(int year, int collision_id){
    return ((long)year * COLLISION_ID_FACTOR) + collision_id;
}

int max(int collisionID, int currentID){
    if(currentID > collisionID) return currentID;
    return collisionID;
}