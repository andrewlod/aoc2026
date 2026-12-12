#include "aoclib.hpp"

#include <iostream>
#include <string>
#include <vector>
#include <cmath>
#include <unordered_map>
#include <queue>
using namespace std;

char getCharAt(
  unordered_map<string, unordered_map<string, vector<string>>> &maps,
  long x,
  long y
){
  int recursions = 9;
  auto size = maps["T"]["r"].size();
  int maxSize = pow(size, recursions+1);
  if(
    (x < 0) ||
    (y < 0) ||
    (x >= maxSize) ||
    (y >= maxSize)
  ){
    return '#';
  }

  vector<int> stackX;
  vector<int> stackY;

  for(int i = recursions; i >= 0; i--){
    stackX.push_back(x % size);
    stackY.push_back(y % size);
    x = floor((1.0 * x)/size);
    y = floor((1.0 * y)/size);
  }

  string currentRecursion = "T";
  for(int i = recursions; i > 0; i--){
    currentRecursion = maps[currentRecursion]["r"][stackY[i]][stackX[i]];
  }

  return maps[currentRecursion]["m"][stackY[0]][stackX[0]];
}

typedef struct Coord{
  long x;
  long y;

  bool operator==(const Coord& other) const {
      return x == other.x && y == other.y;
  }
} Coord;

struct CoordHash {
    size_t operator()(const Coord& c) const {
        return hash<int>{}(c.x) ^
               (hash<int>{}(c.y) << 1);
    }
};

typedef struct Node{
  Coord coord;
  long distanceFromStart;
  long estimatedDistanceToGoal;

  vector<Node> getNeighbors(unordered_map<string, unordered_map<string, vector<string>>> &maps){
    vector<Node> neighbors;
    int x = coord.x;
    int y = coord.y;
    if(getCharAt(maps, x-1, y) != '#'){
      neighbors.push_back({
        {x-1, y},
        distanceFromStart + 1,
        estimatedDistanceToGoal + 1
      });
    }

    if(getCharAt(maps, x+1, y) != '#'){
      neighbors.push_back({
        {x+1, y},
        distanceFromStart + 1,
        estimatedDistanceToGoal - 1
      });
    }

    if(getCharAt(maps, x, y-1) != '#'){
      neighbors.push_back({
        {x, y-1},
        distanceFromStart + 1,
        estimatedDistanceToGoal
      });
    }

    if(getCharAt(maps, x, y+1) != '#'){
      neighbors.push_back({
        {x, y+1},
        distanceFromStart + 1,
        estimatedDistanceToGoal
      });
    }

    return neighbors;
  }

  long f() const{
    return distanceFromStart + estimatedDistanceToGoal;
  }

  // Operator has to be inverted because priority_queue is max heap by default
  bool operator<(const Node& other) const {
      return f() > other.f();
  }
} Node;

long search(
  unordered_map<string, unordered_map<string, vector<string>>> &maps,
  int startX,
  int startY,
  long distanceToEnd
){
  Node first = {
    Coord{startX, startY},
    0L,
    distanceToEnd
  };

  unordered_map<Coord, Node, CoordHash> visited;
  priority_queue<Node> minHeap;
  minHeap.push(first);
  while(!minHeap.empty()){
    auto node = minHeap.top();
    minHeap.pop();

    if(node.estimatedDistanceToGoal < 100){
      cout << node.estimatedDistanceToGoal << endl;
    }

    if(node.estimatedDistanceToGoal == 0){
      return node.distanceFromStart;
    }

    if(auto search = visited.find(node.coord); search != visited.end()){
      if(node.distanceFromStart >= visited[node.coord].distanceFromStart){
        continue;
      }
    }
    visited[node.coord] = node;

    auto neighbors = node.getNeighbors(maps);
    for(auto neighbor : neighbors){
      minHeap.push(neighbor);
    }
  }

  return -1;
}

int main(int argc, char **argv) {
  auto lines = readLines("day12/assets/input12.txt");

  unordered_map<string, unordered_map<string, vector<string>>> maps;
  vector<string> currentMap;
  bool recursive = true;
  string room;
  for(auto line : lines){
    if(line.size() == 0) continue;

    if(auto search = line.find("Room"); search != string::npos){
      room = line.substr(6, line.size()-8);
      continue;
    }

    currentMap.push_back(line);
    if(currentMap.size() == line.size()){
      if(recursive){
        maps[room]["r"] = currentMap;
      }else{
        maps[room]["m"] = currentMap;
      }

      currentMap = vector<string>();
      recursive = !recursive;
    }
  }

  long size = maps["T"]["r"].size();
  long maxSize = pow(size, 10);
  long minPath = 9223372036854775807;
  cout << maxSize << endl;
  for(long i = 0; i < maxSize; i++){
    if(getCharAt(maps, 0, i) != '#'){
      long result = min(minPath, search(maps, 0, i, maxSize-1));
      if(result != -1){
        minPath = result;
        cout << "found new minPath = " << minPath << endl;
      }
    }

    if(i % (maxSize / 100) == 0){
      cout << ((1.0 * i) / maxSize) * 100 << "% " << i << endl;
    }
  }

  cout << minPath << endl;

  return 0;
}
