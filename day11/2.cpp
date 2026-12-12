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

      long calculatedOperands[2];
      calculatedOperands[accIdx] = acc;
      calculatedOperands[(accIdx + 1) % 2] = operands[(accIdx + 1) % 2];

      if(op == ">"){
        return calculatedOperands[0] > calculatedOperands[1];
      }
      return calculatedOperands[0] < calculatedOperands[1];
    }

    Condition()
      : empty(true){}

    Condition(string firstOperand, string secondOperand, string op)
      : op(op), empty(false){
        long num;
        if(firstOperand == "acc"){
          accIdx = 0;
          num = stol(secondOperand);
        }else if(secondOperand == "acc"){
          accIdx = 1;
          num = stol(firstOperand);
        }
        operands[(accIdx + 1) % 2] = num;
      }
    bool empty;
  private:
    long operands[2];
    int accIdx;
    string op;
};

class Operation{
  public:
    long evaluate(long acc){
      if(!condition.evaluate(acc)){
        return acc;
      }

      return (invertAcc ? -acc : acc) + operand;
    }

    Operation(string firstOperand, string secondOperand, string op, Condition condition)
      : condition(condition) {
        if(firstOperand == "acc"){
          invertAcc = false;
          if(op == "-"){
            this->operand = - stol(secondOperand);
          }else{
            this->operand = stol(secondOperand);
          }
        }else if(secondOperand == "acc"){
          if(op == "-"){
            invertAcc = true;
          }else{
            invertAcc = false;
          }
          this->operand = stol(firstOperand);
        }
      }

    Operation(long operand, bool invertAcc)
      : operand(operand), invertAcc(invertAcc){}
    Operation(){}
    Condition condition;
    long operand;
    bool invertAcc;
};

long evaluate(const vector<Operation> &operations, long acc){
  for(auto op : operations){
    acc = op.evaluate(acc);
  }
  return acc;
}

int main(int argc, char **argv) {
  auto lines = readLines("day11/assets/input11.txt");

  long target = 2026;
  vector<Operation> operations;

  int i = 0;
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
    if(i > 0 && operations[i-1].condition.empty && op.condition.empty){
      if(operations[i-1].invertAcc && !op.invertAcc){
        operations[i-1] = Operation(op.operand + operations[i-1].operand, true);
      }else if(!operations[i-1].invertAcc && op.invertAcc){
        operations[i-1] = Operation(op.operand - operations[i-1].operand, true);
      }else if(operations[i-1].invertAcc && op.invertAcc){
        operations[i-1] = Operation(op.operand - operations[i-1].operand, false);
      }else{
        operations[i-1] = Operation(op.operand + operations[i-1].operand, false);
      }
    }else{
      operations.push_back(op);
      i++;
    }
  }

  long count = 0;
  for(long curr = -1; curr > -10000001; curr--){
    if(evaluate(operations, curr) == target){
      //cout << curr << " is found" << endl;
      count++;
    }

    if((-curr) % 10000000 == 0){
      cout << ((1.0 *curr) / 200000000000000) * 100 << "%" << endl;
      cout << "count so far = " << count << endl;
      cout << "not found = " << -curr - count << endl;
    }
  }

  cout << count << endl;

  return 0;
}
