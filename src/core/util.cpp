#include "util.h"
#include <iostream>
using namespace std;

int clampInt(int val, int minVal, int maxVal){
 if (val < minVal){
  return minVal;
 }
 if (val > maxVal){
  return maxVal;
 }
 return val;
}

void trimWhitespace(char* str){
 if (str == 0){
  return;
 }
 int len=0;
 while (str[len] != '\0'){
  len++;
 }
 int start=0;
 while (start < len && (str[start] == ' ' || str[start] == '\t' || str[start] == '\r' || str[start] == '\n')){
  start++;
 }
 int end=len - 1;
 while (end >= start && (str[end] == ' ' || str[end] == '\t' || str[end] == '\r' || str[end] == '\n')){
  end--;
 }
 int out=0;
 for (int i=start; i <= end; i++){
  str[out]=str[i];
  out++;
 }
 str[out]='\0';
}

bool stringEquals(const char* a, const char* b){
 if (a == 0 || b == 0){
  return false;
 }
 int i=0;
 while (a[i] != '\0' && b[i] != '\0'){
  if (a[i] != b[i]){
   return false;
  }
  i++;
 }
 return a[i] == b[i];
}

void printHeader(const char* title){
 cout << "\n===========================================\n";
 cout << " " << title << "\n";
 cout << "===========================================\n";
}

void clearScreen(){
 cout << "\n\n";
}
