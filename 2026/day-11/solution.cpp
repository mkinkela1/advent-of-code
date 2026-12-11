#include "../../utils/format_duration.h"
#include "../../utils/split.h"
#include <algorithm>
#include <chrono>
#include <fstream>
#include <iostream>
#include <utility>
#include <vector>

using namespace std;

enum Operation { ACC, SUB };

enum Condition {
  IF_GREATER_THAN,
  IF_LESS_THAN,
};

struct Instruction {
  Operation op;
  long long x;
  optional<Condition> cond;
  optional<long long> cond_value;
  string line;
};

class Solution {
private:
  fstream fin;
  vector<Instruction> instructions;

  void parse() {
    string line;
    while (getline(this->fin, line)) {
      if (line.find("acc = acc") != string::npos) {
        if (line.find("if") != string::npos) {
          // acc = acc + -10558811491615 if acc < -10657700618650
          long long x, cond_value;
          char cond[10];
          sscanf(line.c_str(), "acc = acc + %lld if acc %s %lld", &x, cond,
                 &cond_value);
          this->instructions.push_back(
              {ACC, x, cond[0] == '>' ? IF_GREATER_THAN : IF_LESS_THAN,
               cond_value, line});
        } else { // acc = acc + 1584156066
          long long x;
          sscanf(line.c_str(), "acc = acc + %lld", &x);
          this->instructions.push_back({ACC, x, nullopt, nullopt, line});
        }
      } else {
        if (line.find("if") != string::npos) {
          // acc = -3604367719545 - acc if acc < -1799808611406
          long long x, cond_value;
          char cond[10];
          sscanf(line.c_str(), "acc = %lld - acc if acc %s %lld", &x, cond,
                 &cond_value);
          this->instructions.push_back(
              {SUB, x, cond[0] == '>' ? IF_GREATER_THAN : IF_LESS_THAN,
               cond_value, line});
        } else { // acc = -88985915785453 - acc
          long long x;
          sscanf(line.c_str(), "acc = %lld - acc", &x);
          this->instructions.push_back({SUB, x, nullopt, nullopt, line});
        }
      }
    }
  }

  auto checkCondition(long long acc, const Instruction &instruction) -> bool {
    if (instruction.cond.value() == IF_GREATER_THAN &&
        instruction.cond_value.has_value()) {
      return acc > instruction.cond_value.value();
    } else if (instruction.cond.value() == IF_LESS_THAN &&
               instruction.cond_value.has_value()) {
      return acc < instruction.cond_value.value();
    }
    return false;
  }

  auto executeOperation(long long &acc, const Instruction &instruction)
      -> void {
    if (instruction.cond.has_value() && checkCondition(acc, instruction)) {
      if (instruction.op == ACC) {
        acc += instruction.x;
      } else {
        acc = instruction.x - acc;
      }
    } else if (!instruction.cond.has_value()) {
      if (instruction.op == ACC) {
        acc += instruction.x;
      } else {
        acc = instruction.x - acc;
      }
    }
  }

public:
  Solution(string fileName) {
    this->fin.open(fileName, ios::in);
    this->parse();
    this->fin.close();
  }

  auto part1(long long acc = 2026) -> long long {
    for (const auto &instruction : this->instructions) {
      executeOperation(acc, instruction);
    }
    return acc;
  }

  auto part2() -> long long {
    vector<pair<long long, long long>> candidates = {{2026, 2026}};
    vector<Instruction> reversed_instructions = this->instructions;
    reverse(reversed_instructions.begin(), reversed_instructions.end());

    for (auto instruction : reversed_instructions) {
      vector<pair<long long, long long>> new_candidates;
      for (auto [a, b] : candidates) {
        long long new_a, new_b;

        if (instruction.op == ACC) {
          new_a = a - instruction.x;
          new_b = b - instruction.x;

        } else {
          new_a = instruction.x - a;
          new_b = instruction.x - b;

          if (new_a > new_b)
            swap(new_a, new_b);
        }

        if (instruction.cond.has_value()) {

          if (instruction.cond.value() == IF_GREATER_THAN &&
              instruction.cond_value.has_value()) {
            new_candidates.push_back(
                {max(new_a, instruction.cond_value.value() + 1), new_b});
            new_candidates.push_back(
                {a, min(b, instruction.cond_value.value())});
          }
          if (instruction.cond.value() == IF_LESS_THAN &&
              instruction.cond_value.has_value()) {
            new_candidates.push_back(
                {new_a, min(new_b, instruction.cond_value.value() - 1)});
            new_candidates.push_back(
                {max(a, instruction.cond_value.value()), b});
          }

        } else {
          new_candidates.push_back({new_a, new_b});
        }
      }

      sort(new_candidates.begin(), new_candidates.end());
      vector<pair<long long, long long>> ranges;

      for (auto [a, b] : new_candidates) {
        if (a > b)
          continue;
        if (!ranges.empty() && a <= ranges.back().second + 1 &&
            b >= ranges.back().first - 1) {
          auto &last = ranges.back();
          last.first = min(last.first, a);
          last.second = max(last.second, b);
        } else {
          ranges.push_back({a, b});
        }
      }

      candidates = ranges;
    }
    long long result = 0;
    for (auto [a, b] : candidates) {
      result += b - a + 1;
    }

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