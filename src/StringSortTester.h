#ifndef STRING_SORT_TESTER_H
#define STRING_SORT_TESTER_H

#include "StringGenerator.h"

#include <cstdint>
#include <string>
#include <vector>

class StringSortTester {
private:
  bool isSorted(const std::vector<std::string> &array);

  std::vector<std::string> makeArray(StringGenerator &generator, const std::string &type, int64_t size, int64_t length);

  void runAlgorithm(const std::string &name, std::vector<std::string> &array, int64_t &operations);

public:
  void runAll(const std::string &fileName, int64_t repeats);
};

#endif
