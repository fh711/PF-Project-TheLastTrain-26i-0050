#include "switches.h"
#include "physics.h"
#include "util.h"

bool canUseLift1(int fromFloor, int toFloor){
 if ((fromFloor == 1 && toFloor == 2) || (fromFloor == 2 && toFloor == 1)){
  return true;
 }
 return false;
}

bool canUseLift2(int fromFloor, int toFloor, bool lift2Operational, int emergencyTripsLeft){
 int okFrom=0;
 int okTo=0;
 if (fromFloor == 2 || fromFloor == 4 || fromFloor == 5){
  okFrom=1;
 }
 if (toFloor == 2 || toFloor == 4 || toFloor == 5){
  okTo=1;
 }
 if (okFrom == 0 || okTo == 0 || fromFloor == toFloor){
  return false;
 }
 if (lift2Operational){
  return true;
 }
 if (emergencyTripsLeft > 0){
  return true;
 }
 return false;
}

bool unlockFloor3Door(const char inventory[MAX_INVENTORY_CAPACITY], int inventoryCount){
 return hasItem(inventory, inventoryCount, ENT_MASTER_KEY);
}

bool installFuseControlPanel(char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount, bool objectives[NUM_OBJECTIVES], int& score){
 if (objectives[OBJ_FUSE_INSTALLED]){
  return false;
 }
 if (!removeItem(inventory, inventoryCount, ENT_FUSE)){
  return false;
 }
 objectives[OBJ_FUSE_INSTALLED]=true;
 applyScoreDelta(score, SCORE_INSTALL_FUSE);
 if (objectives[OBJ_LIFT_PASS]){
  objectives[OBJ_LIFT2_ACTIVE]=true;
 }
 return true;
}

bool verifyCabinetCode(const char* enteredCode, const bool objectives[NUM_OBJECTIVES]){
 if (!objectives[OBJ_CLUE_4] || !objectives[OBJ_CLUE_2] || !objectives[OBJ_CLUE_7]){
  return false;
 }
 if (stringEquals(enteredCode, "427")){
  return true;
 }
 return false;
}