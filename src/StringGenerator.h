#ifndef STRING_GENERATOR_H
#define STRING_GENERATOR_H

#include <cstdint>
#include <random>
#include <string>
#include <vector>

class StringGenerator {
private:
  std::mt19937 engine;
  std::string alphabet;

  std::string makeRandomString(int64_t length);

public:
  StringGenerator();

  std::vector<std::string> makeRandomArray(int64_t size, int64_t length);

  std::vector<std::string> makeReversedArray(int64_t size, int64_t length);

  std::vector<std::string> makeAlmostSortedArray(int64_t size, int64_t length);
};

#endif
