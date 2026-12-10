#include "../../utils/format_duration.h"
#include <array>
#include <chrono>
#include <fstream>
#include <iostream>
#include <map>
#include <queue>
#include <tuple>
#include <unordered_map>
#include <utility>
#include <vector>

using namespace std;

const map<char, pair<int, int>> directions = {
    {'R', {0, 1}}, {'D', {1, 0}}, {'L', {0, -1}}, {'U', {-1, 0}}};

using State = vector<pair<int, int>>;

struct Node {
  State positions;
  uint64_t g;
  uint64_t f;
};

struct Compare {
  bool operator()(const Node &a, const Node &b) const {
    if (a.f != b.f) {
      return a.f > b.f;
    }
    return a.g < b.g;
  }
};

struct StateHash {
  size_t operator()(const State &state) const {
    size_t seed = 0;

    for (const auto &[x, y] : state) {
      seed ^= hash<int>{}(x) + 0x9e3779b9 + (seed << 6) + (seed >> 2);
      seed ^= hash<int>{}(y) + 0x9e3779b9 + (seed << 6) + (seed >> 2);
    }

    return seed;
  }
};

class Solution {
private:
  fstream fin;
  vector<vector<string>> grids;

  void parse() {
    string line;
    vector<string> grid;
    while (getline(this->fin, line)) {
      if (line.empty()) {
        this->grids.push_back(grid);
        grid.clear();
      } else {
        grid.push_back(line);
      }
    }
    this->grids.push_back(grid);
  }

  auto findRobots(const vector<string> &grid) -> vector<pair<int, int>> {
    vector<pair<int, int>> starts;
    for (int i = 0; i < grid.size(); i++) {
      for (int j = 0; j < grid[i].size(); j++) {
        if (grid[i][j] == '@') {
          starts.push_back({i, j});
        }
      }
    }

    return starts;
  }

  auto findPathLength(const vector<string> &grid, const pair<int, int> &start)
      -> uint64_t {
    queue<pair<int, int>> q;
    q.push(start);
    map<pair<int, int>, bool> visited;
    map<pair<int, int>, uint64_t> distances;
    visited[start] = true;
    distances[start] = 0;

    while (!q.empty()) {
      auto [x, y] = q.front();
      q.pop();

      if (grid[x][y] == '#') {
        continue;
      }

      if (grid[x][y] == 'S') {
        return distances[make_pair(x, y)];
      }

      visited[make_pair(x, y)] = true;

      for (const auto &[direction, delta] : directions) {
        int newX = x + delta.first;
        int newY = y + delta.second;

        if (newX < 0 || newX >= grid.size() || newY < 0 ||
            newY >= grid[0].size()) {
          continue;
        }

        if (grid[newX][newY] == '#') {
          continue;
        }

        if (visited[make_pair(newX, newY)]) {
          continue;
        }

        q.push({newX, newY});
        visited[make_pair(newX, newY)] = true;
        distances[make_pair(newX, newY)] = distances[make_pair(x, y)] + 1;
      }
    }

    return UINT64_MAX;
  }

  auto checkAllShelters(const vector<string> &grid,
                        const vector<pair<int, int>> &current) -> bool {
    for (const auto &[x, y] : current) {
      if (grid[x][y] != 'S') {
        return false;
      }
    }
    return true;
  }

  auto findAllShelters(const vector<string> &grid) -> vector<pair<int, int>> {
    vector<pair<int, int>> shelters;
    for (int i = 0; i < grid.size(); i++) {
      for (int j = 0; j < grid[i].size(); j++) {
        if (grid[i][j] == 'S') {
          shelters.push_back({i, j});
        }
      }
    }
    return shelters;
  }

  auto calculateDistanceToShelter(const vector<string> &grid,
                                  const pair<int, int> &start,
                                  map<pair<int, int>, uint64_t> &distances)
      -> void {
    queue<pair<int, int>> q;
    q.push(start);
    map<pair<int, int>, bool> visited;
    visited[start] = true;
    distances[start] = 0;

    while (!q.empty()) {
      auto [x, y] = q.front();
      q.pop();

      if (grid[x][y] == '#') {
        continue;
      }

      for (const auto &[direction, delta] : directions) {
        int newX = x + delta.first;
        int newY = y + delta.second;

        if (newX < 0 || newX >= grid.size() || newY < 0 ||
            newY >= grid[0].size()) {
          continue;
        }

        if (grid[newX][newY] == '#') {
          continue;
        }

        if (visited[make_pair(newX, newY)]) {
          continue;
        }

        q.push({newX, newY});
        visited[make_pair(newX, newY)] = true;
        distances[make_pair(newX, newY)] = distances[make_pair(x, y)] + 1;
      }
    }
  }

  auto heuristic(const map<pair<int, int>, uint64_t> &distances,
                 const State &state) -> uint64_t {

    uint64_t totalDistance = 0;
    for (const auto &position : state) {
      totalDistance += distances.at(position);
    }
    return (totalDistance + state.size() - 1) / state.size();
  }

  auto findShortestBroadcast(const vector<string> &grid,
                             vector<pair<int, int>> &starts) -> uint64_t {

    vector<pair<int, int>> shelters = this->findAllShelters(grid);
    map<pair<int, int>, uint64_t> distances;
    for (const auto shelter : shelters) {
      this->calculateDistanceToShelter(grid, shelter, distances);
    }

    priority_queue<Node, vector<Node>, Compare> pq;
    unordered_map<State, uint64_t, StateHash> bestCost;

    State initial = starts;
    bestCost[initial] = 0;
    pq.push({initial, 0, this->heuristic(distances, initial)});

    while (!pq.empty()) {

      Node current = pq.top();
      pq.pop();

      auto it = bestCost.find(current.positions);
      if (it == bestCost.end() || current.g != it->second) {
        continue;
      }

      if (this->checkAllShelters(grid, current.positions)) {
        return current.g;
      }

      for (const auto &[direction, delta] : directions) {
        State next;

        for (const auto &[x, y] : current.positions) {
          int newX = x + delta.first;
          int newY = y + delta.second;

          if (newX < 0 || newX >= grid.size() || newY < 0 ||
              newY >= grid[0].size()) {
            next.push_back({x, y});
            continue;
          }

          if (grid[newX][newY] == '#') {
            next.push_back({x, y});
            continue;
          }

          next.push_back({newX, newY});
        }

        uint64_t newG = current.g + 1;

        auto it = bestCost.find(next);

        if (it != bestCost.end() && newG >= it->second) {
          continue;
        }

        uint64_t h = this->heuristic(distances, next);
        bestCost[next] = newG;
        pq.push({next, newG, newG + h});
      }
    }

    return UINT64_MAX;
  }

public:
  Solution(string fileName) {
    this->fin.open(fileName, ios::in);
    this->parse();
    this->fin.close();
  }

  auto part1() -> uint64_t {
    uint64_t score = 1;

    for (const auto &grid : this->grids) {
      uint64_t lengths = 0;
      vector<pair<int, int>> starts = this->findRobots(grid);

      for (const auto &start : starts) {
        lengths += this->findPathLength(grid, start);
      }

      score *= lengths;
    }

    return score;
  }

  auto part2() -> uint64_t {
    uint64_t score = 1;

    for (const auto &grid : this->grids) {
      vector<pair<int, int>> starts = this->findRobots(grid);
      uint64_t shortest = this->findShortestBroadcast(grid, starts);
      score *= shortest;
    }

    return score;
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