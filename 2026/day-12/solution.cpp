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

enum Direction { T, L, R, B };
const array<pair<int, int>, 4> directions = {
    make_pair(0, 1), make_pair(1, 0), make_pair(0, -1), make_pair(-1, 0)};

class Room {
private:
  string id;
  vector<string> recursive;
  vector<string> mundane;
  map<int, map<pair<Direction, Direction>, uint64_t>> distances;
  pair<int, int> top, bottom, left, right;

  auto getDirection(Direction direction) -> pair<int, int> {
    switch (direction) {
    case T:
      return this->top;
    case L:
      return this->left;
    case R:
      return this->right;
    case B:
      return this->bottom;
    }
  }

  auto getNeighbors(pair<int, int> pos) -> vector<pair<int, int>> {
    vector<pair<int, int>> neighbors;
    for (auto direction : directions) {
      int row = pos.first + direction.first;
      int col = pos.second + direction.second;
      if (row < 0 || row >= this->mundane.size() || col < 0 ||
          col >= this->mundane.size()) {
        continue;
      }
      neighbors.push_back({row, col});
    }

    return neighbors;
  }

  auto isWall(pair<int, int> pos) -> bool {
    return this->mundane[pos.first][pos.second] == '#';
  }

  auto calculateDistance(Direction start, Direction end) -> uint64_t {
    auto startPos = this->getDirection(start);
    auto endPos = this->getDirection(end);

    queue<pair<int, int>> q;
    map<pair<int, int>, bool> visited;
    map<pair<int, int>, uint64_t> distance;

    q.push(startPos);
    visited[startPos] = true;
    distance[startPos] = 0;

    while (!q.empty()) {
      auto current = q.front();
      q.pop();
      if (current == endPos) {
        return distance[current];
      }
      for (auto neighbor : this->getNeighbors(current)) {
        if (visited[neighbor]) {
          continue;
        }
        if (this->isWall(neighbor)) {
          continue;
        }
        q.push(neighbor);
        visited[neighbor] = true;
        distance[neighbor] = distance[current] + 1;
      }
    }

    return UINT64_MAX;
  }

  auto calculateDistances() -> map<pair<Direction, Direction>, uint64_t> {
    map<pair<Direction, Direction>, uint64_t> result;

    for (auto start : {T, L, R, B}) {
      for (auto end : {T, L, R, B}) {
        if (start == end)
          continue;
        result[{start, end}] = this->calculateDistance(start, end);
      }
    }

    return result;
  }

public:
  Room(string id) { this->id = id; }

  void build() {
    int half = this->mundane.size() / 2;
    this->top = {0, half};
    this->bottom = {this->mundane.size() - 1, half};
    this->left = {half, 0};
    this->right = {half, this->mundane.size() - 1};

    if (!this->mundane.empty()) {
      this->distances[0] = this->calculateDistances();
    }
  }

  void addRecursive(string line) { this->recursive.push_back(line); }

  void addMundane(string line) { this->mundane.push_back(line); }

  auto getDistance(int level, Direction from, Direction to) const -> uint64_t {
    return this->distances.at(level).at({from, to});
  }

  auto setDistances(int level,
                    map<pair<Direction, Direction>, uint64_t> distances)
      -> void {
    this->distances[level] = std::move(distances);
  }

  auto getRecursive() const -> const vector<string> & {
    return this->recursive;
  }
};

struct Node {
  int id;
  Direction side;

  bool operator<(const Node &other) const {
    return tie(this->id, this->side) < tie(other.id, other.side);
  }
};

struct Edge {
  Node to;
  uint64_t cost;
};

using Graph = map<Node, vector<Edge>>;

class Solution {
private:
  fstream fin;
  map<string, Room> rooms;
  int n;

  void parse() {
    string line;
    string room;
    this->n = 0;

    while (getline(this->fin, line)) {
      if (line.empty()) {
        continue;
      }
      if (line.find("Room") != string::npos) {
        char letter;
        sscanf(line.c_str(), "Room \"%c\":", &letter);
        room = string(1, letter);
        this->rooms.insert_or_assign(room, Room(room));
        continue;
      }

      Room &currentRoom = this->rooms.at(room);

      if (line[0] == '#' || line[0] == '.') {
        currentRoom.addMundane(line);
        this->n = line.length();
      } else {
        currentRoom.addRecursive(line);
      }
    }

    for (auto &[id, room] : this->rooms) {
      room.build();
    }
  }

  auto nodeId(int row, int col, Direction side) -> Node {
    return {row * this->n + col, side};
  }

  auto addEdge(Graph &graph, Node from, Node to, uint64_t cost) -> void {
    graph[from].push_back({to, cost});
    graph[to].push_back({from, cost});
  }

  auto buildInternalEdges(const Room &room, Graph &graph, int childLevel)
      -> void {
    const auto &recursive = room.getRecursive();
    const Direction directions[] = {T, L, R, B};

    for (int row = 0; row < this->n; row++) {
      for (int col = 0; col < this->n; col++) {

        string roomId = string(1, recursive[row][col]);
        const Room &child = this->rooms.at(roomId);

        for (int i = 0; i < 4; i++) {
          for (int j = i + 1; j < 4; j++) {

            Direction from = directions[i];
            Direction to = directions[j];

            Node fromNode = this->nodeId(row, col, from);
            Node toNode = this->nodeId(row, col, to);

            uint64_t cost = child.getDistance(childLevel, from, to);

            this->addEdge(graph, fromNode, toNode, cost);
          }
        }
      }
    }
  }

  auto buildExternalEdges(Graph &graph) -> void {
    for (int row = 0; row < this->n; row++) {
      for (int col = 0; col < this->n; col++) {

        if (col + 1 < this->n) {
          Node right = this->nodeId(row, col, R);
          Node left = this->nodeId(row, col + 1, L);
          uint64_t cost = 1;
          this->addEdge(graph, right, left, cost);
        }

        if (row + 1 < this->n) {
          Node bottom = this->nodeId(row, col, B);
          Node top = this->nodeId(row + 1, col, T);
          uint64_t cost = 1;
          this->addEdge(graph, bottom, top, cost);
        }
      }
    }
  }

  auto buildGraph(const Room &room, int childLevel) -> Graph {
    Graph graph;

    this->buildInternalEdges(room, graph, childLevel);
    this->buildExternalEdges(graph);

    return graph;
  }

  auto dijkstra(Graph &graph, const vector<Node> &sources)
      -> map<Node, uint64_t> {

    using State = tuple<uint64_t, int, Direction>;

    map<Node, uint64_t> distances;
    priority_queue<State, vector<State>, greater<State>> pq;

    for (const Node &source : sources) {
      distances[source] = 0;
      pq.push({0, source.id, source.side});
    }

    while (!pq.empty()) {
      auto [currentDistance, id, side] = pq.top();
      pq.pop();

      Node current = {id, side};

      if (currentDistance != distances[current]) {
        continue;
      }

      for (const Edge &edge : graph.at(current)) {
        if (edge.cost == UINT64_MAX) {
          continue;
        }

        uint64_t newDistance = currentDistance + edge.cost;
        auto it = distances.find(edge.to);

        if (it == distances.end() || newDistance < it->second) {
          distances[edge.to] = newDistance;
          pq.push({newDistance, edge.to.id, edge.to.side});
        }
      }
    }

    return distances;
  }

  auto getBoundaryNodes(Direction side) -> vector<Node> {
    vector<Node> nodes;

    for (int i = 0; i < this->n; i++) {
      switch (side) {
      case T:
        nodes.push_back(nodeId(0, i, T));
        break;
      case B:
        nodes.push_back(nodeId(this->n - 1, i, B));
        break;
      case L:
        nodes.push_back(nodeId(i, 0, L));
        break;
      case R:
        nodes.push_back(nodeId(i, this->n - 1, R));
        break;
      }
    }

    return nodes;
  }

  auto getMinDistance(const map<Node, uint64_t> &distances,
                      const vector<Node> &boundaryNodes) -> uint64_t {
    uint64_t minDistance = UINT64_MAX;
    for (const Node &node : boundaryNodes) {
      auto it = distances.find(node);
      if (it == distances.end()) {
        continue;
      }
      minDistance = min(minDistance, it->second);
    }
    return minDistance;
  }

  auto calculateRoomDistances(const Room &room, int childLevel)
      -> map<pair<Direction, Direction>, uint64_t> {

    Graph graph = this->buildGraph(room, childLevel);
    map<pair<Direction, Direction>, uint64_t> distances;

    for (auto from : {T, L, R, B}) {
      auto sources = this->getBoundaryNodes(from);
      auto nodeDistances = this->dijkstra(graph, sources);

      for (auto to : {T, L, R, B}) {
        if (from == to)
          continue;

        auto targets = this->getBoundaryNodes(to);

        distances[{from, to}] = this->getMinDistance(nodeDistances, targets);
      }
    }

    return distances;
  }

  auto buildLevels(int maxLevel) -> void {
    for (int level = 1; level <= maxLevel; level++) {
      for (auto &[id, room] : this->rooms) {
        if (room.getRecursive().empty()) {
          continue;
        }

        auto distances = this->calculateRoomDistances(room, level - 1);

        room.setDistances(level, std::move(distances));
      }
    }
  }

public:
  Solution(string fileName) {
    this->fin.open(fileName, ios::in);
    this->parse();
    this->fin.close();
  }

  auto part1() -> uint64_t {
    this->buildLevels(9);

    const Room &topRoom = this->rooms.at("T");

    return topRoom.getDistance(9, L, R);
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