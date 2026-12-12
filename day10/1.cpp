#include "aoclib.hpp"

#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <unordered_set>
using namespace std;

typedef struct Coord{
  int x;
  int y;

  bool operator==(const Coord& other) const {
    return x == other.x && y == other.y;
  }
} Coord;

typedef struct CoordHash{
    size_t operator()(const Coord& p) const {
      return std::hash<int>{}(p.x) ^
            (std::hash<int>{}(p.y) << 1);
    }
} CoordHash;

long calculateRobot(vector<vector<char>> &region, Coord &start){
  long distance = 0;
  unordered_set<Coord, CoordHash> visited = {start};
  vector<Coord> dq = {start};

  while(dq.size() > 0){
    vector<Coord> found;
    for(auto coord : dq){
      if(region[coord.y][coord.x] == 'S'){
        return distance;
      }

      auto searchTop = visited.find({coord.x, coord.y-1});
      if(coord.y > 0 && region[coord.y-1][coord.x] != '#' && searchTop == visited.end()){
        Coord next = {coord.x, coord.y-1};
        visited.insert(next);
        found.push_back(next);
      }

      auto searchLeft = visited.find({coord.x-1, coord.y});
      if(coord.x > 0 && region[coord.y][coord.x-1] != '#' && searchLeft == visited.end()){
        Coord next = {coord.x-1, coord.y};
        visited.insert(next);
        found.push_back(next);
      }

      auto searchRight = visited.find({coord.x+1, coord.y});
      if(coord.x < region[0].size()-1 && region[coord.y][coord.x+1] != '#' && searchRight == visited.end()){
        Coord next = {coord.x+1, coord.y};
        visited.insert(next);
        found.push_back(next);
      }

      auto searchBottom = visited.find({coord.x, coord.y+1});
      if(coord.y < region.size()-1 && region[coord.y+1][coord.x] != '#' && searchBottom == visited.end()){
        Coord next = {coord.x, coord.y+1};
        visited.insert(next);
        found.push_back(next);
      }
    }

    dq = found;
    distance++;
  }

  return -1;
}

long calculateRegion(vector<vector<char>> &region){
  vector<Coord> robotCoords;
  for(int i = 0; i < region.size(); i++){
    int last = 0;
    auto found = find(region[i].begin() + last, region[i].end(), '@');
    while(found != region[i].end()){
      int idx = found - region[i].begin();
      robotCoords.push_back({idx, i});
      last = idx + 1;
      found = find(region[i].begin() + last, region[i].end(), '@');
    }
  }

  long sum = 0;
  for(auto coord : robotCoords){
    sum += calculateRobot(region, coord);
  }

  return sum;

}

int main(int argc, char **argv) {
  auto lines = readLines("day10/assets/input10.txt");

  vector<vector<vector<char>>> regions;
  vector<vector<char>> currentRegion;
  for(auto line : lines){
    if(line.size() == 0){
      regions.push_back(currentRegion);
      currentRegion = vector<vector<char>>();
      continue;
    }

    vector<char> vec;
    for(auto c : line){
      vec.push_back(c);
    }

    currentRegion.push_back(vec);
  }
  if(currentRegion.size() > 0){
    regions.push_back(currentRegion);
  }

  long num = 1;
  for(auto region : regions){
    num *= calculateRegion(region);
  }

  cout << num << endl;

  return 0;
}
