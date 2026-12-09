#include "aoclib.hpp"

#include <iostream>
#include <algorithm>
#include <string>
#include <unordered_map>
#include <z3++.h>
using namespace std;

typedef struct Expression2D{
  z3::expr x;
  z3::expr y;
} Expression2D;

int main(int argc, char **argv) {
  auto rawCoords = readLines("day7/assets/input7.txt");

  z3::context ctxX, ctxY;
  z3::solver solverX(ctxX);
  z3::solver solverY(ctxY);
  unordered_map<string, Expression2D> expressions;
  for(auto line : rawCoords){
    auto firstSpace = line.find(" ");
    string id = line.substr(0, firstSpace);
    if(auto search = expressions.find(id); search == expressions.end()){
      expressions.emplace(id, Expression2D{
        ctxX.real_const(id.c_str()),
        ctxY.real_const(id.c_str())
      });
    }
    if(contains(line, "is at")){
      auto isAt = line.find("is at");
      auto comma = line.find(",");
      string x = line.substr(isAt + 6, comma-isAt-6);
      string y = line.substr(comma+1,line.size()-comma);

      solverX.add(expressions.at(id).x == stoi(x));
      solverY.add(expressions.at(id).y == stoi(y));
    }else if(contains(line, "from")){
      auto is = line.find("is");
      auto comma = line.find(",");
      auto from = line.find("from");
      string x = line.substr(is + 3, comma-is-3);
      string y = line.substr(comma+1,from-comma-1);
      string relative = line.substr(from+5, line.size()-from-5);

      if(auto search = expressions.find(relative); search == expressions.end()){
        expressions.emplace(relative, Expression2D{
          ctxX.real_const(relative.c_str()),
          ctxY.real_const(relative.c_str())
        });
      }

      solverX.add(expressions.at(id).x == expressions.at(relative).x + stoi(x));
      solverY.add(expressions.at(id).y == expressions.at(relative).y + stoi(y));
    }else if(contains(line, "is between")){
      auto isBetween = line.find("is between");
      auto andPos = line.find("and");
      string relative = line.substr(isBetween+11, andPos-isBetween-12);
      string relative2 = line.substr(andPos+4, line.size()-andPos-4);

      if(auto search = expressions.find(relative); search == expressions.end()){
        expressions.emplace(relative, Expression2D{
          ctxX.real_const(relative.c_str()),
          ctxY.real_const(relative.c_str())
        });
      }
      if(auto search = expressions.find(relative2); search == expressions.end()){
        expressions.emplace(relative2, Expression2D{
          ctxX.real_const(relative2.c_str()),
          ctxY.real_const(relative2.c_str())
        });
      }

      solverX.add(2 * expressions.at(id).x == (expressions.at(relative).x + expressions.at(relative2).x));
      solverY.add(2 * expressions.at(id).y == (expressions.at(relative).y + expressions.at(relative2).y));
    }
  }

  if(solverX.check() == z3::sat){
    z3::model m = solverX.get_model();
    cout << "X: " << m.eval(expressions.at("X").x) << endl;
  }

  if(solverY.check() == z3::sat){
    z3::model m = solverY.get_model();
    cout << "Y: " << m.eval(expressions.at("X").y) << endl;
  }

  return 0;
}
