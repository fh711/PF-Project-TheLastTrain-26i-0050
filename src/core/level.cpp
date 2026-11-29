
#include "level.h"
#include "util.h"
#include <fstream>
#include <iostream>
#include <cstring>
using namespace std;

static int isEntitySymbol(char ch){
 if(ch==ENT_MASTER_KEY || ch==ENT_ENERGY_PACK || ch==ENT_EMERGENCY_TOOLKIT ||
    ch==ENT_CLUE_4 || ch==ENT_FUSE || ch==ENT_CAT || ch==ENT_CONTROL_PANEL ||
    ch==ENT_LIFT_PASS || ch==ENT_PASSENGER || ch==ENT_MEDICAL_KIT ||
    ch==ENT_EMERGENCY_CARD || ch==ENT_CLUE_2 || ch==ENT_CLUE_7 ||
    ch==ENT_CABINET_TRAIN_KEY || ch==ENT_CAT_CARRIER || ch==ENT_OBSERVATION_TOKEN){
  return 1;
 }
 return 0;
}

static int parseYesNo(const char* val){
 if(stringEquals(val,"YES") || stringEquals(val,"TRUE") || stringEquals(val,"1")){
  return 1;
 }
 return 0;
}

static int parseNonNegInt(const char* val,int fallback){
 int i=0;
 while(val[i]==' ' || val[i]=='\t'){
  i++;
 }
 if(val[i]<'0' || val[i]>'9'){
  return fallback;
 }
 int num=0;
 while(val[i]>='0' && val[i]<='9'){
  num=num*10+(val[i]-'0');
  i++;
 }
 return num;
}

bool loadBuildingMap(const char* filename,char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR-1],char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR]){
 for(int f=0;f<NUM_FLOORS;f++){
  for(int c=0;c<ROOMS_PER_FLOOR-1;c++){
   horizontalConn[f][c]=CONN_NONE;
  }
  for(int r=0;r<ROOMS_PER_FLOOR;r++){
   entityCounts[f][r]=0;
   for(int e=0;e<MAX_ENTITIES_PER_ROOM;e++){
    roomEntities[f][r][e]=ENT_NONE;
   }
  }
 }

 ifstream fin(filename);
 if(!fin.is_open()){
  return false;
 }

 char line[MAX_LINE_LEN];
 int floorCount=0;

 while(fin.getline(line,MAX_LINE_LEN)){
  int length=strlen(line);
  int roomPos[ROOMS_PER_FLOOR];
  int roomCount=0;
  int floorNum=0;

  for(int i=0;i+4<length;i++){
   if(line[i]=='F' && line[i+1]>='1' && line[i+1]<='5' &&
      line[i+2]=='-' && line[i+3]=='R' &&
      line[i+4]>='1' && line[i+4]<='4'){
    int f=line[i+1]-'0';

    if(floorNum==0){
     floorNum=f;
    }
    if(f==floorNum && roomCount<ROOMS_PER_FLOOR){
     roomPos[roomCount]=i;
     roomCount++;
    }
   }
  }

  if(roomCount==ROOMS_PER_FLOOR){
   int f=floorNum-1;
   floorCount++;

   for(int r=0;r<ROOMS_PER_FLOOR-1;r++){
    int start=roomPos[r]+5;
    int end=roomPos[r+1];
    char conn=CONN_NONE;

    for(int j=start;j<end;j++){
     if(line[j]=='D' || line[j]=='W' || line[j]=='#'){
      conn=line[j];
      break;
     }
     if(line[j]=='L' && (j+1>=length || line[j+1]<'0' || line[j+1]>'9')){
      conn=CONN_LOCKED_DOOR;
      break;
     }
    }
    horizontalConn[f][r]=conn;
   }

   if(fin.getline(line,MAX_LINE_LEN)){
    length=strlen(line);
    int barPos[12];
    int barCount=0;

    for(int i=0;i<length && barCount<12;i++){
     if(line[i]=='|'){
      barPos[barCount]=i;
      barCount++;
     }
    }

    if(barCount>=5){
     int firstBar=0;
     if(barCount>=6){
      firstBar=1;
     }

     for(int r=0;r<ROOMS_PER_FLOOR;r++){
      int left=barPos[firstBar+r]+1;
      int right=barPos[firstBar+r+1];

      for(int k=left;k<right;k++){
       if(isEntitySymbol(line[k])){
        int count=entityCounts[f][r];

        if(count<MAX_ENTITIES_PER_ROOM){
         roomEntities[f][r][count]=line[k];
         entityCounts[f][r]++;
        }

        if(f==0 && r==3 && line[k]==ENT_ENERGY_PACK){
         count=entityCounts[f][r];
         if(count<MAX_ENTITIES_PER_ROOM){
          roomEntities[f][r][count]=ENT_ENERGY_PACK;
          entityCounts[f][r]++;
         }
        }
       }
      }
     }
    }
   }
  }
 }

 fin.close();
 return floorCount==NUM_FLOORS;
}

bool loadInitialState(const char* filename,int& playerFloor,int& playerRoom,int& energy,int& time,int& score,char inventory[MAX_INVENTORY_CAPACITY],int& inventoryCount,bool objectives[NUM_OBJECTIVES],int& emergencyTripsLeft){
 ifstream fin(filename);
 if(!fin.is_open()){
  return false;
 }

 playerFloor=1;
 playerRoom=1;
 energy=INITIAL_ENERGY;
 time=INITIAL_TIME;
 score=INITIAL_SCORE;
 inventoryCount=0;
 emergencyTripsLeft=0;

 for(int i=0;i<MAX_INVENTORY_CAPACITY;i++){
  inventory[i]=ENT_NONE;
 }
 for(int i=0;i<NUM_OBJECTIVES;i++){
  objectives[i]=false;
 }

 char line[MAX_LINE_LEN];
 int askPlayer=0;

 while(fin.getline(line,MAX_LINE_LEN)){
  trimWhitespace(line);

  if(line[0]=='\0'){
   continue;
  }

  int colon=-1;
  for(int i=0;line[i]!='\0';i++){
   if(line[i]==':'){
    colon=i;
    break;
   }
  }

  if(colon==-1){
   continue;
  }

  line[colon]='\0';
  char* key=line;
  char* val=line+colon+1;

  trimWhitespace(key);
  trimWhitespace(val);

  if(stringEquals(key,"START_ROOM")){
   if(stringEquals(val,"PLAYER_SELECTS")){
    askPlayer=1;
   }
   else if(strlen(val)==5 && val[0]=='F' &&
           val[1]>='1' && val[1]<='5' &&
           val[2]=='-' && val[3]=='R' &&
           val[4]>='1' && val[4]<='4'){
    playerFloor=val[1]-'0';
    playerRoom=val[4]-'0';
   }
  }
  else if(stringEquals(key,"INITIAL_ENERGY")){
   energy=clampInt(parseNonNegInt(val,INITIAL_ENERGY),0,MAX_ENERGY);
  }
  else if(stringEquals(key,"INITIAL_TIME")){
   time=clampInt(parseNonNegInt(val,INITIAL_TIME),0,MAX_TIME);
  }
  else if(stringEquals(key,"INITIAL_SCORE")){
   score=parseNonNegInt(val,INITIAL_SCORE);
  }
  else if(stringEquals(key,"EMERGENCY_TRIPS")){
   emergencyTripsLeft=parseNonNegInt(val,0);
  }
  else if(stringEquals(key,"INITIAL_INVENTORY")){
   if(!stringEquals(val,"NONE") && !stringEquals(val,"EMPTY")){
    for(int i=0;val[i]!='\0';i++){
     if(isEntitySymbol(val[i]) && inventoryCount<MAX_INVENTORY_CAPACITY){
      inventory[inventoryCount]=val[i];
      inventoryCount++;
     }
    }
   }
  }
  else if(stringEquals(key,"PASSENGER_RESCUED")){
   objectives[OBJ_PASSENGER_RESCUED]=parseYesNo(val);
  }
  else if(stringEquals(key,"CAT_RESCUED")){
   objectives[OBJ_CAT_SECURED]=parseYesNo(val);
  }
  else if(stringEquals(key,"CABINET_UNLOCKED")){
   objectives[OBJ_CABINET_UNLOCKED]=parseYesNo(val);
  }
  else if(stringEquals(key,"TRAIN_KEY_COLLECTED")){
   objectives[OBJ_TRAIN_KEY]=parseYesNo(val);
  }
  else if(stringEquals(key,"FUSE_INSTALLED")){
   objectives[OBJ_FUSE_INSTALLED]=parseYesNo(val);
  }
  else if(stringEquals(key,"LIFT_PASS_COLLECTED")){
   objectives[OBJ_LIFT_PASS]=parseYesNo(val);
  }
  else if(stringEquals(key,"TRAIN_PREPARED")){
   objectives[OBJ_TRAIN_PREPARED]=parseYesNo(val);
  }
 }

 fin.close();

 if(objectives[OBJ_FUSE_INSTALLED] && objectives[OBJ_LIFT_PASS]){
  objectives[OBJ_LIFT2_ACTIVE]=true;
 }

 if(askPlayer==1){
  int ok=0;
  while(ok==0){
   cout<<"Select starting floor (1-5): ";
   cin>>playerFloor;
   cout<<"Select starting room (1-4): ";
   cin>>playerRoom;

   if(playerFloor>=1 && playerFloor<=NUM_FLOORS &&
      playerRoom>=1 && playerRoom<=ROOMS_PER_FLOOR){
    ok=1;
   }
   else{
    cout<<"Invalid room! Enter Floor 1-5 and Room 1-4.\n";
   }
  }
 }

 return true;
}

bool validateStartingRoom(int startFloor,int startRoom,const char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR-1]){
 if(startFloor<1 || startFloor>NUM_FLOORS ||
    startRoom<1 || startRoom>ROOMS_PER_FLOOR){
  return false;
 }

 int f=startFloor-1;
 int r=startRoom-1;
 int hasLink=0;

 if(r>0 && horizontalConn[f][r-1]!=CONN_NONE &&
    horizontalConn[f][r-1]!=CONN_SOLID_WALL){
  hasLink=1;
 }

 if(r<ROOMS_PER_FLOOR-1 && horizontalConn[f][r]!=CONN_NONE &&
    horizontalConn[f][r]!=CONN_SOLID_WALL){
  hasLink=1;
 }

 if(startRoom==1){
  hasLink=1;
 }

 if((startFloor==1 || startFloor==2) &&
    (startRoom==2 || startRoom==3)){
  hasLink=1;
 }

 if(startRoom==4 &&
    (startFloor==2 || startFloor==4 || startFloor==5)){
  hasLink=1;
 }

 return hasLink==1;
}

const char* getEntityName(char entitySymbol){
 if(entitySymbol==ENT_MASTER_KEY){
  return "Master Key (<)";
 }
 if(entitySymbol==ENT_ENERGY_PACK){
  return "Energy Pack";
 }
 if(entitySymbol==ENT_EMERGENCY_TOOLKIT){
  return "Emergency Toolkit (\\)";
 }
 if(entitySymbol==ENT_CLUE_4){
  return "Clue Digit 4 (4)";
 }
 if(entitySymbol==ENT_FUSE){
  return "Fuse (*)";
 }
 if(entitySymbol==ENT_CAT){
  return "Stranded Cat (~)";
 }
 if(entitySymbol==ENT_CONTROL_PANEL){
  return "Control Panel (;)";
 }
 if(entitySymbol==ENT_LIFT_PASS){
  return "Lift Pass";
 }
 if(entitySymbol==ENT_PASSENGER){
  return "Injured Passenger (!)";
 }
 if(entitySymbol==ENT_MEDICAL_KIT){
  return "Medical Kit (%)";
 }
 if(entitySymbol==ENT_EMERGENCY_CARD){
  return "Emergency Access Card ($)";
 }
 if(entitySymbol==ENT_CLUE_2){
  return "Clue Digit 2 (2)";
 }
 if(entitySymbol==ENT_CLUE_7){
  return "Clue Digit 7 (7)";
 }
 if(entitySymbol==ENT_CABINET_TRAIN_KEY){
  return "Security Cabinet / Train Key (^)";
 }
 if(entitySymbol==ENT_CAT_CARRIER){
  return "Cat Carrier (@)";
 }
 if(entitySymbol==ENT_OBSERVATION_TOKEN){
  return "Observation Token (&)";
 }
 return "Unknown";
}