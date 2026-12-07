#include "aoclib.hpp"

#include <iostream>
#include <functional>
#include <algorithm>
#include <string>
#include <unordered_set>
using namespace std;

string decimalToOctal(int n)
{
    if (n == 0){
        return "0";
    }

    vector<int> octalNum;
    while (n > 0)
    {
        octalNum.push_back(n % 8);
        n /= 8;
    }

    string result = "";
    for (int j = octalNum.size() - 1; j >= 0; j--)
      result += to_string(octalNum[j]);

    return result;
}

function<string(string)> multiply(int number){
  return [number](string sequence) {
    return to_string(stoi(sequence) * number);
  };
}

function<string(string)> divide(int number){
  return [number](string sequence) {
    return to_string(stoi(sequence) / number);
  };
}

function<string(string)> replaceButton(string a, string b){
  return [a, b](string sequence) {
    return replaceAll(sequence, a, b);
  };
}

function<string(string)> octalButton(){
  return [](string sequence) {
    string result = decimalToOctal(stoi(sequence));
    return result;
  };
}

function<string(string)> bkspButton(){
  return [](string sequence) {
    if(sequence.size() <= 1) return string("0");
    return sequence.substr(0, sequence.size()-1);
  };
}

function<string(string)> pushButton(string number){
  return [number](string sequence) {
    return sequence + number;
  };
}

function<string(string)> buildButton(string sequence){
  if(sequence[0] == '*'){
    return multiply(stoi(sequence.substr(1, sequence.size()-1)));
  }else if(sequence[0] == '/'){
    return divide(stoi(sequence.substr(1, sequence.size()-1)));
  }else if(sequence.find("->") != string::npos){
    auto dividePos = sequence.find("->");
    return replaceButton(sequence.substr(0, dividePos), sequence.substr(dividePos+2, sequence.size()));
  }else if(sequence == "oct"){
    return octalButton();
  }else if(sequence == "bksp"){
    return bkspButton();
  }
  return pushButton(sequence);
}

string trimSequence(string sequence){
  while(sequence.size() > 1 && sequence[0] == '0'){
    sequence = sequence.substr(1, sequence.size()-1);
  }
  return sequence;
}

void backtrackButtons(unordered_set<int> &numbers, const vector<function<string(string)>> &buttons, vector<function<string(string)>> &pressedButtons, string sequence){
  sequence = trimSequence(sequence);
  if(sequence.size() > 4) return;

  int parsed = stoi(sequence);
  if(auto search = numbers.find(parsed); search != numbers.end()) return;
  numbers.insert(parsed);

  for(auto func : buttons){
    pressedButtons.push_back(func);
    backtrackButtons(numbers, buttons, pressedButtons, func(sequence));
    pressedButtons.pop_back();
  }
}

int main(int argc, char **argv) {
  auto rawSequences = readString("day4/assets/input5-test.txt");

  vector<function<string(string)>> buttons;
  string sequence = "";
  for(char c : rawSequences){
    if(c == ' ' || c == '[') continue;
    if(c == ']'){
      buttons.push_back(buildButton(sequence));
      sequence = "";
      continue;
    }
    sequence += c;
  }

  unordered_set<int> numbers;
  vector<function<string(string)>> pressedButtons;
  backtrackButtons(numbers, buttons, pressedButtons, "0");

  int sum = 0;
  for(auto c : numbers){
    sum += c;
  }

  cout << sum << endl;

  return 0;
}
