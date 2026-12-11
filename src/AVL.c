#include <stdio.h>
#include <stdlib.h>

#include "CRASH_DATA.h"
#include "utils.h"

Crash* LeftRotation(Crash* root){
    if(root == NULL || root->rc == NULL) return NULL;
    
    Crash* pivot = root->rc;
    root->rc = pivot->lc;
    pivot->lc = root;

    if(root->balance >= 2){
        if(pivot->balance == 2){ root->balance = -1; pivot->balance = 0; }
        else if(pivot->balance == 1){ root->balance = 0; pivot->balance = 0; }
        else{ root->balance = 1; pivot->balance = -1; }
    }
    else{
        if(pivot->balance == 1){ root->balance = -1; pivot->balance = -1; }
        else if(pivot->balance == -1){ root->balance = 0; pivot->balance = -2; }
        else{ root->balance = 0; pivot->balance = -1; }
    }

    return pivot;
}

Crash* RightRotation(Crash* root){
    if(root == NULL || root->lc == NULL) return NULL;
    
    Crash* pivot = root->lc;
    root->lc = pivot->rc;
    pivot->rc = root;

    if(root->balance <= -2){
        if(pivot->balance == -2){ root->balance = 1; pivot->balance = 0; }
        else if(pivot->balance == -1){ root->balance = 0; pivot->balance = 0; }
        else{ root->balance = -1; pivot->balance = 1; }
    }
    else{
        if(pivot->balance == -1){ root->balance = 1; pivot->balance = 1; }
        else if(pivot->balance == 1){ root->balance = 0; pivot->balance = 2; }
        else{ root->balance = 0; pivot->balance = 1; }
    }

    return pivot;
}

Crash* DoubleLeftRotation(Crash* root){
    if(root == NULL || root->rc == NULL) return NULL;
    root->rc = RightRotation(root->rc);
    return LeftRotation(root);
}

Crash* DoubleRightRotation(Crash* root){
    if(root == NULL || root-> lc == NULL) return NULL;
    root->lc = LeftRotation(root->lc);
    return RightRotation(root);
}

Crash* balanceAVL(Crash* root){
    if(root == NULL) return NULL;
    if(root->balance >= 2){
        if( root->rc != NULL && root->rc->balance < 0) return DoubleLeftRotation(root);
        return LeftRotation(root);
    }
    else if(root->balance <= -2){
        if(root->lc != NULL && root->lc->balance > 0) return DoubleRightRotation(root);
        return RightRotation(root);
    }

    return root;
}

Crash* searchCrash(Crash* root, long crashID){
    if (root == NULL) return NULL;
    if (crashID == root->id) return root;
    if (crashID < root->id) return searchCrash(root->lc, crashID);
    return searchCrash(root->rc, crashID);
}

int getMaxCollisionIDForYear(Crash* root, int year){
    long minID = concatenateID(year,1);
    long maxLimit = concatenateID(year + 1, 0);
    int maxCollisionID = 0;

    Crash* cur = root;
    while(cur != NULL){
        if(cur->id < maxLimit){
            if(cur->id >= minID){
                maxCollisionID = (int)(cur->id - minID);
            }
            cur = cur->rc;
        }
        else cur = cur->lc;
    }
    return maxCollisionID;
}

void freeVictims(Victim* head){
    while(head != NULL){
        Victim* next = head->next;
        free(head);
        head = next;
    }
}

void freeVehicles(Vehicle* head){
    while(head != NULL){
        Vehicle* next = head->next;
        freeVictims(head->head_victim);
        free(head);
        head = next;
    }
}

void freeCrashAVL(Crash* root){
    if(root == NULL) return;
    freeCrashAVL(root->lc);
    freeCrashAVL(root->rc);
    freeVehicles(root->head_vehicle);
    free(root);
}