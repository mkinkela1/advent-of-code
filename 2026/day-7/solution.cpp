#include "../../utils/format_duration.h"
#include "../../utils/split.h"
#include <algorithm>
#include <array>
#include <chrono>
#include <cmath>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <numeric>
#include <map>
#include <queue>
#include <set>
#include <stack>
#include <tuple>
#include <unordered_map>
#include <utility>
#include <vector>

using namespace std;

enum class Relationship {
  EXACTLY, // A is at 10606,13707
  BETWEEN, // B is +17,-161 from A
  FROM     // D is between E and B
};

class Node {
  private:
    string name;
    Relationship relationship;
    Node *left, *right;

  public:
    Node(string name, Relationship relationship, Node* left, Node* right) : name(name), relationship(relationship), left(left), right(right) {}
};

struct Clause {
  string subject;
  Relationship kind;
  string a, b; // FROM: a = anchor; BETWEEN: a and b endpoints
  int dx = 0, dy = 0;
};

class Solution {
private:
  fstream fin;
  map<string, tuple<string, string, Relationship, pair<int, int>>> relations;
  vector<Clause> clauses;

  map<string, int> colIndex;
  int nodeCols = 0;
  vector<vector<long long>> matrix;

  void parse() {
    string line;
    char name[100];
    char left[100];
    char right[100];
    int x, y;
    Relationship relationship;
    while (getline(this->fin, line)) {
      if (line.find("is at") != string::npos) {

        sscanf(line.c_str(), "%s is at %d,%d", name, &x, &y);
        this->relations[name] = make_tuple("", "", Relationship::EXACTLY, make_pair(x, y));
        this->clauses.push_back(Clause{name, Relationship::EXACTLY, "", "", x, y});
      } else if (line.find("from") != string::npos) {

        sscanf(line.c_str(), "%s is %d,%d from %s", name, &x, &y, left);
        this->relations[name] = make_tuple(left, "", Relationship::FROM, make_pair(x, y));
        this->clauses.push_back(Clause{name, Relationship::FROM, left, "", x, y});
      } else if (line.find("between") != string::npos) {

        sscanf(line.c_str(), "%s is between %s and %s", name, left, right);
        this->relations[name] = make_tuple(left, right, Relationship::BETWEEN, make_pair(0, 0));
        this->clauses.push_back(Clause{name, Relationship::BETWEEN, left, right, 0, 0});
      }
    }
  }

  auto buildTree(string current) -> pair<int, int> {
    auto [left, right, relationship, coords] = this->relations[current];
    if (relationship == Relationship::EXACTLY) {

      return coords;
    } else if (relationship == Relationship::BETWEEN) {

      auto leftCoords = buildTree(left);
      auto rightCoords = buildTree(right);
      return make_pair((leftCoords.first + rightCoords.first) / 2, (leftCoords.second + rightCoords.second) / 2);
    } else if (relationship == Relationship::FROM) {
      auto leftCoords = buildTree(left);
      return make_pair(leftCoords.first + coords.first, leftCoords.second + coords.second);
    }

    return coords;
  }

  auto columnOf(const string &name) -> int {
    if (name == "SHOVEL")
      return 0;
    if (name == "X")
      return 1;
    auto it = colIndex.find(name);
    if (it != colIndex.end())
      return it->second;
    int c = nodeCols++;
    colIndex[name] = c;
    return c;
  }

  void createMatrix() {
    colIndex.clear();
    nodeCols = 2;
    matrix.clear();

    for (const Clause &c : clauses) {
      columnOf(c.subject);
      if (c.kind == Relationship::FROM)
        columnOf(c.a);
      else if (c.kind == Relationship::BETWEEN) {
        columnOf(c.a);
        columnOf(c.b);
      }
    }

    const int width = nodeCols + 2;
    matrix.reserve(clauses.size());
    for (const Clause &c : clauses) {
      vector<long long> row(width, 0);
      if (c.kind == Relationship::EXACTLY) {
        row[columnOf(c.subject)] = 1;
        row[nodeCols] = c.dx;
        row[nodeCols + 1] = c.dy;
      } else if (c.kind == Relationship::FROM) {
        row[columnOf(c.subject)] = 1;
        row[columnOf(c.a)] = -1;
        row[nodeCols] = c.dx;
        row[nodeCols + 1] = c.dy;
      } else {
        int mid = columnOf(c.subject);
        row[mid] = 2;
        row[columnOf(c.a)] = -1;
        row[columnOf(c.b)] = -1;
      }
      matrix.push_back(std::move(row));
    }
  }

  void pivot(int col, int pivotRow) {
    const int width = nodeCols + 2;
    const int rows = static_cast<int>(matrix.size());
    long long pv = matrix[pivotRow][col];
    for (int k = 0; k < rows; k++) {
      if (k == pivotRow || matrix[k][col] == 0)
        continue;
      long long factor = matrix[k][col];
      long long g = std::gcd(abs(pv), abs(factor));
      long long pvs = pv / g, fs = factor / g;
      for (int c = 0; c < width; c++)
        matrix[k][c] = matrix[k][c] * pvs - matrix[pivotRow][c] * fs;
    }
  }

  void eliminate() {
    int pivotRow = 0;
    const int rows = static_cast<int>(matrix.size());
    for (int j = 0; j < nodeCols && pivotRow < rows; j++) {
      int i = pivotRow;
      while (i < rows && matrix[i][j] == 0)
        i++;
      if (i == rows)
        continue;
      swap(matrix[pivotRow], matrix[i]);
      pivot(j, pivotRow);
      pivotRow++;
    }
  }

  auto extract(int varCol) -> pair<int, int> {
    for (const vector<long long> &row : matrix) {
      if (row[varCol] == 0)
        continue;
      bool isolated = true;
      for (int j = 0; j < nodeCols; j++) {
        if (j != varCol && row[j] != 0) {
          isolated = false;
          break;
        }
      }
      if (!isolated)
        continue;
      long long scale = row[varCol];
      long long rx = row[nodeCols];
      long long ry = row[nodeCols + 1];
      if (scale < 0) {
        scale = -scale;
        rx = -rx;
        ry = -ry;
      }
      if (rx % scale != 0 || ry % scale != 0)
        continue;
      return {static_cast<int>(rx / scale), static_cast<int>(ry / scale)};
    }
    return {0, 0};
  }

  auto solve() -> pair<int, int> {
    createMatrix();
    eliminate();
    return extract(1); // X
  }

public:
  Solution(string fileName) {
    this->fin.open(fileName, ios::in);
    this->parse();
    this->fin.close();
  }

  auto part1() -> string { 
    auto coords = this->buildTree("SHOVEL");
    return to_string(coords.first) + "," + to_string(coords.second);
   }

  auto part2() -> string { 
    auto [x, y] = solve();
    return to_string(x) + "," + to_string(y);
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