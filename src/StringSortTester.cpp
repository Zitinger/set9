#include "StringSortTester.h"

#include "StringSorts.h"

#include <algorithm>
#include <chrono>
#include <filesystem>
#include <fstream>
#include <iostream>

bool StringSortTester::isSorted(const std::vector<std::string> &array) {
  return std::is_sorted(array.begin(), array.end());
}

std::vector<std::string> StringSortTester::makeArray(StringGenerator &generator, const std::string &type, int64_t size,
                                                     int64_t length) {
  if (type == "random") {
    return generator.makeRandomArray(size, length);
  }

  if (type == "reversed") {
    return generator.makeReversedArray(size, length);
  }

  return generator.makeAlmostSortedArray(size, length);
}

void StringSortTester::runAlgorithm(const std::string &name, std::vector<std::string> &array, int64_t &operations) {
  if (name == "quick_sort") {
    StringSorts::quickSort(array, operations);
  } else if (name == "merge_sort") {
    StringSorts::mergeSort(array, operations);
  } else if (name == "string_quick_sort") {
    StringSorts::stringQuickSort(array, operations);
  } else if (name == "string_merge_sort") {
    StringSorts::stringMergeSort(array, operations);
  } else if (name == "msd_radix_sort") {
    StringSorts::msdRadixSort(array, operations);
  } else {
    StringSorts::msdRadixSortWithQuickSort(array, operations);
  }
}

void StringSortTester::runAll(const std::string &fileName, int64_t repeats) {
  std::filesystem::create_directories("results");

  std::ofstream output(fileName);
  output << "dataset_type,string_length,n,algorithm,repeat,time_ms,char_operations\n";

  StringGenerator generator;

  std::vector<std::string> types = {"random", "reversed", "almost_sorted"};
  std::vector<int64_t> lengths = {10, 50, 100, 200};
  std::vector<std::string> algorithms = {
    "quick_sort",
    "merge_sort",
    "string_quick_sort",
    "string_merge_sort",
    "msd_radix_sort",
    "msd_radix_quick_sort"
  };

  int64_t maxSize = 3000;

  for (const std::string &type: types) {
    for (int64_t length: lengths) {
      for (int64_t repeat = 0; repeat < repeats; repeat++) {
        std::vector<std::string> maxArray = makeArray(generator, type, maxSize, length);

        for (int64_t size = 100; size <= maxSize; size += 100) {
          std::vector<std::string> baseArray(maxArray.begin(), maxArray.begin() + size);

          for (const std::string &algorithm: algorithms) {
            std::vector<std::string> array = baseArray;
            int64_t operations = 0;

            auto start = std::chrono::high_resolution_clock::now();
            runAlgorithm(algorithm, array, operations);
            auto finish = std::chrono::high_resolution_clock::now();

            double time = std::chrono::duration<double, std::milli>(finish - start).count();

            if (!isSorted(array)) {
              std::cerr << "Wrong sorting result in " << algorithm << "\n";
              return;
            }

            output << type << "," << length << "," << size << "," << algorithm << "," << repeat << "," << time << "," <<
                operations << "\n";
          }
        }

        std::cout << type << ", length=" << length << ", repeat=" << repeat + 1 << " done\n";
      }
    }
  }
}
