#include "aoclib.hpp"

#include <iostream>
#include <algorithm>
#include <string>
#include <cmath>
#include <unordered_map>
#include <unordered_set>
using namespace std;

vector<int> calculatePath(unordered_map<int, unordered_set<int>> &mappings, int start, int end){
  unordered_map<int, int> parents;
  unordered_set<int> visited = {start};
  vector<int> dq = {start};

  while(dq.size() > 0){
    vector<int> found;
    for(int i : dq){
      if(i == end){
        vector<int> path;
        int current = end;
        while(current != start){
          path.push_back(current);
          current = parents[current];
        }
        path.push_back(current);
        return path;
      }

      for(int neighbor : mappings[i]){
        if(auto search = visited.find(neighbor); search == visited.end()){
          visited.insert(neighbor);
          found.push_back(neighbor);
          parents[neighbor] = i;
        }
      }
    }

    dq = found;
  }

  return vector<int>();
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

  vector<int> corners;
  for(auto pair : mappings){
    if(pair.second.size() == 2){
      corners.push_back(pair.first);
    }
  }

  cout << calculatePath(mappings, corners[0], corners[1]).size() << endl;
  cout << calculatePath(mappings, corners[0], corners[2]).size() << endl;
  cout << calculatePath(mappings, corners[0], corners[3]).size() << endl;
  cout << endl;
  cout << calculatePath(mappings, 1, corners[0]).size() << endl;
  cout << calculatePath(mappings, 1, corners[1]).size() << endl;
  cout << calculatePath(mappings, 1, corners[2]).size() << endl;
  cout << calculatePath(mappings, 1, corners[3]).size() << endl;
  cout << endl;
  cout << calculatePath(mappings, 2, corners[0]).size() << endl;
  cout << calculatePath(mappings, 2, corners[1]).size() << endl;
  cout << calculatePath(mappings, 2, corners[2]).size() << endl;
  cout << calculatePath(mappings, 2, corners[3]).size() << endl;
  cout << endl;
  cout << calculatePath(mappings, 3, corners[0]).size() << endl;
  cout << calculatePath(mappings, 3, corners[1]).size() << endl;
  cout << calculatePath(mappings, 3, corners[2]).size() << endl;
  cout << calculatePath(mappings, 3, corners[3]).size() << endl;
  cout << endl;
  cout << calculatePath(mappings, corners[0], 2026).size() << endl;
  cout << calculatePath(mappings, corners[1], 2026).size() << endl;
  cout << calculatePath(mappings, corners[2], 2026).size() << endl;
  cout << calculatePath(mappings, corners[3], 2026).size() << endl;
  cout << endl;
  cout << calculatePath(mappings, 1, 2026).size() << endl;
  cout << calculatePath(mappings, 2, 2026).size() << endl;
  cout << calculatePath(mappings, 3, 2026).size() << endl;

  // 1 is top-left
  // 2 is bot-right
  // 3 is top-right
  // 4 is bot-left

  /*
  ok I was too lazy to solve this one with code so here's my calculation:
  (0,0) + (14, 26)

(0,40) + (14,-14)

(40,0) + (-26, 26)

(40, 40) + (-26, -14)


(0,0) + (27, 4)

(0, 40) + (27, -36)

(40,0) + (-13, 4)

(40, 40) + (-13, -36)

0,0 = 20, 26

(20,26) + (14,26) = (34, 52) -> answer
  */

  return 0;
}
