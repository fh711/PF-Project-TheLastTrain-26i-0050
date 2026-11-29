#include "viewer_iface.h"
#include "level.h"
#include <iostream>
using namespace std;

void renderDashboard(int playerFloor, int playerRoom, int energy, int time, int score,
                     const char inventory[MAX_INVENTORY_CAPACITY], int inventoryCount,
                     int emergencyTripsLeft){
 cout << "\n-------------------------------------------\n";
 cout << "LOCATION: F" << playerFloor << "-R" << playerRoom
      << " | ENERGY: " << energy << "/100"
      << " | TIME: " << time << "/50"
      << " | SCORE: " << score << "\n";
 cout << "EMERGENCY LIFT-2 TRIPS LEFT: " << emergencyTripsLeft << "\n";
 cout << "INVENTORY (" << inventoryCount << "/" << MAX_INVENTORY_CAPACITY << "): ";
 if (inventoryCount == 0){
  cout << "Empty";
 }
 else {
  for (int i=0; i < inventoryCount; i++){
   cout << getEntityName(inventory[i]);
   if (i < inventoryCount - 1){
    cout << ", ";
   }
  }
 }
 cout << "\n-------------------------------------------\n";
}

void renderRoomDetails(int floor, int room,
                       const char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
                       int entityCount){
 if (floor < 1 || floor > NUM_FLOORS || room < 1 || room > ROOMS_PER_FLOOR ||
     entityCount < 0 || entityCount > MAX_ENTITIES_PER_ROOM){
  cout << "Invalid room information.\n";
  return;
 }
 int f=floor - 1;
 int r=room - 1;
 cout << "Room F" << floor << "-R" << room << " contents: ";
 if (entityCount == 0){
  cout << "Nothing visible here.\n";
  return;
 }
 for (int i=0; i < entityCount; i++){
  cout << getEntityName(roomEntities[f][r][i]);
  if (i < entityCount - 1){
   cout << ", ";
  }
 }
 cout << "\n";
}

void renderAsciiBuilding(int playerFloor, int playerRoom){
 cout << "\nFACILITY MAP ([*P*] = Your Position):\n";
 for (int f=NUM_FLOORS; f >= 1; f--){
  cout << "Floor " << f << ": ";
  for (int r=1; r <= ROOMS_PER_FLOOR; r++){
   if (f == playerFloor && r == playerRoom){
    cout << "[F" << f << "-R" << r << "*P*] ";
   }
   else {
    cout << "[F" << f << "-R" << r << "]   ";
   }
  }
  cout << "\n";
 }
}

void renderObjectivesChecklist(const bool objectives[NUM_OBJECTIVES]){
 cout << "\n--- MISSION OBJECTIVES ---\n";
 cout << "1. Master Key       : " << (objectives[OBJ_MASTER_KEY] ? "[DONE]" : "[ ]") << "\n";
 cout << "2. Clues (4, 2, 7)  : "
      << (objectives[OBJ_CLUE_4] ? "4 " : "_ ")
      << (objectives[OBJ_CLUE_2] ? "2 " : "_ ")
      << (objectives[OBJ_CLUE_7] ? "7" : "_") << "\n";
 cout << "3. Cabinet Unlocked : " << (objectives[OBJ_CABINET_UNLOCKED] ? "[DONE]" : "[ ]") << "\n";
 cout << "4. Train Key        : " << (objectives[OBJ_TRAIN_KEY] ? "[DONE]" : "[ ]") << "\n";
 cout << "5. Fuse Installed   : " << (objectives[OBJ_FUSE_INSTALLED] ? "[DONE]" : "[ ]") << "\n";
 cout << "6. Lift Pass        : " << (objectives[OBJ_LIFT_PASS] ? "[DONE]" : "[ ]") << "\n";
 cout << "7. Passenger Rescued: " << (objectives[OBJ_PASSENGER_RESCUED] ? "[DONE]" : "[ ]") << "\n";
 cout << "8. Cat Secured      : " << (objectives[OBJ_CAT_SECURED] ? "[DONE]" : "[ ]") << "\n";
 cout << "9. Train Prepared   : " << (objectives[OBJ_TRAIN_PREPARED] ? "[DONE]" : "[ ]") << "\n";
}