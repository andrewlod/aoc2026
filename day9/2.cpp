#include "aoclib.hpp"

#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>
#include <unordered_set>
using namespace std;

enum class EdgeStatus{
  UNKNOWN,
  BLOCKED,
  CONNECTABLE
};

typedef struct Coord{
  int x;
  int y;

  bool operator==(const Coord& other) const {
    return x == other.x && y == other.y;
  }
} Coord;

typedef struct CoordProbabilities{
  Coord coord;
  vector<char> possiblePieces;
} CoordProbabilities;

typedef struct CoordHash{
    size_t operator()(const Coord& p) const {
      return std::hash<int>{}(p.x) ^
            (std::hash<int>{}(p.y) << 1);
    }
} CoordHash;

bool testAndPlacePiece(vector<vector<char>> &grid, int x, int y){
  if(grid[y][x] != '.') return false;

  EdgeStatus top, left, right, bottom;
  char start = grid[y][x];

  if(y == 0 || grid[y-1][x] == '#' || grid[y-1][x] == '-' || grid[y-1][x] == 'L' || grid[y-1][x] == 'J'){
    top = EdgeStatus::BLOCKED;
  }else if(grid[y-1][x] == '.'){
    top = EdgeStatus::UNKNOWN;
  }else{
    top = EdgeStatus::CONNECTABLE;
  }

  if(x == 0 || grid[y][x-1] == '#' || grid[y][x-1] == '|' || grid[y][x-1] == 'J' || grid[y][x-1] == '7'){
    left = EdgeStatus::BLOCKED;
  }else if(grid[y][x-1] == '.'){
    left = EdgeStatus::UNKNOWN;
  }else{
    left = EdgeStatus::CONNECTABLE;
  }

  if(x == grid[0].size() - 1 || grid[y][x+1] == '#' || grid[y][x+1] == '|' || grid[y][x+1] == 'L' || grid[y][x+1] == 'F'){
    right = EdgeStatus::BLOCKED;
  }else if(grid[y][x+1] == '.'){
    right = EdgeStatus::UNKNOWN;
  }else{
    right = EdgeStatus::CONNECTABLE;
  }

  if(y == grid.size() - 1 || grid[y+1][x] == '#' || grid[y+1][x] == '-' || grid[y+1][x] == 'F' || grid[y+1][x] == '7'){
    bottom = EdgeStatus::BLOCKED;
  }else if(grid[y+1][x] == '.'){
    bottom = EdgeStatus::UNKNOWN;
  }else{
    bottom = EdgeStatus::CONNECTABLE;
  }

  if(
    (top == EdgeStatus::BLOCKED && left == EdgeStatus::BLOCKED) ||
    (bottom == EdgeStatus::CONNECTABLE && right == EdgeStatus::CONNECTABLE)
  ){
    grid[y][x] = 'F';
  }else if(
    (bottom == EdgeStatus::BLOCKED && left == EdgeStatus::BLOCKED) ||
    (top == EdgeStatus::CONNECTABLE && right == EdgeStatus::CONNECTABLE)
  ){
    grid[y][x] = 'L';
  }else if(
    (top == EdgeStatus::BLOCKED && right == EdgeStatus::BLOCKED) ||
    (bottom == EdgeStatus::CONNECTABLE && left == EdgeStatus::CONNECTABLE)
  ){
    grid[y][x] = '7';
  }else if(
    (bottom == EdgeStatus::BLOCKED && right == EdgeStatus::BLOCKED) ||
    (top == EdgeStatus::CONNECTABLE && left == EdgeStatus::CONNECTABLE)
  ){
    grid[y][x] = 'J';
  }else if(
    (top == EdgeStatus::BLOCKED && bottom == EdgeStatus::BLOCKED) ||
    (left == EdgeStatus::CONNECTABLE && right == EdgeStatus::CONNECTABLE)
  ){
    grid[y][x] = '-';
  }else if(
    (left == EdgeStatus::BLOCKED && right == EdgeStatus::BLOCKED) ||
    (top == EdgeStatus::CONNECTABLE && bottom == EdgeStatus::CONNECTABLE)
  ){
    grid[y][x] = '|';
  }

  return start != grid[y][x];
}

char getOppositeDirection(char direction){
  unordered_map<char, char> opposites = {
    {'t', 'b'},
    {'l', 'r'},
    {'r', 'l'},
    {'b', 't'}
  };

  return opposites[direction];
}

bool searchClosedCircuit(
  vector<vector<char>> &grid,
  unordered_map<char, vector<char>> &directions,
  unordered_set<Coord, CoordHash> &visited,
  int x,
  int y,
  char lastDirection
){
  if(grid[y][x] == '.'){
    return false;
  }
  if(auto search = visited.find({x, y}); search != visited.end()){
    return true;
  }

  visited.insert({x, y});
  char direction;
  for(char c : directions[grid[y][x]]){
    if(c == getOppositeDirection(lastDirection)) continue;

    direction = c;
  }
  int nextX, nextY;
  if(direction == 't'){
    nextX = x;
    nextY = y-1;
  }else if(direction == 'l'){
    nextX = x-1;
    nextY = y;
  }else if(direction == 'r'){
    nextX = x+1;
    nextY = y;
  }else{
    nextX = x;
    nextY = y+1;
  }

  return searchClosedCircuit(grid, directions, visited, nextX, nextY, direction);
}

bool isClosedCircuit(vector<vector<char>> &grid, int x, int y){
  int gridSize = grid.size() * grid[0].size();
  unordered_set<Coord, CoordHash> visited;

  unordered_map<char, vector<char>> directions = {
    {'|', {'t', 'b'}},
    {'-', {'l', 'r'}},
    {'F', {'r', 'b'}},
    {'7', {'l', 'b'}},
    {'L', {'t', 'r'}},
    {'J', {'t', 'l'}}
  };

  bool closed = searchClosedCircuit(grid, directions, visited, x, y, directions[grid[y][x]][0]);
  return closed;
}

void intersectPossibility(
  unordered_map<char, unordered_map<char, vector<char>>> &compatiblePieces,
  vector<vector<char>> &grid,
  CoordProbabilities &probability,
  int compareX,
  int compareY,
  char direction
){
  vector<char> compareSet;
  if(compareX < 0){
    compareSet = compatiblePieces['|']['r'];
  }else if(compareY < 0){
    compareSet = compatiblePieces['-']['b'];
  }else if(compareX >= grid[0].size()){
    compareSet = compatiblePieces['|']['l'];
  }else if(compareY >= grid.size()){
    compareSet = compatiblePieces['-']['t'];
  }else{
    if(grid[compareY][compareX] == '.'){
      return;
    }
    compareSet = compatiblePieces[grid[compareY][compareX]][direction];
  }

  probability.possiblePieces = intersection(probability.possiblePieces, compareSet);
}

void narrowDownPossibilities(
  unordered_map<char, unordered_map<char, vector<char>>> &compatiblePieces,
  vector<vector<char>> &grid,
  vector<CoordProbabilities> &possibilities
){
  for(auto &probability : possibilities){
    intersectPossibility(compatiblePieces, grid, probability, probability.coord.x-1, probability.coord.y, 'r');
    intersectPossibility(compatiblePieces, grid, probability, probability.coord.x+1, probability.coord.y, 'l');
    intersectPossibility(compatiblePieces, grid, probability, probability.coord.x, probability.coord.y-1, 'b');
    intersectPossibility(compatiblePieces, grid, probability, probability.coord.x, probability.coord.y+1, 't');
  }
}

bool fitsNeighbors(
  vector<vector<char>> &grid,
  unordered_map<char, unordered_map<char, vector<char>>> &compatiblePieces,
  int x,
  int y,
  char piece
){
  if(
    (x > 0 && !vectorContains(compatiblePieces[grid[y][x-1]]['r'], piece)) ||
    (y > 0 && !vectorContains(compatiblePieces[grid[y-1][x]]['b'], piece)) ||
    (x < grid[0].size()-1 && grid[y][x+1] != '.' && !vectorContains(compatiblePieces[grid[y][x+1]]['l'], piece)) ||
    (y < grid.size()-1 && grid[y+1][x] != '.' && !vectorContains(compatiblePieces[grid[y+1][x]]['t'], piece)) ||
    (x == 0 && !vectorContains(compatiblePieces['#']['r'], piece)) ||
    (y == 0 && !vectorContains(compatiblePieces['#']['b'], piece)) ||
    (x == grid[0].size()-1 && !vectorContains(compatiblePieces['#']['l'], piece)) ||
    (y == grid.size()-1 && !vectorContains(compatiblePieces['#']['t'], piece))
  ){
    return false;
  }

  return true;
}

bool backtrackProbabilities(
  vector<vector<char>> &grid,
  unordered_map<char, unordered_map<char, vector<char>>> &compatiblePieces,
  vector<CoordProbabilities> &probabilities,
  int idx
){
  cout << ((idx * 1.0) / probabilities.size())*100.0 << "%" << endl;
  if(idx >= probabilities.size()){
    return true;
  }

  auto probability = probabilities[idx];

  for(char piece : probability.possiblePieces){
    if(!fitsNeighbors(grid, compatiblePieces, probability.coord.x, probability.coord.y, piece)){
      continue;
    }

    grid[probability.coord.y][probability.coord.x] = piece;
    if(isClosedCircuit(grid, probability.coord.x, probability.coord.y) && idx < probabilities.size()-1){
      grid[probability.coord.y][probability.coord.x] = '.';
      continue;
    }

    if(backtrackProbabilities(grid, compatiblePieces, probabilities, idx+1)){
      return true;
    }

    grid[probability.coord.y][probability.coord.x] = '.';
  }

  return false;
}

void completeGrid(vector<vector<char>> &grid){
  unordered_map<char, unordered_map<char, vector<char>>> compatiblePieces = {
    {
      '|', {
        {'t', {'F', '7', '|'}},
        {'l', {'|', '7', 'J'}},
        {'r', {'|', 'F', 'L'}},
        {'b', {'L', 'J', '|'}},
      }
    },
    {
      '-', {
        {'t', {'-', 'J', 'L'}},
        {'l', {'F', 'L', '-'}},
        {'r', {'7', 'J', '-'}},
        {'b', {'-', 'F', '7'}},
      }
    },
    {
      'F', {
        {'t', {'-', 'J', 'L'}},
        {'l', {'|', '7', 'J'}},
        {'r', {'7', 'J', '-'}},
        {'b', {'L', 'J', '|'}},
      }
    },
    {
      '7', {
        {'t', {'-', 'J', 'L'}},
        {'l', {'F', 'L', '-'}},
        {'r', {'|', 'F', 'L'}},
        {'b', {'L', 'J', '|'}},
      }
    },
    {
      'L', {
        {'t', {'F', '7', '|'}},
        {'l', {'|', '7', 'J'}},
        {'r', {'7', 'J', '-'}},
        {'b', {'-', 'F', '7'}},
      }
    },
    {
      'J', {
        {'t', {'F', '7', '|'}},
        {'l', {'F', 'L', '-'}},
        {'r', {'|', 'F', 'L'}},
        {'b', {'-', 'F', '7'}},
      }
    },
    {
      '#', {
        {'t', {'-', 'J', 'L'}},
        {'l', {'|', '7', 'J'}},
        {'r', {'|', 'F', 'L'}},
        {'b', {'-', 'F', '7'}},
      }
    }
  };

  vector<CoordProbabilities> probabilities;
  for(int i = 0; i < grid.size(); i++){
    for(int j = 0; j < grid[0].size(); j++){
      if(grid[i][j] == '.'){
        probabilities.push_back({
          {j, i},
          {'|', '-', 'F', '7', 'L', 'J'}
        });
      }
    }
  }

  narrowDownPossibilities(compatiblePieces, grid, probabilities);

  for(auto probability : probabilities){
    cout << probability.coord.x << "," << probability.coord.y;
    for(auto c : probability.possiblePieces){
      cout << "\t" << c;
    }
    cout << endl;
  }

  cout << backtrackProbabilities(grid, compatiblePieces, probabilities, 0) << endl;
}

int main(int argc, char **argv) {
  auto lines = readLines("day9/assets/input9.txt");

  vector<vector<char>> grid;
  for(auto line : lines){
    vector<char> vec;
    for(auto c : line){
      vec.push_back(c);
    }

    grid.push_back(vec);
  }

  bool changed = true;
  while(changed){
    changed = false;
    for(int i = 0; i < grid.size(); i++){
      for(int j = 0; j < grid[0].size(); j++){
        if(testAndPlacePiece(grid, j, i)){
          changed = true;
        }
      }
    }
  }

  completeGrid(grid);

  for(auto line : grid){
    for(char c : line){
      cout << c;
    }
    cout << endl;
  }

  unordered_map<char, long> costs = {
    {'|', 2},
    {'-', 3},
    {'F', 5},
    {'7', 7},
    {'L', 11},
    {'J', 13}
  };

  long sum = 0;
  for(int i = 0; i < grid.size(); i++){
    for(int j = 0; j < grid[0].size(); j++){
      if(auto search = costs.find(grid[i][j]); search != costs.end()){
        sum += (1 + i + j*1000) * costs[grid[i][j]];
      }
    }
  }

  cout << sum << endl;

  return 0;
}
