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
  vector<string> grid;
  set<pair<int, int>> trees;
  map<tuple<pair<int, int>, pair<int, int>, pair<int, int>, pair<int, int>>,
      bool>
      checked;

  void parse() {
    string line;
    int i = 0;
    while (getline(this->fin, line)) {
      this->grid.push_back(line);
      for (int j = 0; j < line.size(); j++) {
        if (line[j] == '#')
          this->trees.insert(make_pair(i, j));
      }
      i++;
    }
  }

  auto checkGrid(int i, int j) -> int {
    int n = this->grid.size();
    int result = 0;
    for (int k = 1; k < n; k++) {

      if (this->trees.find(make_pair(i + k, j + k)) != this->trees.end() &&
          this->trees.find(make_pair(i, j + k)) != this->trees.end() &&
          this->trees.find(make_pair(i + k, j)) != this->trees.end())
        result++;
    }
    return result;
  }

  auto checkRotation(pair<int, int> topLeft, pair<int, int> topRight) -> bool {
    if (topLeft == topRight)
      return false;

    int dx = topRight.first - topLeft.first;
    int dy = topRight.second - topLeft.second;

    pair<int, int> bottomLeft =
        make_pair(topLeft.first + dy, topLeft.second - dx);
    pair<int, int> bottomRight =
        make_pair(topRight.first + dy, topRight.second - dx);

    vector<pair<int, int>> points = {topLeft, topRight, bottomLeft,
                                     bottomRight};
    sort(points.begin(), points.end(), [](pair<int, int> a, pair<int, int> b) {
      return a.first < b.first || (a.first == b.first && a.second < b.second);
    });
    tuple<pair<int, int>, pair<int, int>, pair<int, int>, pair<int, int>> key =
        make_tuple(points[0], points[1], points[2], points[3]);
    if (this->checked.find(key) != this->checked.end())
      return false;

    this->checked[key] = true;

    return this->trees.find(bottomLeft) != this->trees.end() &&
           this->trees.find(bottomRight) != this->trees.end();
  }

public:
  Solution(string fileName) {
    this->fin.open(fileName, ios::in);
    this->parse();
    this->fin.close();
  }

  auto part1() -> int {
    int n = this->grid.size();
    int result = 0;
    for (auto tree : this->trees) {
      result += this->checkGrid(tree.first, tree.second);
    }
    return result;
  }

  auto part2() -> int {
    int n = this->grid.size();
    int result = 0;
    for (auto topLeft : this->trees)
      for (auto topRight : this->trees)
        result += this->checkRotation(topLeft, topRight);

    return result;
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
