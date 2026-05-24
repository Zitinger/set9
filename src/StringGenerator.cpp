#include "StringGenerator.h"

#include <algorithm>

StringGenerator::StringGenerator() {
  engine = std::mt19937(42);
  alphabet = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789!@#%:;^&*()-.";
}

std::string StringGenerator::makeRandomString(int64_t length) {
  std::uniform_int_distribution<int64_t> distribution(0, alphabet.size() - 1);

  std::string value;

  for (int64_t i = 0; i < length; i++) {
    value += alphabet[distribution(engine)];
  }

  return value;
}

std::vector<std::string> StringGenerator::makeRandomArray(int64_t size, int64_t length) {
  std::vector<std::string> array;
  array.reserve(size);

  for (int64_t i = 0; i < size; i++) {
    array.push_back(makeRandomString(length));
  }

  return array;
}

std::vector<std::string> StringGenerator::makeReversedArray(int64_t size, int64_t length) {
  std::vector<std::string> array = makeRandomArray(size, length);

  std::sort(array.begin(), array.end());
  std::reverse(array.begin(), array.end());

  return array;
}

std::vector<std::string> StringGenerator::makeAlmostSortedArray(int64_t size, int64_t length) {
  std::vector<std::string> array = makeRandomArray(size, length);

  std::sort(array.begin(), array.end());

  std::uniform_int_distribution<int64_t> distribution(0, size - 1);
  int64_t swaps = size / 20 + 1;

  for (int64_t i = 0; i < swaps; i++) {
    int64_t first = distribution(engine);
    int64_t second = distribution(engine);

    std::swap(array[first], array[second]);
  }

  return array;
}
