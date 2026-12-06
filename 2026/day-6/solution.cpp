#include "../../utils/format_duration.h"
#include "../../utils/split.h"
#include "../../utils/manhattan.h"
#include <array>
#include <chrono>
#include <cmath>
#include <fstream>
#include <iostream>
#include <map>
#include <queue>
#include <set>
#include <tuple>
#include <utility>
#include <vector>

using namespace std;

class Solution {
private:
  fstream fin;
  map<int, vector<int>> graph;
  vector<int> corner_nodes;
  int grid_size;

  void parse() {
    string line;
    while (getline(this->fin, line)) {
      vector<string> nodes = split(line, "-");
      int node = stoi(nodes[0]);
      vector<string> to_nodes = split(nodes[1], ",");
      for (auto to_node : to_nodes) {
        this->graph[node].push_back(stoi(to_node));
        this->graph[stoi(to_node)].push_back(node);
      }
    }

    for (auto [node, to_nodes] : this->graph) {
      if (to_nodes.size() == 2) {
        this->corner_nodes.push_back(node);
      }
    }

    this->grid_size = int(sqrt(this->graph.size()));
  }

  auto IsEquidistantToCorners(int node) -> bool {
    queue<int> q;
    map<int, int> distances;
    map<int, bool> visited;

    q.push(node);
    distances[node] = 0;
    visited[node] = true;

    while (!q.empty()) {
      int current = q.front();
      q.pop();
      
      for (auto neighbor : this->graph[current]) {
        if (!visited[neighbor]) {
          visited[neighbor] = true;
          q.push(neighbor);
          distances[neighbor] = distances[current] + 1;
        }
      }
    }
    
    set<int> corner_distances;
    for (auto corner_node : this->corner_nodes) {
      corner_distances.insert(distances[corner_node]);
    }
    return corner_distances.size() == 1;
  }

  auto getDistance(int start, int end) -> int {
    queue<int> q;
    map<int, int> distances;
    map<int, bool> visited;

    q.push(start);
    distances[start] = 0;
    visited[start] = true;
    
    while (!q.empty()) {
      int current = q.front();
      q.pop();

      if(current == end) {
        return distances[current];
      }
      
      for (auto neighbor : this->graph[current]) {
        if (!visited[neighbor]) {
          visited[neighbor] = true;
          q.push(neighbor);
          distances[neighbor] = distances[current] + 1;
        }
      }
    }
    return distances[end];
  }

  auto getCenterNode() -> int {
    for(auto [node, to_nodes] : this->graph) {
      if(this->IsEquidistantToCorners(node)) {
        return node;
      }
    }
    return -1;
  }

public:
  Solution(string fileName) {
    this->fin.open(fileName, ios::in);
    this->parse();
    this->fin.close();
  }

  auto part1() -> int { 
    return this->getCenterNode();
   }

  auto part2(pair<int, int> one, pair<int, int> two, pair<int, int> three, int id) -> pair<int, int> { 
    int distanceToOne = this->getDistance(1, id);
    int distanceToTwo = this->getDistance(2, id);
    int distanceToThree = this->getDistance(3, id);

    int topLeft, bottomLeft, topRight, bottomRight;
    for(auto corner : this->corner_nodes) {
      int dCornerToOne = this->getDistance(corner, 1);
      int dCornerToTwo = this->getDistance(corner, 2);
      int dCornerToThree = this->getDistance(corner, 3);

      if(dCornerToOne < dCornerToThree && dCornerToOne < dCornerToTwo) {
        topLeft = corner;
      }
      if(dCornerToOne > dCornerToThree && dCornerToOne > dCornerToTwo) {
        bottomRight = corner;
      }
      if(dCornerToTwo < dCornerToThree && dCornerToTwo < dCornerToOne) {
        topRight = corner;
      }
      if(dCornerToTwo > dCornerToThree && dCornerToTwo > dCornerToOne) {
        bottomLeft = corner;
      }
    }

    int d1tl = this->getDistance(topLeft, 1);
    int d1bl = this->getDistance(bottomLeft, 1);

    // y2-y1 = D => 40
    // y1+y2 = W => abs(d1tl - d1bl - 2 * one.second) => 78
    // y2 = D+W/2
    // y1 = W - y2
    
    int D = this->grid_size - 1;
    int W = abs(-d1tl - d1bl - 2 * one.second);
    
    int y2 = (D + W) / 2;
    int y1 = W - y2;

    // x = abs(d1tl-one.first-one.second-y1)

    int x = -d1tl + one.first + one.second - y1;

    pair<int, int> ptl = make_pair(x, y1);
    pair<int, int> pbl = make_pair(x, y2);
    pair<int, int> ptr = make_pair(x + D, y1);

    int d_tl_id = this->getDistance(topLeft, id);

    for(int x = ptl.first; x <= ptr.first; x++) {
      for(int y = ptl.second; y <= pbl.second; y++) {
        pair<int, int> current = make_pair(x, y);

        if(manhattan(current, one) != distanceToOne ) continue;
        if(manhattan(current, two) != distanceToTwo ) continue;
        if(manhattan(current, three) != distanceToThree ) continue;
        
        if(manhattan(current, ptl) != d_tl_id) continue;

        return current;
      }
    }

    return {-1, -1};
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
  auto part2TestResult = test2.part2(make_pair(11, 20), make_pair(10, 22), make_pair(12, 20), 7);
  end = chrono::high_resolution_clock::now();
  duration = chrono::duration_cast<chrono::microseconds>(end - start);
  cout << "Part 2 test: " << part2TestResult.first << "," << part2TestResult.second
       << " (Time: " << format_duration(duration) << ")" << endl;

  start = chrono::high_resolution_clock::now();
  auto part2Result = aoc.part2(make_pair(47, 30), make_pair(29, 59), make_pair(56, 35), 2026);
  end = chrono::high_resolution_clock::now();
  duration = chrono::duration_cast<chrono::microseconds>(end - start);
  cout << "Part 2: " << part2Result.first << "," << part2Result.second << " (Time: " << format_duration(duration)
       << ")" << endl;

  return 0;
}