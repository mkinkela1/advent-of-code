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
#include <stack>
#include <tuple>
#include <unordered_map>
#include <utility>
#include <vector>

using namespace std;

class Solution {
private:
  fstream fin;
  string input;
  const string sequences = "roygbvroygbv";
  const string sequence = "roygbv";
  map<pair<char, char>, int> distances;
  map<char, int> frequencies;

  void parse() {
    string line;
    while (getline(this->fin, line)) {
      this->input += line;
    }

    for (auto c : this->input) {
      this->frequencies[c]++;
    }

    this->calculateDistances();
  }

  void calculateDistances() {
    for (auto c : this->sequence) {
      int pos = this->sequences.find(c);
      for (int i = pos + 1; i < this->sequences.length(); i++) {
        if (this->distances.find(make_pair(c, this->sequences[i])) !=
            this->distances.end()) {
          continue;
        }
        this->distances[make_pair(c, this->sequences[i])] = abs(i - pos);
      }
    }
  }

public:
  Solution(string fileName) {
    this->fin.open(fileName, ios::in);
    this->parse();
    this->fin.close();
  }

  auto part1() -> int {
    int totalDistance = 0;
    char prev = 'r';

    for (auto c : this->input) {
      totalDistance += this->distances[make_pair(prev, c)];
      prev = c;
    }
    return totalDistance;
  }

  auto part2() -> int {
    int totalDistance = 0;
    char prev = 'r';

    for (int i = 0; i < this->input.length(); i++) {
      int nextMaxDistance = 0;
      char nextChar;

      for (auto [key, value] : this->frequencies) {
        if (value == 0)
          continue;

        if (this->distances[make_pair(prev, key)] > nextMaxDistance) {
          nextMaxDistance = this->distances[make_pair(prev, key)];
          nextChar = key;
        }
      }

      totalDistance += nextMaxDistance;
      prev = nextChar;
      this->frequencies[nextChar]--;
    }

    return totalDistance;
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
  cout << "Part 1 test: " << part1TestResult << " (Time: " << duration.count()
       << " μs)" << endl;

  start = chrono::high_resolution_clock::now();
  auto part1Result = aoc.part1();
  end = chrono::high_resolution_clock::now();
  duration = chrono::duration_cast<chrono::microseconds>(end - start);
  cout << "Part 1: " << part1Result << " (Time: " << duration.count() << " μs)"
       << endl;

  cout << "--------------------------" << endl;

  start = chrono::high_resolution_clock::now();
  auto part2TestResult = test2.part2();
  end = chrono::high_resolution_clock::now();
  duration = chrono::duration_cast<chrono::microseconds>(end - start);
  cout << "Part 2 test: " << part2TestResult << " (Time: " << duration.count()
       << " μs)" << endl;

  start = chrono::high_resolution_clock::now();
  auto part2Result = aoc.part2();
  end = chrono::high_resolution_clock::now();
  auto duration_ms = chrono::duration_cast<chrono::milliseconds>(end - start);
  cout << "Part 2: " << part2Result << " (Time: " << duration_ms.count()
       << " ms)" << endl;

  return 0;
}
