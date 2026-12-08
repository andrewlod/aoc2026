#include "aoclib.hpp"

#include <iostream>
#include <string>
#include <cmath>
#include <vector>
using namespace std;

long getN(long start){
  return static_cast<long>(floor(1.0 + sqrt(1.0 + 8.0 * start)) / 2.0)+1;
}

int main(int argc, char **argv) {
  auto lines = readLines("day8/assets/input8.txt");

  string seed = lines[0].substr(6);
  long start = stoi(lines[1].substr(16)) + 100000000000000;
  long length = stoi(lines[2].substr(17));

  long targetN = getN(start);
  long targetSize = targetN * 2;
  long offset = start - ((targetN * (targetN-1)/2) - targetN);

  vector<char> passwordGen;
  for(char c : seed){
    passwordGen.push_back(c);
  }

  int n = 1;
  while(passwordGen.size() < targetSize){
    int start = (n-1)*2;
    for(int i = 0; i < n; i++){
      passwordGen.push_back(passwordGen[start-i]);
    }
    n++;
  }

  for(int i = 0; i < length; i++){
    cout << passwordGen[targetSize - offset - i + ((length-1)/2)];
  }
  cout << endl;

  return 0;
}
