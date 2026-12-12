#include "aoclib.hpp"

#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>
using namespace std;

class Condition{
  public:
    bool evaluate(long acc){
      if(empty){
        return true;
      }

      long first, second;
      if(firstOperand == "acc"){
        first = acc;
        second = stol(secondOperand);
      }else if(secondOperand == "acc"){
        second = acc;
        first = stol(firstOperand);
      }

      if(op == ">"){
        return first > second;
      }
      return first < second;
    }

    Condition()
      : empty(true){}

    Condition(string firstOperand, string secondOperand, string op)
      : firstOperand(firstOperand), secondOperand(secondOperand), op(op), empty(false){}
  private:
    bool empty;
    string firstOperand;
    string secondOperand;
    string op;
};

class Operation{
  public:
    long evaluate(long acc){
      if(!condition.evaluate(acc)){
        return acc;
      }

      long first, second;
      if(firstOperand == "acc"){
        first = acc;
        second = stol(secondOperand);
      }else if(secondOperand == "acc"){
        second = acc;
        first = stol(firstOperand);
      }

      if(op == "+"){
        return first + second;
      }

      return first - second;
    }

    Operation(string firstOperand, string secondOperand, string op, Condition condition)
      : firstOperand(firstOperand), secondOperand(secondOperand), op(op), condition(condition) {}
  private:
    string firstOperand;
    string secondOperand;
    string op;
    Condition condition;
};

int main(int argc, char **argv) {
  auto lines = readLines("day11/assets/input11.txt");

  long acc = 2026;

  for(auto line : lines){
    cout << line << endl;
    auto firstBound = line.find(" ", 6);
    string first = line.substr(6, firstBound-6);

    string operand = line.substr(firstBound+1, 1);

    auto secondBound = line.find(" ", firstBound+3);
    string second = line.substr(firstBound+3, secondBound-(firstBound+3));

    Condition condition;
    auto ifPos = line.find("if");
    if(ifPos != string::npos){
      auto firstIfBound = line.find(" ", ifPos+3);
      string firstIf = line.substr(ifPos+3, firstIfBound-(ifPos+3));
      string operandIf = line.substr(firstIfBound+1, 1);
      string secondIf = line.substr(firstIfBound+3);

      condition = Condition(firstIf, secondIf, operandIf);
    }

    Operation op(first, second, operand, condition);
    acc = op.evaluate(acc);
  }


  cout << acc << endl;

  return 0;
}
