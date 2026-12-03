#include "aoclib.hpp"

#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

// Assumes grid[y][x] is '#'
int checkSquares(vector<string> &grid, unsigned int x, unsigned int y) {
  int found = 0;
  unsigned int startSize = 1;
  unsigned int endSize = min(grid.size()-y-1, grid[0].size()-x-1);
  for(unsigned int i = startSize; i <= endSize; i++) {
    if(
      grid[y+i][x] == '#' &&
      grid[y][x+i] == '#' &&
      grid[y+i][x+i] == '#'
    ){
      found++;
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
