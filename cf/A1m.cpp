#include <cstdint>
#include <iostream>
#include <string>
#include <vector>

int64_t compareFrom(const std::string &first, const std::string &second, int64_t start, int64_t &lcp) {
  int64_t i = start;
  int64_t firstSize = first.size();
  int64_t secondSize = second.size();

  while (i < firstSize && i < secondSize) {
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

void stringMergeSort(std::vector<std::string> &array, std::vector<int64_t> &lcp,
                     std::vector<std::string> &buffer, std::vector<int64_t> &bufferLcp,
                     int64_t left, int64_t right) {
  if (left >= right) {
    lcp[left] = 0;
    return;
  }

  int64_t middle = (left + right) / 2;

  stringMergeSort(array, lcp, buffer, bufferLcp, left, middle);
  stringMergeSort(array, lcp, buffer, bufferLcp, middle + 1, right);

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
      int64_t compareResult = compareFrom(array[i], array[j], 0, pairLcp);

      if (compareResult <= 0) {
        takeLeft = true;
        lcpRight = pairLcp;
      } else {
        takeLeft = false;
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
      int64_t compareResult = compareFrom(array[i], array[j], lcpLeft, pairLcp);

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

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int64_t n;
  std::cin >> n;

  std::vector<std::string> array(n);
  std::vector<std::string> buffer(n);
  std::vector<int64_t> lcp(n, 0);
  std::vector<int64_t> bufferLcp(n, 0);

  for (int64_t i = 0; i < n; i++) {
    std::cin >> array[i];
  }

  if (!array.empty()) {
    stringMergeSort(array, lcp, buffer, bufferLcp, 0, array.size() - 1);
  }

  for (const std::string &value: array) {
    std::cout << value << '\n';
  }

  return 0;
}
