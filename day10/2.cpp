#include "aoclib.hpp"

#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <unordered_set>
#include <unordered_map>
using namespace std;

typedef struct Coord{
  int x;
  int y;

  bool operator==(const Coord& other) const {
    return x == other.x && y == other.y;
  }

  bool operator!=(const Coord& other) const {
    return x != other.x || y != other.y;
  }
} Coord;

typedef struct CoordHash{
    size_t operator()(const Coord& p) const {
      return std::hash<int>{}(p.x) ^
            (std::hash<int>{}(p.y) << 1);
    }
} CoordHash;

typedef struct WeightedDirection{
  char direction;
  int weight;

  bool operator<(const WeightedDirection& other) const {
    return weight < other.weight;
  }
} WeightedDirection;

vector<char> applyDirection(
  vector<vector<char>> &region,
  vector<vector<char>> &paths,
  vector<Coord> &positions,
  unordered_map<char, char> &oppositeDirections,
  char direction
){
  vector<char> appliedDirections;
  char opposite = oppositeDirections[direction];
  bool noMoves = true;
  for(int i = 0; i < positions.size(); i++){
    auto &position = positions[i];
    char decision = 'P';
    if(direction == 'R'){
      if(region[position.y][position.x + 1] == '#'){
        decision = '0';
      }else{
        position.x++;
      }
    }else if(direction == 'L'){
      if(region[position.y][position.x - 1] == '#'){
        decision = '0';
      }else{
        position.x--;
      }
    }else if(direction == 'D'){
      if(region[position.y+1][position.x] == '#'){
        decision = '0';
      }else{
        position.y++;
      }
    }else if(direction == 'U'){
      if(region[position.y-1][position.x] == '#'){
        decision = '0';
      }else{
        position.y--;
      }
    }

    if(decision == '0'){
      appliedDirections.push_back('0');
    }else{
      noMoves = false;
      if(paths[i].size() > 0 && direction == paths[i][paths[i].size()-1]){
        paths[i].pop_back();
        appliedDirections.push_back(direction);
      }else{
        paths[i].push_back(opposite);
        appliedDirections.push_back('A');
      }
    }
  }

  if(noMoves){
    return vector<char>();
  }
  return appliedDirections;
}

void revertDirection(
  vector<vector<char>> &paths,
  vector<Coord> &positions,
  vector<char> &appliedDirections,
  unordered_map<char, char> &oppositeDirections
){
  for(int i = 0; i < appliedDirections.size(); i++){
    char lastDirection;
    if(appliedDirections[i] == '0'){
      continue;
    }else if(appliedDirections[i] == 'A'){
      lastDirection = paths[i][paths[i].size()-1];
      paths[i].pop_back();
    }else{
      lastDirection = oppositeDirections[appliedDirections[i]];
      paths[i].push_back(appliedDirections[i]);
    }

    if(lastDirection == 'R'){
      positions[i].x++;
    }else if(lastDirection == 'L'){
      positions[i].x--;
    }else if(lastDirection == 'D'){
      positions[i].y++;
    }else{
      positions[i].y--;
    }
  }
}

vector<char> calculateDirectionWeights(vector<vector<char>> paths){
  unordered_map<char, int> positions = {
    {'R', 0},
    {'L', 1},
    {'U', 2},
    {'D', 3}
  };

  sort(paths.begin(), paths.end(), [](const vector<char> & a, const vector<char> & b){ return a.size() < b.size(); });
  vector<WeightedDirection> weights = {
    {'R', 0}, {'L', 0}, {'U', 0}, {'D', 0}
  };
  for(int i = 0; i < paths.size(); i++){
    for(int j = 0; j < paths[i].size(); j++){
      weights[positions[paths[i][j]]].weight += (i+1) * (j+1);
    }
  }

  sort(weights.begin(), weights.end(), [](const WeightedDirection & a, const WeightedDirection & b){ return b < a; });
  vector<char> sorted;
  for(auto weight : weights){
    sorted.push_back(weight.direction);
  }

  return sorted;
}

int _optimizePath(vector<vector<char>> &region, vector<vector<char>> &paths, vector<Coord> &positions, unordered_map<string, int> &bestDistances, int maxSteps, int step){
  if(step >= maxSteps){
    return maxSteps;
  }

  string currentPosition = "";
  for(auto position : positions){
    currentPosition += to_string(position.x) + "," + to_string(position.y) + "_";
  }
  if(auto search = bestDistances.find(currentPosition); search != bestDistances.end()){
    if(bestDistances[currentPosition] > step){
      bestDistances[currentPosition] = step;
    }else{
      return maxSteps;
    }
  }else{
    bestDistances[currentPosition] = step;
  }

  bool emptyPaths = true;
  for(auto path : paths){
    if(path.size() > 0){
      emptyPaths = false;
      break;
    }
  }
  if(emptyPaths){
    return step;
  }

  unordered_map<char, char> oppositeDirections = {
    {'R', 'L'},
    {'L', 'R'},
    {'U', 'D'},
    {'D', 'U'},
  };

  int lowest = maxSteps;
  auto weights = calculateDirectionWeights(paths);
  for(auto weight : weights){
    auto applied = applyDirection(region, paths, positions, oppositeDirections, weight);
    if(applied.size() > 0){
      lowest = min(lowest, _optimizePath(region, paths, positions, bestDistances, maxSteps, step+1));
      revertDirection(paths, positions, applied, oppositeDirections);
    }
  }

  return lowest;
}

int optimizePath(vector<vector<char>> &region, vector<vector<char>> &paths, vector<Coord> &positions, int maxSteps){
  unordered_map<string, int> bestDistances;
  return _optimizePath(region, paths, positions, bestDistances, maxSteps, 0);
}

vector<char> calculateRobot(vector<vector<char>> &region, Coord &start){
  unordered_map<Coord, Coord, CoordHash> parents;
  unordered_set<Coord, CoordHash> visited = {start};
  vector<Coord> dq = {start};

  while(dq.size() > 0){
    vector<Coord> found;
    for(auto coord : dq){
      if(region[coord.y][coord.x] == 'S'){
        vector<char> path;
        Coord current = coord;
        while(current != start){
          if(current.x > parents[current].x){
            path.push_back('R');
          }else if(current.x < parents[current].x){
            path.push_back('L');
          }else if(current.y < parents[current].y){
            path.push_back('U');
          }else{
            path.push_back('D');
          }
          current = parents[current];
        }
        return path;
      }

      auto searchTop = visited.find({coord.x, coord.y-1});
      if(coord.y > 0 && region[coord.y-1][coord.x] != '#' && searchTop == visited.end()){
        Coord next = {coord.x, coord.y-1};
        visited.insert(next);
        found.push_back(next);
        parents[next] = coord;
      }

      auto searchLeft = visited.find({coord.x-1, coord.y});
      if(coord.x > 0 && region[coord.y][coord.x-1] != '#' && searchLeft == visited.end()){
        Coord next = {coord.x-1, coord.y};
        visited.insert(next);
        found.push_back(next);
        parents[next] = coord;
      }

      auto searchRight = visited.find({coord.x+1, coord.y});
      if(coord.x < region[0].size()-1 && region[coord.y][coord.x+1] != '#' && searchRight == visited.end()){
        Coord next = {coord.x+1, coord.y};
        visited.insert(next);
        found.push_back(next);
        parents[next] = coord;
      }

      auto searchBottom = visited.find({coord.x, coord.y+1});
      if(coord.y < region.size()-1 && region[coord.y+1][coord.x] != '#' && searchBottom == visited.end()){
        Coord next = {coord.x, coord.y+1};
        visited.insert(next);
        found.push_back(next);
        parents[next] = coord;
      }
    }

    dq = found;
  }

  return vector<char>();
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

  vector<vector<char>> paths;
  int maxSteps = 0;
  for(auto coord : robotCoords){
    auto path = calculateRobot(region, coord);
    maxSteps += path.size();
    paths.push_back(path);
  }

  return optimizePath(region, paths, robotCoords, maxSteps);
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
    long value = calculateRegion(region);
    cout << "region of value " << value << endl;
    num *= value;
  }

  cout << num << endl;

  return 0;
}
