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
#include <sstream>
#include <stack>
#include <tuple>
#include <unordered_map>
#include <utility>
#include <vector>

using namespace std;

enum class Button {
  NO_OP,
  LITERAL_VALUE,
  MULTIPLY,
  DIVIDE,
  REPLACE,
  OCTAL,
  BACKSPACE
};

class Solution {
private:
  fstream fin;
  vector<tuple<Button, int, int>> buttons;

  void parse() {
    string line;
    vector<string> parts;
    while (getline(this->fin, line)) {
      parts = split(line, " ");
      this->buttons.push_back({Button::NO_OP, 0, 0});
      for (string part : parts) {
        this->buttons.push_back(parseButton(part));
      }
    }
  }

  auto parseButton(string part) -> tuple<Button, int, int> {
    // [oct] -> OCTAL
    if (part == "[oct]")
      return {Button::OCTAL, 0, 0};

    // [bksp] -> BACKSPACE
    if (part == "[bksp]")
      return {Button::BACKSPACE, 0, 0};

    // [9] -> LITERAL_VALUE
    if (part.length() == 3) {
      int value;
      sscanf(part.c_str(), "[%d]", &value);
      return {Button::LITERAL_VALUE, value, 0};
    }

    // [*9] -> MULTIPLY
    if (part[1] == '*') {
      int value;
      sscanf(part.c_str(), "[*%d]", &value);
      return {Button::MULTIPLY, value, 0};
    }

    // [/2] -> DIVIDE
    if (part[1] == '/') {
      int value;
      sscanf(part.c_str(), "[/%d]", &value);
      return {Button::DIVIDE, value, 0};
    }

    // [1->9] -> REPLACE
    if (part[2] == '-') {
      int from, to;
      sscanf(part.c_str(), "[%d->%d]", &from, &to);
      return {Button::REPLACE, from, to};
    }

    throw invalid_argument("Invalid button: " + part);
  }

  auto replace(int value, int from, int to) -> int {
    string valueStr = to_string(value);
    for (int i = 0; i < valueStr.length(); i++) {
      if (valueStr[i] == '0' + from) {
        valueStr[i] = '0' + to;
      }
    }
    return stoi(valueStr);
  }

  auto octal(int value) -> int {
    if (value == 0)
      return 0;
    int dec = value;
    stringstream ss;
    ss << std::oct << dec;
    string octal = ss.str();

    return stoi(octal);
  }

  auto append(int value, int digit) -> int { return value * 10 + digit; }

  auto executeButton(tuple<Button, int, int> button, int value) -> int {
    switch (get<0>(button)) {
    case Button::LITERAL_VALUE: {
      return this->append(value, get<1>(button));
    }
    case Button::MULTIPLY: {
      return value * get<1>(button);
    }
    case Button::DIVIDE: {
      return value / get<1>(button);
    }
    case Button::REPLACE: {
      return this->replace(value, get<1>(button), get<2>(button));
    }
    case Button::OCTAL: {
      return this->octal(value);
    }
    case Button::BACKSPACE: {
      return value / 10;
    }
    default:
      return value;
    }
  }

  auto getAllUniqueValues() -> set<int> {
    set<int> values;

    queue<tuple<Button, int, int, uint64_t>> q;
    q.push(make_tuple(Button::NO_OP, 0, 0, 0));

    while (!q.empty()) {
      auto [_, from, to, value] = q.front();
      q.pop();

      values.insert(value);

      for (tuple<Button, int, int> button : this->buttons) {
        if (get<0>(button) == Button::NO_OP)
          continue;

        uint64_t newVal = this->executeButton(button, value);

        if (newVal > 9999)
          continue;

        if (values.find(newVal) != values.end())
          continue;

        q.push(
            make_tuple(get<0>(button), get<1>(button), get<2>(button), newVal));
      }
    }
    return values;
  }

public:
  Solution(string fileName) {
    this->fin.open(fileName, ios::in);
    this->parse();
    this->fin.close();
  }

  auto part1() -> int {
    set<int> values;

    for (tuple<Button, int, int> button1 : this->buttons) {
      for (tuple<Button, int, int> button2 : this->buttons) {
        for (tuple<Button, int, int> button3 : this->buttons) {
          int value = 0;
          value = this->executeButton(button1, value);
          value = this->executeButton(button2, value);
          value = this->executeButton(button3, value);
          values.insert(value);
        }
      }
    }

    int sum = 0;
    for (int value : values) {
      sum += value;
    }
    return sum;
  }

  auto part2() -> uint64_t {
    uint64_t sum = 0;

    set<int> values = this->getAllUniqueValues();

    for (int value : values) {
      sum += value;
    }

    return sum;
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