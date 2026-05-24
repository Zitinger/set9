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

void msdRadixSort(std::vector<std::string> &array, std::vector<std::string> &buffer,
                  int64_t left, int64_t right, int64_t depth) {
  if (left >= right) {
    return;
  }

  const int64_t alphabetSize = 256;
  std::vector<int64_t> count(alphabetSize + 2, 0);

  for (int64_t i = left; i <= right; i++) {
    int64_t symbol = charAt(array[i], depth);
    count[symbol + 2]++;
  }

  for (int64_t i = 0; i < alphabetSize + 1; i++) {
    count[i + 1] += count[i];
  }

  std::vector<int64_t> position = count;

  for (int64_t i = left; i <= right; i++) {
    int64_t symbol = charAt(array[i], depth);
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
      msdRadixSort(array, buffer, groupLeft, groupRight, depth + 1);
    }
  }
}

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int64_t n;
  std::cin >> n;

  std::vector<std::string> array(n);
  std::vector<std::string> buffer(n);

  for (int64_t i = 0; i < n; i++) {
    std::cin >> array[i];
  }

  if (!array.empty()) {
    msdRadixSort(array, buffer, 0, array.size() - 1, 0);
  }

  for (const std::string &value: array) {
    std::cout << value << '\n';
  }

  return 0;
}
