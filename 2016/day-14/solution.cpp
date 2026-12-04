#include "../../utils/format_duration.h"
#include "../../utils/split.h"
#include "md5.hpp"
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
  string salt;
  map<pair<int, int>, string> cache;

  void parse() {
    string line;
    while (getline(this->fin, line)) {
      this->salt = line;
    }
  }

  auto getHash(int pos, int repeats = 0) -> string {
    if (this->cache.find({pos, repeats}) != this->cache.end()) {
      return this->cache[{pos, repeats}];
    }

    string hash = md5_hex(this->salt + to_string(pos));
    for (int i = 0; i < repeats; i++) {
      hash = md5_hex(hash);
    }
    this->cache[{pos, repeats}] = hash;
    return hash;
  }

  auto getTriplets(string hash) -> char {
    for (int i = 1; i < hash.length() - 1; i++) {
      if (hash[i] == hash[i - 1] && hash[i] == hash[i + 1])
        return hash[i];
    }
    return '\0';
  }

  auto hasQuintuplet(string hash, char x) -> bool {
    for (int i = 2; i < hash.length() - 2; i++) {
      if (hash[i] == hash[i - 2] && hash[i] == hash[i - 1] &&
          hash[i] == hash[i + 1] && hash[i] == hash[i + 2] && hash[i] == x) {
        return true;
      }
    }
    return false;
  }

  auto isKey(int pos, int repeats = 0) -> bool {
    char tripletChar = this->getTriplets(this->getHash(pos, repeats));

    if (tripletChar == '\0') {
      return false;
    }

    for (int i = 1; i <= 1000; ++i) {
      string hash = this->getHash(pos + i, repeats);
      if (this->hasQuintuplet(hash, tripletChar)) {
        return true;
      }
    }

    return false;
  }

public:
  Solution(string fileName) {
    this->fin.open(fileName, ios::in);
    this->parse();
    this->fin.close();
  }

  auto part1() -> int {
    map<char, vector<int>> triplets;
    int totalKeys = 0;

    for (int i = 0;; i++) {
      if (this->isKey(i)) {
        totalKeys++;
      }

      if (totalKeys == 64) {
        return i;
      }
    }
  }

  auto part2() -> int {
    map<char, vector<int>> triplets;
    int totalKeys = 0;

    for (int i = 0;; i++) {
      if (this->isKey(i, 2016)) {
        totalKeys++;
      }

      if (totalKeys == 64) {
        return i;
      }
    }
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