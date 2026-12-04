#include <chrono>
#include <iomanip>
#include <sstream>
#include <string>

using namespace std;

auto format_duration(chrono::microseconds us) -> string {
  auto count = us.count();
  if (count < 1000)
    return to_string(count) + " μs";
  if (count < 1'000'000) {
    ostringstream oss;
    oss << fixed << setprecision(2) << count / 1000.0 << " ms";
    return oss.str();
  }
  ostringstream oss;
  oss << fixed << setprecision(2) << count / 1'000'000.0 << " s";
  return oss.str();
}