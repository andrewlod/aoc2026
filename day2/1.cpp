#include "aoclib.hpp"

#include <iostream>
#include <string>
#include <unordered_map>
using namespace std;

int calculateDistance(unordered_map<char, int> &positions, char start, char end) {
  if(start == end) return 6;
  return (positions[end] + 6 - positions[start]) % 6;
}

int main(int argc, char **argv) {
  auto sequence = "r" + readString("day2/assets/input2.txt");

  unordered_map<char, int> positions =
  {
    {'r', 1},
    {'o', 2},
    {'y', 3},
    {'g', 4},
    {'b', 5},
    {'v', 6},
  };

  int total = 0;
  for(int i = 1; i < sequence.size(); i++){
    total += calculateDistance(positions, sequence[i-1], sequence[i]);
  }

  cout << total << endl;

  return 0;
}
