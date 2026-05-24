#ifndef STRING_SORTS_H
#define STRING_SORTS_H

#include <cstdint>
#include <string>
#include <vector>

class StringSorts {
private:
  static int64_t charAt(const std::string &value, int64_t depth, int64_t &operations);

  static int64_t compareFrom(const std::string &first, const std::string &second, int64_t start,
                             int64_t &operations, int64_t &lcp);

  static int64_t compareStrings(const std::string &first, const std::string &second, int64_t &operations);

  static void quickSortPart(std::vector<std::string> &array, int64_t left, int64_t right, int64_t &operations);

  static void mergeSortPart(std::vector<std::string> &array, std::vector<std::string> &buffer, int64_t left,
                            int64_t right, int64_t &operations);

  static void stringQuickSortPart(std::vector<std::string> &array, int64_t left, int64_t right, int64_t depth,
                                  int64_t &operations);

  static void stringMergeSortPart(std::vector<std::string> &array, std::vector<int64_t> &lcp,
                                  std::vector<std::string> &buffer, std::vector<int64_t> &bufferLcp,
                                  int64_t left, int64_t right, int64_t &operations);

  static void msdRadixSortPart(std::vector<std::string> &array, std::vector<std::string> &buffer, int64_t left,
                               int64_t right, int64_t depth, bool useQuickSort, int64_t &operations);

public:
  static void quickSort(std::vector<std::string> &array, int64_t &operations);

  static void mergeSort(std::vector<std::string> &array, int64_t &operations);

  static void stringQuickSort(std::vector<std::string> &array, int64_t &operations);

  static void stringMergeSort(std::vector<std::string> &array, int64_t &operations);

  static void msdRadixSort(std::vector<std::string> &array, int64_t &operations);

  static void msdRadixSortWithQuickSort(std::vector<std::string> &array, int64_t &operations);
};

#endif
