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

struct Node {
  int x, y, size, used, available, percentage;

  Node(int x, int y, int size, int used, int available, int percentage) {
    this->x = x;
    this->y = y;
    this->size = size;
    this->used = used;
    this->available = available;
    this->percentage = percentage;
  }

  auto is_viable(const Node& other) const -> bool {
    return this->used > 0 && this->used <= other.available;
  }
};

class Solution {
private:
  fstream fin;
  vector<Node> nodes;

  void parse() {
    string line;
    int x, y, size, used, available, percentage;

    //skip 2 lines
    getline(this->fin, line);
    getline(this->fin, line);

    while (getline(this->fin, line)) {
      sscanf(line.c_str(), "/dev/grid/node-x%d-y%d %dT %dT %dT %d%%", &x, &y, &size, &used, &available, &percentage);
      this->nodes.push_back(Node(x, y, size, used, available, percentage));
    }
  }

public:
  Solution(string fileName) {
    this->fin.open(fileName, ios::in);
    this->parse();
    this->fin.close();
  }

  auto part1() -> int { 
    int total = 0;
    for (const auto node : this->nodes) {
      for (const auto other : this->nodes) {
        if (node.is_viable(other)) {
          total++;
        }
      }
    }
    return total;
   }

  auto part2() -> string { return "Not implemented"; }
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