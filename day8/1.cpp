#include "aoclib.hpp"

#include <iostream>
#include <string>
#include <vector>
using namespace std;

int main(int argc, char **argv) {
  auto lines = readLines("day8/assets/input8.txt");

  string seed = lines[0].substr(6);
  int start = stoi(lines[1].substr(16));
  int length = stoi(lines[2].substr(17));

  vector<char> passwordGen;
  for(char c : seed){
    passwordGen.push_back(c);
  }

  int n = 1;
  while(passwordGen.size() < start + length){
    int start = (n-1)*2;
    for(int i = 0; i < n; i++){
      passwordGen.push_back(passwordGen[start-i]);
    }
    n++;
  }

  for(int i = 0; i < length; i++){
    cout << passwordGen[start + i - 1];
  }
  cout << endl;

  return 0;
}
