#include "../../utils/format_duration.h"
#include "../../utils/split.h"
#include <algorithm>
#include <array>
#include <chrono>
#include <cmath>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <map>
#include <queue>
#include <set>
#include <stack>
#include <tuple>
#include <unordered_map>
#include <utility>
#include <vector>

using namespace std;

class Solution {
private:
  fstream fin;
  string seed;
  int passwordStart;
  int passwordLength;

  void parse() {
    string line;
    while (getline(this->fin, line)) {
      if (line.find("Seed: ") == 0) {
        this->seed = line.substr(6);
      } else if (line.find("Password start: ") == 0) {
        this->passwordStart = stoi(line.substr(16));
      } else if (line.find("Password length: ") == 0) {
        this->passwordLength = stoi(line.substr(17));
      }
    }
  }

  auto generateNextPassword(string password, int index) -> string {
    string newPart = password.substr(index, index + 1);
    reverse(newPart.begin(), newPart.end());
    return password + newPart;
  }

  auto getLetter(uint64_t index) -> char {
    if(index < this->seed.length()) {
      return this->seed[index];
    }
    
    index -= this->seed.length();
    uint64_t n = (sqrt(8*index + 1) - 1) / 2;
    return getLetter(n+(n+1)*(n+2) / 2 - 1 - index);
  }

public:
  Solution(string fileName) {
    this->fin.open(fileName, ios::in);
    this->parse();
    this->fin.close();
  }

  auto part1() -> string { 
    string password = this->seed;
    for (int i = 0; password.length() < this->passwordLength + this->passwordStart + 1; i++) {
      password = this->generateNextPassword(password, i);
    }
    return password.substr(this->passwordStart - 1, this->passwordLength);
  }

  auto part2() -> string { 
    string password = "";
    for(int i = 0; i < this->passwordLength; i++) {
      password += this->getLetter(this->passwordStart + i + 100000000000000 - 1);
    }
    return password;
  }
};

auto main() -> int {
  Solution aoc = Solution("input.txt");
  Solution test1 = Solution("test1.txt");
  Solution test2 = Solution("test2.txt");

  auto start = chrono::high_resolution_clock::now();
  auto part1TestResult = test1.part1();
  auto end = chrono::high_resolution_clock::now();
  auto duration = chrono::duration_cast<chrono::microseconds>(end - start);
  cout << "Part 1 test: " << part1TestResult
       << " (Time: " << format_duration(duration) << ")" << endl;

  start = chrono::high_resolution_clock::now();
  auto part1Result = aoc.part1();
  end = chrono::high_resolution_clock::now();
  duration = chrono::duration_cast<chrono::microseconds>(end - start);
  cout << "Part 1: " << part1Result << " (Time: " << format_duration(duration)
       << ")" << endl;

  cout << "--------------------------" << endl;

  start = chrono::high_resolution_clock::now();
  auto part2TestResult = test2.part2();
  end = chrono::high_resolution_clock::now();
  duration = chrono::duration_cast<chrono::microseconds>(end - start);
  cout << "Part 2 test: " << part2TestResult
       << " (Time: " << format_duration(duration) << ")" << endl;

  start = chrono::high_resolution_clock::now();
  auto part2Result = aoc.part2();
  end = chrono::high_resolution_clock::now();
  duration = chrono::duration_cast<chrono::microseconds>(end - start);
  cout << "Part 2: " << part2Result << " (Time: " << format_duration(duration)
       << ")" << endl;

  return 0;
}