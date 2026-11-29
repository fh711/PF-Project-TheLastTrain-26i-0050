#include "logger.h"
#include "level.h"
#include "util.h"
#include <fstream>
using namespace std;

static int isValidEntitySymbol(char ch){
 if (ch == ENT_MASTER_KEY || ch == ENT_ENERGY_PACK || ch == ENT_EMERGENCY_TOOLKIT ||
     ch == ENT_CLUE_4 || ch == ENT_FUSE || ch == ENT_CAT || ch == ENT_CONTROL_PANEL ||
     ch == ENT_LIFT_PASS || ch == ENT_PASSENGER || ch == ENT_MEDICAL_KIT ||
     ch == ENT_EMERGENCY_CARD || ch == ENT_CLUE_2 || ch == ENT_CLUE_7 ||
     ch == ENT_CABINET_TRAIN_KEY || ch == ENT_CAT_CARRIER || ch == ENT_OBSERVATION_TOKEN){
  return 1;
 }
 return 0;
}

bool saveGameStateToFile(const char* filename, int playerFloor, int playerRoom, int energy, int time, int score, const char inventory[MAX_INVENTORY_CAPACITY], int inventoryCount, const bool objectives[NUM_OBJECTIVES], int emergencyTripsLeft, const char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM], const int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR]){
 ofstream fout(filename);
 if (!fout.is_open()){
  return false;
 }

 fout << playerFloor << " " << playerRoom << "\n";
 fout << energy << " " << time << " " << score << " " << emergencyTripsLeft << "\n";
 fout << inventoryCount << "\n";
 for (int i=0; i < inventoryCount; i++){
  fout << inventory[i] << " ";
 }
 fout << "\n";

 for (int i=0; i < NUM_OBJECTIVES; i++){
  int flag=0;
  if (objectives[i]){
   flag=1;
  }
  fout << flag << " ";
 }
 fout << "\n";

 for (int f=0; f < NUM_FLOORS; f++){
  for (int r=0; r < ROOMS_PER_FLOOR; r++){
   fout << entityCounts[f][r];
   for (int e=0; e < entityCounts[f][r]; e++){
    fout << " " << roomEntities[f][r][e];
   }
   fout << "\n";
  }
 }

 fout.close();
 return true;
}

bool loadGameStateFromFile(const char* filename, int& playerFloor, int& playerRoom, int& energy, int& time, int& score, char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount, bool objectives[NUM_OBJECTIVES], int& emergencyTripsLeft, char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM], int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR]){
 ifstream fin(filename);
 if (!fin.is_open()){
  return false;
 }

 inventoryCount=0;
 emergencyTripsLeft=0;
 for (int i=0; i < MAX_INVENTORY_CAPACITY; i++){
  inventory[i]=ENT_NONE;
 }
 for (int i=0; i < NUM_OBJECTIVES; i++){
  objectives[i]=false;
 }
 for (int f=0; f < NUM_FLOORS; f++){
  for (int r=0; r < ROOMS_PER_FLOOR; r++){
   entityCounts[f][r]=0;
   for (int e=0; e < MAX_ENTITIES_PER_ROOM; e++){
    roomEntities[f][r][e]=ENT_NONE;
   }
  }
 }

 int invCount=0;
 fin >> playerFloor >> playerRoom;
 fin >> energy >> time >> score >> emergencyTripsLeft;
 fin >> invCount;
 if (fin.fail() ||
     playerFloor < 1 || playerFloor > NUM_FLOORS ||
     playerRoom < 1 || playerRoom > ROOMS_PER_FLOOR ||
     energy < 0 || energy > MAX_ENERGY ||
     time < 0 || time > MAX_TIME ||
     emergencyTripsLeft < 0 ||
     invCount < 0 || invCount > MAX_INVENTORY_CAPACITY){
  fin.close();
  return false;
 }

 inventoryCount=invCount;
 for (int i=0; i < inventoryCount; i++){
  char sym=ENT_NONE;
  fin >> sym;
  if (fin.fail() || isValidEntitySymbol(sym) == 0){
   fin.close();
   return false;
  }
  inventory[i]=sym;
 }

 for (int i=0; i < NUM_OBJECTIVES; i++){
  int flag=0;
  fin >> flag;
  if (fin.fail() || (flag != 0 && flag != 1)){
   fin.close();
   return false;
  }
  if (flag == 1){
   objectives[i]=true;
  }
  else {
   objectives[i]=false;
  }
 }

 for (int f=0; f < NUM_FLOORS; f++){
  for (int r=0; r < ROOMS_PER_FLOOR; r++){
   int cnt=0;
   fin >> cnt;
   if (fin.fail() || cnt < 0 || cnt > MAX_ENTITIES_PER_ROOM){
    fin.close();
    return false;
   }
   entityCounts[f][r]=cnt;
   for (int e=0; e < cnt; e++){
    char sym=ENT_NONE;
    fin >> sym;
    if (fin.fail() || isValidEntitySymbol(sym) == 0){
     fin.close();
     return false;
    }
    roomEntities[f][r][e]=sym;
   }
  }
 }

 fin.close();
 return true;
}

void writeGameSummaryReport(const char* filename, int score, int remainingEnergy, int remainingTime, const bool objectives[NUM_OBJECTIVES], bool victory){
 ofstream fout(filename);
 if (!fout.is_open()){
  return;
 }

 fout << "===========================================\n";
 fout << " THE LAST TRAIN - FINAL SESSION REPORT     \n";
 fout << "===========================================\n";
 if (victory){
  fout << "MISSION RESULT: VICTORY\n";
 }
 else {
  fout << "MISSION RESULT: DEFEAT\n";
 }
 fout << "FINAL SCORE   : " << score << " / 520\n";
 fout << "ENERGY LEFT   : " << remainingEnergy << "\n";
 fout << "TIME LEFT     : " << remainingTime << "\n\n";

 fout << "OBJECTIVE CHECKLIST:\n";
 fout << "- Master Key Collected   : " << (objectives[OBJ_MASTER_KEY] ? "YES" : "NO") << "\n";
 fout << "- Clue 4 Found           : " << (objectives[OBJ_CLUE_4] ? "YES" : "NO") << "\n";
 fout << "- Clue 2 Found           : " << (objectives[OBJ_CLUE_2] ? "YES" : "NO") << "\n";
 fout << "- Clue 7 Found           : " << (objectives[OBJ_CLUE_7] ? "YES" : "NO") << "\n";
 fout << "- Cabinet Unlocked (427) : " << (objectives[OBJ_CABINET_UNLOCKED] ? "YES" : "NO") << "\n";
 fout << "- Train Key Acquired     : " << (objectives[OBJ_TRAIN_KEY] ? "YES" : "NO") << "\n";
 fout << "- Fuse Installed         : " << (objectives[OBJ_FUSE_INSTALLED] ? "YES" : "NO") << "\n";
 fout << "- Lift Pass Collected    : " << (objectives[OBJ_LIFT_PASS] ? "YES" : "NO") << "\n";
 fout << "- Passenger Rescued      : " << (objectives[OBJ_PASSENGER_RESCUED] ? "YES" : "NO") << "\n";
 fout << "- Cat Secured            : " << (objectives[OBJ_CAT_SECURED] ? "YES" : "NO") << "\n";
 fout << "- Train Prepared/Boarded : " << (objectives[OBJ_TRAIN_PREPARED] ? "YES" : "NO") << "\n";
 fout << "===========================================\n";

 fout.close();
}