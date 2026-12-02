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

  unordered_map<char, char> next =
  {
    {'r', 'v'},
    {'o', 'r'},
    {'y', 'o'},
    {'g', 'y'},
    {'b', 'g'},
    {'v', 'b'},
  };

  unordered_map<char, int> counts =
  {
    {'r', 0},
    {'o', 0},
    {'y', 0},
    {'g', 0},
    {'b', 0},
    {'v', 0},
  };

  for(int i = 0; i < sequence.size(); i++){
    counts[sequence[i]] += 1;
  }

  // starting at r;
  int total = (counts['r'] - 1) * 6;
  char last = 'r';
  char current = next['r'];
  while(current != 'r'){
    while(counts[current] == 0) {
      current = next[current];
    }
    if (current == 'r') break;

    total += calculateDistance(positions, last, current);
    total += (counts[current] - 1) * 6;

    last = current;
    current = next[current];
  }

  cout << total << endl;

  return 0;
}
