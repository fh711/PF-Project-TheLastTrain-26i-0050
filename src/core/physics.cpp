#include "physics.h"
#include "switches.h"
#include "util.h"

bool isDirectlyConnected(int fromF, int fromR, int toF, int toR, const char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR - 1], char& outConnType){
 outConnType=CONN_NONE;
 if (fromF < 1 || fromF > NUM_FLOORS || toF < 1 || toF > NUM_FLOORS){
  return false;
 }
 if (fromR < 1 || fromR > ROOMS_PER_FLOOR || toR < 1 || toR > ROOMS_PER_FLOOR){
  return false;
 }
 if (fromF == toF && fromR == toR){
  return false;
 }

 if (fromF == toF){
  int diff=toR - fromR;
  if (diff == 1 || diff == -1){
   int col=fromR - 1;
   if (toR < fromR){
    col=toR - 1;
   }
   char conn=horizontalConn[fromF - 1][col];
   if (conn == CONN_DOOR || conn == CONN_WINDOW || conn == CONN_LOCKED_DOOR){
    outConnType=conn;
    return true;
   }
  }
  return false;
 }

 if (fromR == 1 && toR == 1){
  if ((fromF == 1 && toF == 2) || (fromF == 2 && toF == 1) ||
      (fromF == 2 && toF == 3) || (fromF == 3 && toF == 2) ||
      (fromF == 4 && toF == 5) || (fromF == 5 && toF == 4)){
   outConnType='S';
   return true;
  }
 }

 if ((fromR == 2 || fromR == 3) && (toR == 2 || toR == 3)){
  if (canUseLift1(fromF, toF)){
   outConnType='1';
   return true;
  }
 }

 if (fromR == 4 && toR == 4){
  if ((fromF == 2 || fromF == 4 || fromF == 5) && (toF == 2 || toF == 4 || toF == 5)){
   outConnType='2';
   return true;
  }
 }

 return false;
}

bool canTraverse(int targetFloor, int targetRoom, char connType, const char inventory[MAX_INVENTORY_CAPACITY], int inventoryCount, int emergencyTripsLeft, bool lift2Operational){
 if (targetFloor < 1 || targetFloor > NUM_FLOORS || targetRoom < 1 || targetRoom > ROOMS_PER_FLOOR){
  return false;
 }
 if (connType == CONN_DOOR || connType == CONN_WINDOW || connType == 'S' || connType == '1'){
  return true;
 }
 if (connType == CONN_LOCKED_DOOR){
  return unlockFloor3Door(inventory, inventoryCount);
 }
 if (connType == '2'){
  if (lift2Operational || emergencyTripsLeft > 0){
   return true;
  }
  return false;
 }
 return false;
}

void applyResourceDelta(int& energy, int& time, int deltaEnergy, int deltaTime){
 energy=clampInt(energy + deltaEnergy, 0, MAX_ENERGY);
 time=clampInt(time + deltaTime, 0, MAX_TIME);
}

void applyScoreDelta(int& score, int deltaScore){
 score=score + deltaScore;
 if (score < 0){
  score=0;
 }
}

bool hasItem(const char inventory[MAX_INVENTORY_CAPACITY], int inventoryCount, char itemSymbol){
 for (int i=0; i < inventoryCount; i++){
  if (inventory[i] == itemSymbol){
   return true;
  }
 }
 return false;
}

bool addItem(char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount, char itemSymbol){
 if (inventoryCount >= MAX_INVENTORY_CAPACITY){
  return false;
 }
 inventory[inventoryCount]=itemSymbol;
 inventoryCount++;
 return true;
}

bool removeItem(char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount, char itemSymbol){
 int pos=-1;
 for (int i=0; i < inventoryCount; i++){
  if (inventory[i] == itemSymbol){
   pos=i;
   break;
  }
 }
 if (pos == -1){
  return false;
 }
 for (int i=pos; i < inventoryCount - 1; i++){
  inventory[i]=inventory[i + 1];
 }
 inventoryCount--;
 return true;
}
