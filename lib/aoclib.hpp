#pragma once

#include <vector>
#include <sstream>
#include <fstream>
#include <string>

std::vector<int> readNumbers(std::string path);
std::vector<std::string> readLines(std::string path);
std::string readString(std::string path);
std::string replaceAll(std::string str, const std::string& from, const std::string& to);
bool contains(const std::string& str, const std::string& substring);
std::vector<char> intersection(std::vector<char> &a, std::vector<char> &b);
bool vectorContains(std::vector<char> &a, char b);
