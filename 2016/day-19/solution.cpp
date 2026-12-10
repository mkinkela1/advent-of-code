#include "../../utils/circular_linked_list.h"
#include "../../utils/format_duration.h"
#include "../../utils/split.h"
#include <algorithm>
#include <array>
#include <chrono>
#include <cmath>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <list>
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
  int n;

  void parse() {
    string line;
    while (getline(this->fin, line)) {
      this->n = stoi(line);
    }
  }

  auto calculatePart2(int n) -> int {
    CircularLinkedList<int> elfList = CircularLinkedList<int>();
    for (int i = 1; i <= n; i++) {
      elfList.push_back(i);
    }
    while (elfList.size() > 1) {
      elfList.removeNth(elfList.size() / 2);
      elfList.next();
    }
    return elfList.front();
  }

  auto getPowerOfThree(int n) -> int {
    int ret = 1;
    while (ret * 3 <= n) {
      ret *= 3;
    }
    return ret;
  }

public:
  Solution(string fileName) {
    this->fin.open(fileName, ios::in);
    this->parse();
    this->fin.close();
  }

  auto part1() -> int {
    CircularLinkedList<int> elfList = CircularLinkedList<int>();
    for (int i = 1; i <= n; i++) {
      elfList.push_back(i);
    }
    while (elfList.size() > 1) {
      auto elf = elfList.front();
      auto nextElf = elfList.next();
      elfList.pop_front();
    }
    return elfList.front();
  }

  auto part2() -> int {
    int p = this->getPowerOfThree(n);
    return n - p + max(0, n - 2 * p);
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