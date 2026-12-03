#include "aoclib.hpp"

#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

// Assumes grid[y][x] is '#'
int checkSquares(vector<string> &grid, unsigned int x, unsigned int y) {
  int found = 0;
  unsigned int sizeX = grid[0].size();
  unsigned int sizeY = grid.size();
  unsigned int startSize = 1;
  unsigned int endSize = min(sizeY-y-1, sizeX-x-1);
  unsigned int maxRotation = min(sizeY-y-1, x);

  for(unsigned int i = startSize; i <= endSize; i++) {
    for(unsigned int j = 0; j <= maxRotation; j++){
      if(y+i+j >= sizeY || y-j < 0 || x-j < 0) continue;
      if(
        grid[y+i][x-j] == '#' &&
        grid[y+j][x+i] == '#' &&
        grid[y+i+j][x+i-j] == '#'
      ){
        found++;
      }
    }
  }

  return found;
}

int main(int argc, char **argv) {
  auto grid = readLines("day3/assets/input3.txt");

  int found = 0;

  for(unsigned int i = 0; i < grid.size(); i++){
    for(unsigned int j = 0; j < grid[i].size(); j++){
      if(grid[i][j] == '#'){
        found += checkSquares(grid, j, i);
      }
    }
  }

  cout << found << endl;

  return 0;
}
