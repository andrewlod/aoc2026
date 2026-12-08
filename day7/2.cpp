#include "aoclib.hpp"

#include <iostream>
#include <algorithm>
#include <string>
#include <unordered_map>
using namespace std;

enum class CoordStatus {
  UNRESOLVED,
  RESOLVED
};

enum class CoordType {
  DIRECT,
  OFFSET,
  MIDPOINT
};

// There can be multiple statements about a single coord, so refactor this into a system of equations
typedef struct Coords{
  int x;
  int y;
  CoordStatus status;
  CoordType type;
  string relative;
  string relative2;
} Coords;

int main(int argc, char **argv) {
  auto rawCoords = readLines("day7/assets/input7.txt");

  unordered_map<string, Coords> coords;
  for(auto line : rawCoords){
    auto firstSpace = line.find(" ");
    string id = line.substr(0, firstSpace);
    if(auto search = coords.find(id); search != coords.end()){
      cout << id << endl;
    }
    if(contains(line, "is at")){
      auto isAt = line.find("is at");
      auto comma = line.find(",");
      string x = line.substr(isAt + 6, comma-isAt-6);
      string y = line.substr(comma+1,line.size()-comma);
      coords[id] = {
        stoi(x),
        stoi(y),
        CoordStatus::RESOLVED,
        CoordType::DIRECT
      };
    }else if(contains(line, "from")){
      auto is = line.find("is");
      auto comma = line.find(",");
      auto from = line.find("from");
      string x = line.substr(is + 3, comma-is-3);
      string y = line.substr(comma+1,from-comma-1);
      string relative = line.substr(from+5, line.size()-from-5);
      coords[id] = {
        stoi(x),
        stoi(y),
        CoordStatus::UNRESOLVED,
        CoordType::OFFSET,
        relative
      };
    }else if(contains(line, "is between")){
      auto isBetween = line.find("is between");
      auto andPos = line.find("and");
      string relative = line.substr(isBetween+11, andPos-isBetween-12);
      string relative2 = line.substr(andPos+4, line.size()-andPos-4);
      coords[id] = {
        -1,
        -1,
        CoordStatus::UNRESOLVED,
        CoordType::MIDPOINT,
        relative, relative2
      };
    }
  }

  while(coords["X"].status == CoordStatus::UNRESOLVED){
    for(auto &pair : coords){
      Coords &coord = pair.second;
      if(coord.status == CoordStatus::RESOLVED) continue;

      if(coord.type == CoordType::OFFSET){
        auto relative = coords[coord.relative];
        if(relative.status == CoordStatus::UNRESOLVED) continue;

        coord.x += relative.x;
        coord.y += relative.y;
        coord.status = CoordStatus::RESOLVED;
      }else if(coord.type == CoordType::MIDPOINT){
        auto relative = coords[coord.relative];
        auto relative2 = coords[coord.relative2];

        if(relative.status == CoordStatus::UNRESOLVED || relative2.status == CoordStatus::UNRESOLVED) continue;

        coord.x = (relative.x + relative2.x) / 2;
        coord.y = (relative.y + relative2.y) / 2;
        coord.status = CoordStatus::RESOLVED;
      }
    }
  }

  cout << "(" << coords["X"].x << ", " << coords["X"].y << ")" << endl;

  return 0;
}
