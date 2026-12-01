#include "aoclib.hpp"

#include <iostream>
#include <unordered_map>
using namespace std;

int main(int argc, char **argv) {
  auto numbers = readNumbers("day1/assets/input1.txt");

  unordered_map<int, int> counts;

  for(auto a : numbers) {
    int value = 0;
    if (auto search = counts.find(a); search != counts.end()) {
      value = search->second;
    }
    counts.insert_or_assign(a, value + 1);
  }


  pair<int, int> a(-1, 2147483647);
  pair<int, int> b(-1, 2147483647);
  pair<int, int> c(-1, 2147483647);
  for (auto entry : counts) {
    if(entry.second < a.second) {
      c = b;
      b = a;
      a = entry;
    } else if (entry.second < b.second) {
      c = b;
      b = entry;
    } else if (entry.second < c.second) {
      c = entry;
    }
  }

  cout << a.first * b.first * c.first << endl;

  return 0;
}
