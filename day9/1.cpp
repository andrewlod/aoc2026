#include "aoclib.hpp"

#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>
using namespace std;

enum class EdgeStatus{
  UNKNOWN,
  BLOCKED,
  CONNECTABLE
};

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
