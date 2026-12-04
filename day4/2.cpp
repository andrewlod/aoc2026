#include "aoclib.hpp"

#include <iostream>
#include <string>
using namespace std;

bool testWildcardSequence(const string& barcode, string sequence){
  int idx = 0;
  for(char c : barcode){
    if(sequence[idx] != '?' && c != '?' && c != sequence[idx]){
      return false;
    }
    if(sequence[idx] == '?' && c != '?'){
      sequence[idx] = c;
    }
    idx = (idx + 1) % sequence.size();
  }

  return true;
}

int optimizeBarcode(const string& barcode){
  for(int i = 1; i < barcode.size(); i++){
    string sub = barcode.substr(0, i);
    if(testWildcardSequence(barcode, sub)){
      return i;
    }
  }

  return barcode.size();
}

int main(int argc, char **argv) {
  auto barcodes = readLines("day4/assets/input4.txt");

  string fullBarcode = "";
  for(auto barcode : barcodes){
    fullBarcode += barcode;
  }

  cout << optimizeBarcode(fullBarcode) << endl;

  return 0;
}
