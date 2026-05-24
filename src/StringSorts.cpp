#include "StringSorts.h"

#include <algorithm>

int64_t StringSorts::charAt(const std::string &value, int64_t depth, int64_t &operations) {
  int64_t length = value.size();

  if (depth >= length) {
    return -1;
  }

  operations++;

  unsigned char symbol = value[depth];
  return symbol;
}

int64_t StringSorts::compareFrom(const std::string &first, const std::string &second, int64_t start,
                                 int64_t &operations, int64_t &lcp) {
  int64_t i = start;
  int64_t firstSize = first.size();
  int64_t secondSize = second.size();

  while (i < firstSize && i < secondSize) {
    operations++;

    if (first[i] < second[i]) {
      lcp = i;
      return -1;
    }
    if (first[i] > second[i]) {
      lcp = i;
      return 1;
    }

    i++;
  }

  lcp = i;

  if (firstSize < secondSize) {
    return -1;
  }
  if (firstSize > secondSize) {
    return 1;
  }

  return 0;
}

int64_t StringSorts::compareStrings(const std::string &first, const std::string &second, int64_t &operations) {
  int64_t lcp = 0;
  return compareFrom(first, second, 0, operations, lcp);
}

void StringSorts::quickSortPart(std::vector<std::string> &array, int64_t left, int64_t right, int64_t &operations) {
  int64_t i = left;
  int64_t j = right;
  std::string pivot = array[(left + right) / 2];

  while (i <= j) {
    while (compareStrings(array[i], pivot, operations) < 0) {
      i++;
    }

    while (compareStrings(array[j], pivot, operations) > 0) {
      j--;
    }

    if (i <= j) {
      std::swap(array[i], array[j]);
      i++;
      j--;
    }
  }

  if (left < j) {
    quickSortPart(array, left, j, operations);
  }

  if (i < right) {
    quickSortPart(array, i, right, operations);
  }
}

void StringSorts::mergeSortPart(std::vector<std::string> &array, std::vector<std::string> &buffer, int64_t left,
                                int64_t right, int64_t &operations) {
  if (left >= right) {
    return;
  }

  int64_t middle = (left + right) / 2;

  mergeSortPart(array, buffer, left, middle, operations);
  mergeSortPart(array, buffer, middle + 1, right, operations);

  int64_t i = left;
  int64_t j = middle + 1;
  int64_t k = left;

  while (i <= middle && j <= right) {
    if (compareStrings(array[i], array[j], operations) <= 0) {
      buffer[k] = array[i];
      i++;
    } else {
      buffer[k] = array[j];
      j++;
    }

    k++;
  }

  while (i <= middle) {
    buffer[k] = array[i];
    i++;
    k++;
  }

  while (j <= right) {
    buffer[k] = array[j];
    j++;
    k++;
  }

  for (int64_t p = left; p <= right; p++) {
    array[p] = buffer[p];
  }
}

void StringSorts::stringQuickSortPart(std::vector<std::string> &array, int64_t left, int64_t right, int64_t depth,
                                      int64_t &operations) {
  if (left >= right) {
    return;
  }

  int64_t middle = (left + right) / 2;
  std::swap(array[left], array[middle]);

  int64_t less = left;
  int64_t greater = right;
  int64_t pivot = charAt(array[left], depth, operations);
  int64_t i = left + 1;

  while (i <= greater) {
    int64_t current = charAt(array[i], depth, operations);

    if (current < pivot) {
      std::swap(array[less], array[i]);
      less++;
      i++;
    } else if (current > pivot) {
      std::swap(array[i], array[greater]);
      greater--;
    } else {
      i++;
    }
  }

  stringQuickSortPart(array, left, less - 1, depth, operations);

  if (pivot >= 0) {
    stringQuickSortPart(array, less, greater, depth + 1, operations);
  }

  stringQuickSortPart(array, greater + 1, right, depth, operations);
}

void StringSorts::stringMergeSortPart(std::vector<std::string> &array, std::vector<int64_t> &lcp,
                                      std::vector<std::string> &buffer, std::vector<int64_t> &bufferLcp,
                                      int64_t left, int64_t right, int64_t &operations) {
  if (left >= right) {
    lcp[left] = 0;
    return;
  }

  int64_t middle = (left + right) / 2;

  stringMergeSortPart(array, lcp, buffer, bufferLcp, left, middle, operations);
  stringMergeSortPart(array, lcp, buffer, bufferLcp, middle + 1, right, operations);

  int64_t i = left;
  int64_t j = middle + 1;
  int64_t k = left;
  int64_t lcpLeft = 0;
  int64_t lcpRight = 0;
  bool hasLast = false;

  while (i <= middle && j <= right) {
    bool takeLeft = true;
    int64_t outputLcp = 0;

    if (!hasLast) {
      int64_t pairLcp = 0;
      int64_t compareResult = compareFrom(array[i], array[j], 0, operations, pairLcp);

      if (compareResult <= 0) {
        takeLeft = true;
        outputLcp = 0;
        lcpRight = pairLcp;
      } else {
        takeLeft = false;
        outputLcp = 0;
        lcpLeft = pairLcp;
      }
    } else if (lcpLeft > lcpRight) {
      takeLeft = true;
      outputLcp = lcpLeft;
    } else if (lcpRight > lcpLeft) {
      takeLeft = false;
      outputLcp = lcpRight;
    } else {
      int64_t pairLcp = 0;
      int64_t compareResult = compareFrom(array[i], array[j], lcpLeft, operations, pairLcp);

      if (compareResult <= 0) {
        takeLeft = true;
        outputLcp = lcpLeft;
        lcpRight = pairLcp;
      } else {
        takeLeft = false;
        outputLcp = lcpRight;
        lcpLeft = pairLcp;
      }
    }

    if (takeLeft) {
      buffer[k] = array[i];
      bufferLcp[k] = outputLcp;
      i++;

      if (i <= middle) {
        lcpLeft = lcp[i];
      }
    } else {
      buffer[k] = array[j];
      bufferLcp[k] = outputLcp;
      j++;

      if (j <= right) {
        lcpRight = lcp[j];
      }
    }

    hasLast = true;
    k++;
  }

  while (i <= middle) {
    buffer[k] = array[i];
    bufferLcp[k] = hasLast ? lcpLeft : 0;
    hasLast = true;
    i++;
    k++;

    if (i <= middle) {
      lcpLeft = lcp[i];
    }
  }

  while (j <= right) {
    buffer[k] = array[j];
    bufferLcp[k] = hasLast ? lcpRight : 0;
    hasLast = true;
    j++;
    k++;

    if (j <= right) {
      lcpRight = lcp[j];
    }
  }

  for (int64_t p = left; p <= right; p++) {
    array[p] = buffer[p];
    lcp[p] = bufferLcp[p];
  }
}

void StringSorts::msdRadixSortPart(std::vector<std::string> &array, std::vector<std::string> &buffer, int64_t left,
                                   int64_t right, int64_t depth, bool useQuickSort, int64_t &operations) {
  if (left >= right) {
    return;
  }

  if (useQuickSort && right - left + 1 < 74) {
    stringQuickSortPart(array, left, right, depth, operations);
    return;
  }

  const int64_t alphabetSize = 256;
  std::vector<int64_t> count(alphabetSize + 2, 0);

  for (int64_t i = left; i <= right; i++) {
    int64_t symbol = charAt(array[i], depth, operations);
    count[symbol + 2]++;
  }

  for (int64_t i = 0; i < alphabetSize + 1; i++) {
    count[i + 1] += count[i];
  }

  std::vector<int64_t> position = count;

  for (int64_t i = left; i <= right; i++) {
    int64_t symbol = charAt(array[i], depth, operations);
    int64_t group = symbol + 1;

    buffer[left + position[group]] = array[i];
    position[group]++;
  }

  for (int64_t i = left; i <= right; i++) {
    array[i] = buffer[i];
  }

  for (int64_t group = 1; group <= alphabetSize; group++) {
    int64_t groupLeft = left + count[group];
    int64_t groupRight = left + count[group + 1] - 1;

    if (groupLeft < groupRight) {
      msdRadixSortPart(array, buffer, groupLeft, groupRight, depth + 1, useQuickSort, operations);
    }
  }
}

void StringSorts::quickSort(std::vector<std::string> &array, int64_t &operations) {
  operations = 0;

  if (!array.empty()) {
    quickSortPart(array, 0, array.size() - 1, operations);
  }
}

void StringSorts::mergeSort(std::vector<std::string> &array, int64_t &operations) {
  operations = 0;

  std::vector<std::string> buffer(array.size());

  if (!array.empty()) {
    mergeSortPart(array, buffer, 0, array.size() - 1, operations);
  }
}

void StringSorts::stringQuickSort(std::vector<std::string> &array, int64_t &operations) {
  operations = 0;

  if (!array.empty()) {
    stringQuickSortPart(array, 0, array.size() - 1, 0, operations);
  }
}

void StringSorts::stringMergeSort(std::vector<std::string> &array, int64_t &operations) {
  operations = 0;

  std::vector<int64_t> lcp(array.size(), 0);
  std::vector<std::string> buffer(array.size());
  std::vector<int64_t> bufferLcp(array.size(), 0);

  if (!array.empty()) {
    stringMergeSortPart(array, lcp, buffer, bufferLcp, 0, array.size() - 1, operations);
  }
}

void StringSorts::msdRadixSort(std::vector<std::string> &array, int64_t &operations) {
  operations = 0;

  std::vector<std::string> buffer(array.size());

  if (!array.empty()) {
    msdRadixSortPart(array, buffer, 0, array.size() - 1, 0, false, operations);
  }
}

void StringSorts::msdRadixSortWithQuickSort(std::vector<std::string> &array, int64_t &operations) {
  operations = 0;

  std::vector<std::string> buffer(array.size());

  if (!array.empty()) {
    msdRadixSortPart(array, buffer, 0, array.size() - 1, 0, true, operations);
  }
}
