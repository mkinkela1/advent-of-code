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
#include <stack>
#include <tuple>
#include <unordered_map>
#include <utility>
#include <vector>

using namespace std;

const map<char, pair<int, int>> dirs = {
    {'U', {0, -1}},
    {'R', {1, 0}},
    {'D', {0, 1}},
    {'L', {-1, 0}},
};

const string open = "bcdef";
const string closed = "a0123456789";

class Solution {
private:
  fstream fin;
  string passcode;
  const pair<int, int> start = {0, 0};
  const pair<int, int> end = {3, 3};
  vector<string> solutions;

  void parse() {
    string line;

    while (getline(this->fin, line)) {
      this->passcode = line;
    }

    this->bfs(this->start, this->end);
  }

  auto getDoors(string hash) -> map<char, bool> {
    map<char, bool> doors;
    string directions = "UDLR";
    for (int i = 0; i < 4; i++) {
      if (open.find(hash[i]) != string::npos) {
        doors[directions[i]] = true;
      }
    }
    for (int i = 0; i < 4; i++) {
      if (closed.find(hash[i]) != string::npos) {
        doors[directions[i]] = false;
      }
    }
    return doors;
  }

  auto bfs(pair<int, int> start, pair<int, int> end) -> pair<string, string> {
    queue<tuple<int, int, string>> q;
    map<tuple<int, int, string>, bool> visited;

    q.push({start.first, start.second, ""});

    while (!q.empty()) {
      auto [x, y, path] = q.front();
      q.pop();

      if (x == end.first && y == end.second) {
        this->solutions.push_back(path);
        continue;
      }

      visited[{x, y, path}] = true;

      string hash = md5_hex(this->passcode + path);
      auto doors = getDoors(hash);
      for (auto [dir, open] : doors) {
        if (open) {
          auto [dx, dy] = dirs.at(dir);
          auto [newX, newY, newPath] = make_tuple(x + dx, y + dy, path + dir);

          if (newX < 0 || newX > 3 || newY < 0 || newY > 3) {
            continue;
          }
          if (visited.find({newX, newY, newPath}) != visited.end()) {
            continue;
          }
          q.push({newX, newY, newPath});
          visited[{newX, newY, newPath}] = true;
        }
      }
    }

    sort(this->solutions.begin(), this->solutions.end(),
         [](const string &a, const string &b) {
           return a.length() < b.length();
         });
    return {this->solutions.front(), this->solutions.back()};
  }

public:
  Solution(string fileName) {
    this->fin.open(fileName, ios::in);
    this->parse();
    this->fin.close();
  }

  auto part1() -> string { return this->solutions.front(); }

  auto part2() -> int { return this->solutions.back().length(); }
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