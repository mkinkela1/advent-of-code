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
#include <stack>
#include <tuple>
#include <unordered_map>
#include <utility>
#include <vector>

using namespace std;

class Solution {
private:
  fstream fin;
  vector<string> barcodes;
  string largeBarcode;

  void parse() {
    string line;
    while (getline(this->fin, line)) {
      this->barcodes.push_back(line);
      this->largeBarcode += line;
    }
  }

  auto isOk(vector<string> chunks) -> bool {
    for (int column = 0; column < chunks[0].size(); column++) {
      char current = chunks[0][column];
      for (int row = 0; row < chunks.size(); row++) {
        if (chunks[row][column] == '?')
          continue;

        if (current == '?') {
          current = chunks[row][column];
          continue;
        }

        if (current != chunks[row][column])
          return false;
      }
    }

    return true;
  }

  auto generateChunksOfLength(string barcode, int length) -> vector<string> {
    vector<string> chunks;
    for (int j = 0; j < barcode.length(); j += length) {
      string chunk = barcode.substr(j, length);
      if (chunk.length() < length)
        chunk.append(length - chunk.length(), '?');
      chunks.push_back(chunk);
    }
    return chunks;
  }

  auto getMinInstructions(string barcode) -> int {
    for (int length = 1; length <= barcode.length(); length++) {
      vector<string> chunks = this->generateChunksOfLength(barcode, length);

      if (isOk(chunks))
        return length;
    }

    return 0;
  }

public:
  Solution(string fileName) {
    this->fin.open(fileName, ios::in);
    this->parse();
    this->fin.close();
  }

  auto part1() -> int {
    int sum = 0;
    for (string barcode : this->barcodes) {
      sum += this->getMinInstructions(barcode);
    }
    return sum;
  }

  auto part2() -> int { return this->getMinInstructions(this->largeBarcode); }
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
