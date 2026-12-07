#include "aoclib.hpp"

#include <iostream>
#include <algorithm>
#include <string>
#include <cmath>
#include <unordered_map>
#include <unordered_set>
using namespace std;

int findDiagonal(const unordered_map<int, unordered_set<int>> &mappings, unordered_set<int> &seen, int current){
  int first, second;
  int pos = 0;
  for(int neighbor : mappings.at(current)){
    if(auto search = seen.find(neighbor); search != seen.end()) continue;
    if(pos == 0){
      first = neighbor;
      pos++;
    }else{
      second = neighbor;
    }
  }

  seen.insert(first);
  seen.insert(second);
  vector<int> firstConnections, secondConnections;
  for(int neighbor : mappings.at(first)){
    if(auto search = seen.find(neighbor); search != seen.end()) continue;
    firstConnections.push_back(neighbor);
  }

  for(int neighbor : mappings.at(second)){
    if(auto search = seen.find(neighbor); search != seen.end()) continue;
    secondConnections.push_back(neighbor);
  }

  for(int i = 0; i < firstConnections.size(); i++){
    for(int j = 0; j < secondConnections.size(); j++){
      if(firstConnections[i] == secondConnections[j]){
        seen.insert(firstConnections[i]);
        return firstConnections[i];
      }
    }
  }

  return -1;
}

int main(int argc, char **argv) {
  auto rawMappings = readLines("day6/assets/input6.txt");

  unordered_map<int, unordered_set<int>> mappings;
  for(auto line : rawMappings){
    auto pos = line.find('-');
    int key = stoi(line.substr(0, pos));
    string current = "";
    for(int i = pos+1; i < line.size(); i++){
      if(line[i] == ','){
        int parsedCurrent = stoi(current);
        mappings[key].insert(parsedCurrent);
        mappings[parsedCurrent].insert(key);
        current = "";
      }else{
        current += line[i];
      }
    }
    int parsedCurrent = stoi(current);
    mappings[key].insert(parsedCurrent);
    mappings[parsedCurrent].insert(key);
  }

  unordered_set<int> corners;
  for(auto pair : mappings){
    if(pair.second.size() == 2){
      corners.insert(pair.first);
    }
  }

  int walks = sqrt(mappings.size())/2;
  int diagonal;
  for(int i : corners){
    diagonal = i;
    break;
  }

  unordered_set<int> seen = {diagonal};
  for(int i = 0; i < walks; i++){
    diagonal = findDiagonal(mappings, seen, diagonal);
  }

  cout << "diagonal " << diagonal << endl;

  return 0;
}
