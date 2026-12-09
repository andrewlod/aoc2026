#include "aoclib.hpp"
#include <algorithm>

std::vector<int> readNumbers(std::string path) {
  std::vector<int> numbers;

  std::ifstream file(path);
  int number;
  while(file >> number) {
    numbers.push_back(number);
  }

  return numbers;
}

std::vector<std::string> readLines(std::string path){
  std::ifstream file(path);
  std::string line;
  std::vector<std::string> lines;
  while (std::getline(file, line))
  {
    lines.push_back(line);
  }

  return lines;
}

std::string readString(std::string path) {
  std::ifstream file(path);
  std::stringstream buffer;
  buffer << file.rdbuf();

  return buffer.str();
}

std::string replaceAll(std::string str, const std::string& from, const std::string& to) {
    size_t start_pos = 0;
    while((start_pos = str.find(from, start_pos)) != std::string::npos) {
        str.replace(start_pos, from.length(), to);
        start_pos += to.length();
    }
    return str;
}

bool contains(const std::string& str, const std::string& substring){
  return str.find(substring) != std::string::npos;
}

std::vector<char> intersection(std::vector<char> &a, std::vector<char> &b){
    std::vector<char> res;

    std::sort(a.begin(), a.end());
    std::sort(b.begin(), b.end());

    int i = 0, j = 0;
    while (i < a.size() && j < b.size()){
        if (a.at(i) < b.at(j))
            i++;
        else if (a.at(i) > b.at(j))
            j++;
        else {
            res.push_back(a.at(i));
            i++;
            j++;
        }
    }

    return res;
}

bool vectorContains(std::vector<char> &a, char b){
  for(char c : a){
    if(c == b) return true;
  }

  return false;
}
