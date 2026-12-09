#include "../../utils/format_duration.h"
#include "../../utils/split.h"
#include "../../utils/union_find.h"
#include <array>
#include <chrono>
#include <fstream>
#include <iostream>
#include <map>
#include <optional>
#include <string_view>
#include <vector>

using namespace std;

const map<char, uint64_t> printTime = {
    {'#', 0}, {'.', 0}, {'|', 2},  {'-', 3},
    {'F', 5}, {'7', 7}, {'L', 11}, {'J', 13},
};

constexpr array<int, 4> dx{-1, 1, 0, 0};
constexpr array<int, 4> dy{0, 0, -1, 1};

struct PipeRepairState {
  vector<vector<int>> rid;
  vector<array<optional<bool>, 4>> edge;
  UnionFind uf;
  int nCells = 0;

  auto id(int i, int j) const -> int { return rid[i][j]; }

  auto inBounds(const vector<string> &grid, int i, int j) const -> bool {
    int n = grid.size();
    return i >= 0 && i < n && j >= 0 && j < n;
  }

  auto isCell(char c) -> bool { return c != '#'; }
};

class Solution {
private:
  fstream fin;
  vector<string> grid;

  void parse() {
    string line;
    while (getline(this->fin, line)) {
      this->grid.push_back(line);
    }
  }

  auto calculatePrintTime(vector<string> grid) -> uint64_t {
    uint64_t time = 0;
    for (int i = 0; i < grid.size(); i++) {
      for (int j = 0; j < grid[i].size(); j++) {
        time += printTime.at(grid[i][j]) * (1 + i + 1000 * j);
      }
    }
    return time;
  }

  static auto pairConnects(optional<bool> a, optional<bool> b) -> bool {
    return a.has_value() && b.has_value() && *a && *b;
  }

  static auto pairBlocked(optional<bool> a, optional<bool> b) -> bool {
    return a.has_value() && b.has_value() && !*a && !*b;
  }

  static auto blocksConn(char c, string_view blocked) -> bool {
    return blocked.find(c) != string_view::npos;
  }

  static auto oppDir(int d) -> int {
    constexpr array<int, 4> opp{1, 0, 3, 2};
    return opp[d];
  }

  static auto opens(char t, int dir) -> bool {
    if (t == '.' || t == '#')
      return false;
    switch (dir) {
    case 0:
      return t == '|' || t == 'L' || t == 'J';
    case 1:
      return t == '|' || t == '7' || t == 'F';
    case 2:
      return t == '-' || t == '7' || t == 'J';
    default:
      return t == '-' || t == 'L' || t == 'F';
    }
  }

  auto buildPipeRepairState(const vector<string> &grid) -> PipeRepairState {
    int rows = static_cast<int>(grid.size());
    int cols = rows ? static_cast<int>(grid[0].size()) : 0;
    vector<vector<int>> rid(rows, vector<int>(cols, -1));
    int nCells = 0;
    for (int i = 0; i < rows; i++) {
      for (int j = 0; j < cols; j++) {
        if (grid[i][j] != '#')
          rid[i][j] = nCells++;
      }
    }
    return PipeRepairState{std::move(rid),
                           vector<array<optional<bool>, 4>>(nCells),
                           UnionFind(nCells), nCells};
  }

  auto getConnectionUp(vector<string> grid, int i, int j,
                       PipeRepairState *state = nullptr) -> optional<bool> {

    if (i == 0)
      return false;
    char up = grid[i - 1][j];
    if (up == '#')
      return false;

    if (state != nullptr) {
      auto e = state->edge[state->id(i, j)][0];
      if (e.has_value())
        return e;
    }
    if (blocksConn(up, "#-LJ"))
      return false;
    if (blocksConn(up, "|F7"))
      return true;
    return nullopt;
  }

  auto getConnectionDown(vector<string> grid, int i, int j,
                         PipeRepairState *state = nullptr) -> optional<bool> {

    int n = grid.size();
    if (i == n - 1)
      return false;
    char down = grid[i + 1][j];
    if (down == '#')
      return false;

    if (state != nullptr) {
      auto e = state->edge[state->id(i, j)][1];
      if (e.has_value())
        return e;
    }
    if (blocksConn(down, "#-F7"))
      return false;
    if (blocksConn(down, "|LJ"))
      return true;
    return nullopt;
  }

  auto getConnectionLeft(vector<string> grid, int i, int j,
                         PipeRepairState *state = nullptr) -> optional<bool> {
    if (j == 0)
      return false;
    char left = grid[i][j - 1];
    if (left == '#')
      return false;

    if (state != nullptr) {
      auto e = state->edge[state->id(i, j)][2];
      if (e.has_value())
        return e;
    }
    if (blocksConn(left, "#|7J"))
      return false;
    if (blocksConn(left, "-FL"))
      return true;
    return nullopt;
  }

  auto getConnectionRight(vector<string> grid, int i, int j,
                          PipeRepairState *state = nullptr) -> optional<bool> {
    if (j == static_cast<int>(grid[i].size()) - 1)
      return false;
    char right = grid[i][j + 1];
    if (right == '#')
      return false;
    if (state != nullptr) {
      auto e = state->edge[state->id(i, j)][3];
      if (e.has_value())
        return e;
    }
    if (blocksConn(right, "#|FL"))
      return false;
    if (blocksConn(right, "-7J"))
      return true;
    return nullopt;
  }

  auto getConnection(vector<string> &grid, int i, int j, int d,
                     PipeRepairState &state) -> optional<bool> {
    switch (d) {
    case 0:
      return getConnectionUp(grid, i, j, &state);
    case 1:
      return getConnectionDown(grid, i, j, &state);
    case 2:
      return getConnectionLeft(grid, i, j, &state);
    default:
      return getConnectionRight(grid, i, j, &state);
    }
  }

  auto setEdge(PipeRepairState &state, int i, int j, int d, bool v) -> bool {
    int id = state.id(i, j);
    if (state.edge[id][d].has_value() && state.edge[id][d] == v)
      return false;
    state.edge[id][d] = v;
    return true;
  }

  auto confirmsConnect(vector<string> &grid, int i, int j, int d,
                       PipeRepairState &state) -> bool {
    int ni = i + dx[d];
    int nj = j + dy[d];
    if (!state.inBounds(grid, ni, nj) || grid[ni][nj] == '#')
      return false;
    char a = grid[i][j];
    char b = grid[ni][nj];
    if (a == '.' || b == '.')
      return false;
    return opens(a, d) && opens(b, oppDir(d));
  }

  auto setConfirmedEdge(vector<string> &grid, int i, int j, int d,
                        PipeRepairState &state) -> bool {
    int ni = i + dx[d];
    int nj = j + dy[d];
    if (!state.inBounds(grid, ni, nj) || grid[ni][nj] == '#')
      return false;
    bool changed = setEdge(state, i, j, d, true);
    changed |= setEdge(state, ni, nj, oppDir(d), true);
    state.uf.unionSet(state.id(i, j), state.id(ni, nj));
    return changed;
  }

  auto seedEdgesFromFixed(vector<string> &grid, PipeRepairState &state)
      -> void {
    for (int i = 0; i < static_cast<int>(grid.size()); i++) {
      for (int j = 0; j < static_cast<int>(grid[i].size()); j++) {
        if (grid[i][j] == '#' || grid[i][j] == '.')
          continue;
        for (int d = 0; d < 4; d++) {
          if (confirmsConnect(grid, i, j, d, state))
            setConfirmedEdge(grid, i, j, d, state);
        }
      }
    }
  }

  auto applyComponentForbids(PipeRepairState &state, const vector<string> &grid)
      -> bool {
    bool changed = false;
    for (int i = 0; i < static_cast<int>(grid.size()); i++) {
      for (int j = 0; j < static_cast<int>(grid[i].size()); j++) {
        if (grid[i][j] == '#')
          continue;
        for (int d = 0; d < 4; d++) {
          int ni = i + dx[d];
          int nj = j + dy[d];
          if (!state.inBounds(grid, ni, nj) || grid[ni][nj] == '#')
            continue;
          int a = state.id(i, j);
          int b = state.id(ni, nj);
          if (!state.uf.same(a, b))
            continue;
          if (state.edge[a][d].has_value() && *state.edge[a][d])
            continue;
          changed |= setEdge(state, i, j, d, false);
          changed |= setEdge(state, ni, nj, oppDir(d), false);
        }
      }
    }
    return changed;
  }

  auto processLeaves(vector<string> &grid, PipeRepairState &state) -> bool {
    bool changed = false;
    for (int i = 0; i < static_cast<int>(grid.size()); i++) {
      for (int j = 0; j < static_cast<int>(grid[i].size()); j++) {
        if (grid[i][j] != '.')
          continue;
        int incoming = 0;
        int dIn = -1;
        for (int d = 0; d < 4; d++) {
          optional<bool> must = getConnection(grid, i, j, d, state);
          if (must.has_value() && *must) {
            incoming++;
            dIn = d;
          }
        }
        if (incoming != 1)
          continue;
        changed |= setEdge(state, i, j, dIn, true);
        int ni = i + dx[dIn];
        int nj = j + dy[dIn];
        changed |= setEdge(state, ni, nj, oppDir(dIn), true);
        state.uf.unionSet(state.id(i, j), state.id(ni, nj));
      }
    }
    return changed;
  }

  auto placeConnection(vector<string> &grid, int i, int j,
                       PipeRepairState *state = nullptr) -> bool {
    optional<bool> up = getConnectionUp(grid, i, j, state);
    optional<bool> down = getConnectionDown(grid, i, j, state);
    optional<bool> left = getConnectionLeft(grid, i, j, state);
    optional<bool> right = getConnectionRight(grid, i, j, state);

    char before = grid[i][j];
    if (this->canPlacePipe(up, down, left, right))
      grid[i][j] = '|';
    if (this->canPlaceDash(up, down, left, right))
      grid[i][j] = '-';
    if (this->canPlaceF(up, down, left, right))
      grid[i][j] = 'F';
    if (this->canPlace7(up, down, left, right))
      grid[i][j] = '7';
    if (this->canPlaceL(up, down, left, right))
      grid[i][j] = 'L';
    if (this->canPlaceJ(up, down, left, right))
      grid[i][j] = 'J';

    if (grid[i][j] == before)
      return false;

    if (state != nullptr) {
      for (int d = 0; d < 4; d++) {
        if (confirmsConnect(grid, i, j, d, *state))
          setConfirmedEdge(grid, i, j, d, *state);
      }
    }
    return true;
  }

  auto fullRepair() -> vector<string> {
    vector<string> grid = this->partialRepair();
    PipeRepairState state = buildPipeRepairState(grid);
    seedEdgesFromFixed(grid, state);

    bool changed = true;
    while (changed) {
      changed = false;
      if (processLeaves(grid, state))
        changed = true;
      if (applyComponentForbids(state, grid))
        changed = true;

      bool innerChanged = true;
      while (innerChanged) {
        innerChanged = false;
        for (int i = 0; i < static_cast<int>(grid.size()); i++) {
          for (int j = 0; j < static_cast<int>(grid[i].size()); j++) {
            if (grid[i][j] != '.')
              continue;
            if (placeConnection(grid, i, j, &state))
              innerChanged = true;
          }
        }
        if (innerChanged && applyComponentForbids(state, grid))
          changed = true;
      }
      if (innerChanged)
        changed = true;
    }
    return grid;
  }

  auto canPlacePipe(optional<bool> up, optional<bool> down, optional<bool> left,
                    optional<bool> right) -> bool {
    return pairConnects(up, down) || pairBlocked(left, right);
  }

  auto canPlaceDash(optional<bool> up, optional<bool> down, optional<bool> left,
                    optional<bool> right) -> bool {
    return pairConnects(left, right) || pairBlocked(up, down);
  }

  auto canPlace7(optional<bool> up, optional<bool> down, optional<bool> left,
                 optional<bool> right) -> bool {
    return pairConnects(left, down) || pairBlocked(up, right);
  }

  auto canPlaceL(optional<bool> up, optional<bool> down, optional<bool> left,
                 optional<bool> right) -> bool {
    return pairConnects(right, up) || pairBlocked(down, left);
  }

  auto canPlaceJ(optional<bool> up, optional<bool> down, optional<bool> left,
                 optional<bool> right) -> bool {
    return pairConnects(left, up) || pairBlocked(down, right);
  }

  auto canPlaceF(optional<bool> up, optional<bool> down, optional<bool> left,
                 optional<bool> right) -> bool {
    return pairConnects(right, down) || pairBlocked(up, left);
  }

  auto partialRepair() -> vector<string> {
    vector<string> newGrid = this->grid;
    int n = newGrid.size();
    bool changed = true;

    while (changed) {
      changed = false;

      for (int i = 0; i < n; i++) {
        for (int j = 0; j < static_cast<int>(newGrid[i].size()); j++) {
          if (newGrid[i][j] != '.')
            continue;

          if (this->placeConnection(newGrid, i, j)) {
            changed = true;
          }
        }
      }
    }
    return newGrid;
  }

public:
  Solution(string fileName) {
    this->fin.open(fileName, ios::in);
    this->parse();
    this->fin.close();
  }

  auto part1() -> uint64_t {
    vector<string> newGrid = this->partialRepair();
    return this->calculatePrintTime(newGrid);
  }

  auto part2() -> uint64_t {
    vector<string> grid = this->fullRepair();
    return this->calculatePrintTime(grid);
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