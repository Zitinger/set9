#include <algorithm>
#include <cstdint>
#include <iostream>
#include <string>
#include <vector>

int64_t charAt(const std::string &value, int64_t depth) {
  int64_t length = value.size();

  if (depth >= length) {
    return -1;
  }

  unsigned char symbol = value[depth];
  return symbol;
}

void stringQuickSort(std::vector<std::string> &array, int64_t left, int64_t right, int64_t depth) {
  if (left >= right) {
    return;
  }

  int64_t middle = (left + right) / 2;
  std::swap(array[left], array[middle]);

  int64_t less = left;
  int64_t greater = right;
  int64_t pivot = charAt(array[left], depth);
  int64_t i = left + 1;

  while (i <= greater) {
    int64_t current = charAt(array[i], depth);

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

  stringQuickSort(array, left, less - 1, depth);

  if (pivot >= 0) {
    stringQuickSort(array, less, greater, depth + 1);
  }

  stringQuickSort(array, greater + 1, right, depth);
}

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int64_t n;
  std::cin >> n;

  std::vector<std::string> array(n);

  for (int64_t i = 0; i < n; i++) {
    std::cin >> array[i];
  }

  if (!array.empty()) {
    stringQuickSort(array, 0, array.size() - 1, 0);
  }

  for (const std::string &value: array) {
    std::cout << value << '\n';
  }

  return 0;
}
