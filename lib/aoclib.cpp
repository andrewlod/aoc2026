#include "aoclib.hpp"

std::vector<int> readNumbers(std::string path) {
  std::vector<int> numbers;

  std::ifstream file(path);
  int number;
  while(file >> number) {
    numbers.push_back(number);
  }

  return numbers;
}
