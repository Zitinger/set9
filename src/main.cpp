#include "StringSortTester.h"
#include <string>

int main(int argc, char *argv[]) {
  int64_t repeats = 7;

  if (argc > 1) {
    repeats = std::stoll(argv[1]);
  }

  StringSortTester tester;
  tester.runAll("results/results.csv", repeats);

  return 0;
}
