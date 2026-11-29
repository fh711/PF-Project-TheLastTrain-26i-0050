#include "simulator.h"
#include "physics.h"
#include "switches.h"
#include "logger.h"
#include "viewer_iface.h"
#include "util.h"
#include <iostream>
using namespace std;

static void removeRoomEntity(char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
                             int& entityCount, int f, int r, int pos){
 for (int i=pos; i < entityCount - 1; i++){
  roomEntities[f][r][i]=roomEntities[f][r][i + 1];
 }
 entityCount--;
 roomEntities[f][r][entityCount]=ENT_NONE;
}

bool handleMoveCommand(int targetFloor, int targetRoom,
                       int& currentFloor, int& currentRoom,
                       int& energy, int& time,
                       const char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR - 1],
                       const char inventory[MAX_INVENTORY_CAPACITY], int inventoryCount,
                       int& emergencyTripsLeft, bool lift2Operational){
 char conn=CONN_NONE;
 if (!isDirectlyConnected(currentFloor, currentRoom, targetFloor, targetRoom, horizontalConn, conn)){
  cout << "Invalid move! No direct connection to F" << targetFloor << "-R" << targetRoom << ".\n";
  return false;
 }
 if (!canTraverse(targetFloor, targetRoom, conn, inventory, inventoryCount, emergencyTripsLeft, lift2Operational)){
  if (conn == CONN_LOCKED_DOOR){
   cout << "Locked door! You need the Master Key (<).\n";
  }
  else if (conn == '2'){
   cout << "Lift 2 is offline! Install Fuse + get Lift Pass, or collect Emergency Access Card ($).\n";
  }
  return false;
 }

 if (conn == CONN_DOOR || conn == CONN_LOCKED_DOOR || conn == 'S'){
  applyResourceDelta(energy, time, COST_MOVE_ORDINARY_ENERGY, COST_MOVE_ORDINARY_TIME);
 }
 else if (conn == CONN_WINDOW){
  applyResourceDelta(energy, time, COST_MOVE_WINDOW_ENERGY, COST_MOVE_WINDOW_TIME);
 }
 else if (conn == '1' || conn == '2'){
  applyResourceDelta(energy, time, COST_MOVE_LIFT_ENERGY, COST_MOVE_LIFT_TIME);
  if (conn == '2' && !lift2Operational){
   emergencyTripsLeft--;
   cout << "Used 1 Emergency Lift-2 trip. Trips remaining: " << emergencyTripsLeft << "\n";
  }
 }

 currentFloor=targetFloor;
 currentRoom=targetRoom;
 cout << "Moved to F" << currentFloor << "-R" << currentRoom << ".\n";
 return true;
}

bool handleInspectCommand(int currentFloor, int currentRoom,
                          int& energy, int& time,
                          const char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
                          int entityCount,
                          bool objectives[NUM_OBJECTIVES], int& score){
 applyResourceDelta(energy, time, COST_INSPECT_ENERGY, COST_INSPECT_TIME);
 int f=currentFloor - 1;
 int r=currentRoom - 1;

 renderRoomDetails(currentFloor, currentRoom, roomEntities, entityCount);

 for (int i=0; i < entityCount; i++){
  char ch=roomEntities[f][r][i];
  if (ch == ENT_CLUE_4 && !objectives[OBJ_CLUE_4]){
   objectives[OBJ_CLUE_4]=true;
   applyScoreDelta(score, SCORE_CLUE_FOUND);
   cout << "Clue Digit 4 discovered! (+10 Score)\n";
  }
  else if (ch == ENT_CLUE_2 && !objectives[OBJ_CLUE_2]){
   objectives[OBJ_CLUE_2]=true;
   applyScoreDelta(score, SCORE_CLUE_FOUND);
   cout << "Clue Digit 2 discovered! (+10 Score)\n";
  }
  else if (ch == ENT_CLUE_7 && !objectives[OBJ_CLUE_7]){
   objectives[OBJ_CLUE_7]=true;
   applyScoreDelta(score, SCORE_CLUE_FOUND);
   cout << "Clue Digit 7 discovered! (+10 Score)\n";
  }
 }
 return true;
}

bool handleCollectCommand(char itemSymbol, int currentFloor, int currentRoom,
                          int& energy, int& time, int& score,
                          char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
                          int& entityCount,
                          char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount,
                          bool objectives[NUM_OBJECTIVES]){
 int f=currentFloor - 1;
 int r=currentRoom - 1;
 int pos=-1;

 for (int i=0; i < entityCount; i++){
  if (roomEntities[f][r][i] == itemSymbol){
   pos=i;
   break;
  }
 }
 if (pos == -1){
  cout << "Item not found in this room.\n";
  return false;
 }

 if (itemSymbol == ENT_CAT || itemSymbol == ENT_PASSENGER ||
     itemSymbol == ENT_CONTROL_PANEL){
  cout << "Cannot pick this up. Use 'use' instead.\n";
  return false;
 }
 if (itemSymbol == ENT_CABINET_TRAIN_KEY && !objectives[OBJ_CABINET_UNLOCKED]){
  cout << "Cabinet is locked! Enter code 427 using 'unlock' first.\n";
  return false;
 }
 if (itemSymbol == ENT_CLUE_4 || itemSymbol == ENT_CLUE_2 || itemSymbol == ENT_CLUE_7){
  cout << "Clue digits are wall markings—use 'inspect' to record them.\n";
  return false;
 }

 // Auto-consumed pickups
 if (itemSymbol == ENT_ENERGY_PACK){
  applyResourceDelta(energy, time, COST_ITEM_PICKUP_ENERGY, COST_ITEM_PICKUP_TIME);
  applyResourceDelta(energy, time, BONUS_ENERGY_PACK, 0);
  removeRoomEntity(roomEntities, entityCount, f, r, pos);
  cout << "Collected Energy Pack! (+25 Energy)\n";
  return true;
 }
 if (itemSymbol == ENT_EMERGENCY_TOOLKIT){
  applyResourceDelta(energy, time, COST_ITEM_PICKUP_ENERGY, COST_ITEM_PICKUP_TIME);
  applyResourceDelta(energy, time, BONUS_EMERGENCY_TOOLKIT, 0);
  removeRoomEntity(roomEntities, entityCount, f, r, pos);
  cout << "Collected Emergency Toolkit! (+15 Energy)\n";
  return true;
 }
 if (itemSymbol == ENT_OBSERVATION_TOKEN){
  applyResourceDelta(energy, time, COST_ITEM_PICKUP_ENERGY, COST_ITEM_PICKUP_TIME);
  applyResourceDelta(energy, time, 0, BONUS_OBSERVATION_TOKEN);
  removeRoomEntity(roomEntities, entityCount, f, r, pos);
  cout << "Collected Observation Token! (+15 Time)\n";
  return true;
 }

 // Inventory items
 if (!addItem(inventory, inventoryCount, itemSymbol)){
  cout << "Inventory full!\n";
  return false;
 }

 applyResourceDelta(energy, time, COST_ITEM_PICKUP_ENERGY, COST_ITEM_PICKUP_TIME);
 removeRoomEntity(roomEntities, entityCount, f, r, pos);

 if (itemSymbol == ENT_MASTER_KEY && !objectives[OBJ_MASTER_KEY]){
  objectives[OBJ_MASTER_KEY]=true;
  applyScoreDelta(score, SCORE_KEY_COLLECT);
 }
 else if (itemSymbol == ENT_FUSE){
  objectives[OBJ_FUSE_COLLECTED]=true;
 }
 else if (itemSymbol == ENT_LIFT_PASS && !objectives[OBJ_LIFT_PASS]){
  objectives[OBJ_LIFT_PASS]=true;
  applyScoreDelta(score, SCORE_LIFT_PASS);
  if (objectives[OBJ_FUSE_INSTALLED]){
   objectives[OBJ_LIFT2_ACTIVE]=true;
  }
 }
 else if (itemSymbol == ENT_CAT_CARRIER){
  objectives[OBJ_CAT_CARRIER]=true;
 }
 else if (itemSymbol == ENT_CABINET_TRAIN_KEY && !objectives[OBJ_TRAIN_KEY]){
  objectives[OBJ_TRAIN_KEY]=true;
  applyScoreDelta(score, SCORE_TRAIN_KEY);
 }

 cout << "Collected (" << itemSymbol << ") into inventory.\n";
 return true;
}

bool handleUseCommand(char itemSymbol, int currentFloor, int currentRoom,
                      int& energy, int& time, int& score,
                      char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount,
                      bool objectives[NUM_OBJECTIVES]){
 // Install Fuse (*) at Control Panel in F3-R4
 if (itemSymbol == ENT_FUSE){
  if (currentFloor != 3 || currentRoom != 4){
   cout << "Go to F3-R4 (Control Panel) to install the Fuse.\n";
   return false;
  }
  if (!installFuseControlPanel(inventory, inventoryCount, objectives, score)){
   cout << "Cannot install Fuse (missing Fuse or already installed).\n";
   return false;
  }
  applyResourceDelta(energy, time, COST_ITEM_USE_ENERGY, COST_ITEM_USE_TIME);
  cout << "Fuse installed at Control Panel! (+20 Score)\n";
  return true;
 }

 // Rescue Passenger (!) in F4-R1 using Medical Kit (%)
 if (itemSymbol == ENT_MEDICAL_KIT){
  if (currentFloor != 4 || currentRoom != 1){
   cout << "Injured Passenger is in F4-R1.\n";
   return false;
  }
  if (objectives[OBJ_PASSENGER_RESCUED]){
   cout << "Passenger already rescued!\n";
   return false;
  }
  if (!hasItem(inventory, inventoryCount, ENT_MEDICAL_KIT)){
   cout << "You need the Medical Kit (%) in inventory.\n";
   return false;
  }
  removeItem(inventory, inventoryCount, ENT_MEDICAL_KIT);
  objectives[OBJ_PASSENGER_RESCUED]=true;
  applyResourceDelta(energy, time, COST_ITEM_USE_ENERGY, COST_ITEM_USE_TIME);
  applyScoreDelta(score, SCORE_RESCUE_PASSENGER);
  cout << "Passenger treated and rescued! (+100 Score)\n";
  return true;
 }

 // Secure Cat (~) in F3-R3 using Cat Carrier (@)
 if (itemSymbol == ENT_CAT_CARRIER){
  if (currentFloor != 3 || currentRoom != 3){
   cout << "Stranded Cat is in F3-R3.\n";
   return false;
  }
  if (objectives[OBJ_CAT_SECURED]){
   cout << "Cat already secured!\n";
   return false;
  }
  if (!hasItem(inventory, inventoryCount, ENT_CAT_CARRIER)){
   cout << "You need the Cat Carrier (@) in inventory.\n";
   return false;
  }
  removeItem(inventory, inventoryCount, ENT_CAT_CARRIER);
  objectives[OBJ_CAT_SECURED]=true;
  applyResourceDelta(energy, time, COST_ITEM_USE_ENERGY, COST_ITEM_USE_TIME);
  applyScoreDelta(score, SCORE_SECURE_CAT);
  cout << "Stranded Cat secured! (+100 Score)\n";
  return true;
 }

 // Prepare & Board Train at F5-R2 using Train Key (^)
 if (itemSymbol == ENT_CABINET_TRAIN_KEY){
  if (currentFloor != 5 || currentRoom != 2){
   cout << "Go to F5-R2 (Train Boarding Platform) to prepare and board the train.\n";
   return false;
  }
  if (!objectives[OBJ_TRAIN_KEY] || !hasItem(inventory, inventoryCount, ENT_CABINET_TRAIN_KEY)){
   cout << "You need the Train Key (^) first.\n";
   return false;
  }
  if (!objectives[OBJ_PASSENGER_RESCUED] || !objectives[OBJ_CAT_SECURED]){
   cout << "Rescue both the Passenger and Cat before boarding the train!\n";
   return false;
  }
  applyResourceDelta(energy, time, COST_ITEM_USE_ENERGY, COST_ITEM_USE_TIME);
  objectives[OBJ_TRAIN_PREPARED]=true;
  applyScoreDelta(score, SCORE_PREPARE_TRAIN);
  if (energy > 0 && time > 0){
   objectives[OBJ_MISSION_WON]=true;
   applyScoreDelta(score, SCORE_MISSION_VICTORY);
  }
  cout << "Train prepared and boarded! (+100 Score)\n";
  return true;
 }

 cout << "Cannot use that item here.\n";
 return false;
}

bool handleUnlockCabinetCommand(const char* code, int currentFloor, int currentRoom,
                                bool objectives[NUM_OBJECTIVES], int& score,
                                char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
                                int& entityCount){
 if (currentFloor != 5 || currentRoom != 1){
  cout << "Security Cabinet is in F5-R1.\n";
  return false;
 }
 if (objectives[OBJ_CABINET_UNLOCKED]){
  cout << "Cabinet already unlocked.\n";
  return false;
 }
 if (!verifyCabinetCode(code, objectives)){
  cout << "Invalid code or missing clues (4, 2, 7)!\n";
  return false;
 }
 objectives[OBJ_CABINET_UNLOCKED]=true;
 applyScoreDelta(score, SCORE_CABINET_UNLOCK);

 int f=currentFloor - 1;
 int r=currentRoom - 1;
 int hasKey=0;
 for (int i=0; i < entityCount; i++){
  if (roomEntities[f][r][i] == ENT_CABINET_TRAIN_KEY){
   hasKey=1;
   break;
  }
 }
 if (hasKey == 0 && entityCount < MAX_ENTITIES_PER_ROOM){
  roomEntities[f][r][entityCount]=ENT_CABINET_TRAIN_KEY;
  entityCount++;
 }
 cout << "Cabinet unlocked with 427! (+30 Score) Now use 'collect ^' for Train Key.\n";
 return true;
}

bool checkEndConditions(int energy, int time, const bool objectives[NUM_OBJECTIVES]){
 if (objectives[OBJ_MISSION_WON]){
  return true;
 }
 if (energy <= 0 || time <= 0){
  return true;
 }
 return false;
}

void runSimulation(int& playerFloor, int& playerRoom,
                   int& energy, int& time, int& score,
                   char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount,
                   bool objectives[NUM_OBJECTIVES], int& emergencyTripsLeft,
                   char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR - 1],
                   char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
                   int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR]){
 char cmd[MAX_NAME_LEN];
 int running=1;
 int cardActivated=0;

 while (running == 1){
  if (cardActivated == 0 && hasItem(inventory, inventoryCount, ENT_EMERGENCY_CARD)){
   cardActivated=1;
   emergencyTripsLeft=3;
   cout << "Emergency Access Card active: 3 emergency Lift-2 trips available.\n";
  }

  renderDashboard(playerFloor, playerRoom, energy, time, score, inventory, inventoryCount, emergencyTripsLeft);
  cout << "Commands: move | inspect | collect | use | unlock | map | status | save | load | quit\n";
  cout << "> ";
  cin >> cmd;

  if (stringEquals(cmd, "move")){
   int toF=0;
   int toR=0;
   cout << "Enter target Floor (1-5) and Room (1-4): ";
   cin >> toF >> toR;
   handleMoveCommand(toF, toR, playerFloor, playerRoom, energy, time,
                     horizontalConn, inventory, inventoryCount, emergencyTripsLeft,
                     objectives[OBJ_LIFT2_ACTIVE]);
  }
  else if (stringEquals(cmd, "inspect")){
   handleInspectCommand(playerFloor, playerRoom, energy, time,
                        roomEntities, entityCounts[playerFloor - 1][playerRoom - 1],
                        objectives, score);
  }
  else if (stringEquals(cmd, "collect")){
   char sym=' ';
   cout << "Enter item symbol to collect: ";
   cin >> sym;
   handleCollectCommand(sym, playerFloor, playerRoom, energy, time, score,
                        roomEntities, entityCounts[playerFloor - 1][playerRoom - 1],
                        inventory, inventoryCount, objectives);
  }
  else if (stringEquals(cmd, "use")){
   char sym=' ';
   cout << "Enter item symbol to use (*, %, @, ^): ";
   cin >> sym;
   handleUseCommand(sym, playerFloor, playerRoom, energy, time, score,
                    inventory, inventoryCount, objectives);
  }
  else if (stringEquals(cmd, "unlock")){
   char code[MAX_NAME_LEN];
   cout << "Enter 3-digit cabinet code: ";
   cin >> code;
   handleUnlockCabinetCommand(code, playerFloor, playerRoom, objectives, score,
                              roomEntities, entityCounts[playerFloor - 1][playerRoom - 1]);
  }
  else if (stringEquals(cmd, "map")){
   renderAsciiBuilding(playerFloor, playerRoom);
  }
  else if (stringEquals(cmd, "status")){
   renderObjectivesChecklist(objectives);
  }
  else if (stringEquals(cmd, "save")){
   if (saveGameStateToFile("out/savegame.txt", playerFloor, playerRoom, energy, time, score,
                           inventory, inventoryCount, objectives, emergencyTripsLeft,
                           roomEntities, entityCounts)){
    cout << "Saved state to out/savegame.txt\n";
   }
   else {
    cout << "Error saving file!\n";
   }
  }
  else if (stringEquals(cmd, "load")){
   if (loadGameStateFromFile("out/savegame.txt", playerFloor, playerRoom, energy, time, score,
                             inventory, inventoryCount, objectives, emergencyTripsLeft,
                             roomEntities, entityCounts)){
    if (hasItem(inventory, inventoryCount, ENT_EMERGENCY_CARD)){
     cardActivated=1;
    }
    cout << "Loaded state from out/savegame.txt\n";
   }
   else {
    cout << "Error loading file!\n";
   }
  }
  else if (stringEquals(cmd, "quit")){
   running=0;
  }
  else {
   cout << "Unknown command.\n";
  }

  if (checkEndConditions(energy, time, objectives)){
   running=0;
  }
 }

 if (!objectives[OBJ_MISSION_WON]){
  objectives[OBJ_MISSION_FAILED]=true;
 }
 writeGameSummaryReport("out/game_summary.txt", score, energy, time, objectives, objectives[OBJ_MISSION_WON]);

 if (objectives[OBJ_MISSION_WON]){
  cout << "\n*** MISSION VICTORY! Final Score: " << score << "/520 ***\n";
 }
 else {
  cout << "\n*** MISSION DEFEAT! Final Score: " << score << "/520 ***\n";
 }
 cout << "Report written to out/game_summary.txt\n";
}