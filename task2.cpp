#include "Task2.h"

#include <fstream>
#include <iomanip>
#include <iostream>
#include <random>
#include <vector>

namespace {
std::mt19937& Rng() {
  static std::mt19937 rng(20261203);
  return rng;
}
} 

void Task2::FillBinaryFile(const std::string& filename, int count) {
  std::ofstream out(filename, std::ios::binary);
  if (!out) {
    std::cerr << "Error: cannot create file " << filename << "\n";
    return;
  }

  std::uniform_int_distribution<int> dist(-50, 50);
  for (int i = 0; i < count; ++i) {
    int value = dist(Rng());
    out.write(reinterpret_cast<const char*>(&value), sizeof(value));
  }
}

void Task2::MinSumColumnReplace(const std::string& in_name, int n) {
  // Создаем матрицу n×n, заполненную нулями.
  std::vector<std::vector<int>> matrix(n, std::vector<int>(n, 0));

  std::ifstream in(in_name, std::ios::binary);
  if (!in) {
    std::cerr << "Error: cannot open file " << in_name << "\n";
    return;
  }

  int value;
  for (int i = 0; i < n; ++i) {
    for (int j = 0; j < n; ++j) {
      // Пытаемся прочитать число.
      if (in.read(reinterpret_cast<char*>(&value), sizeof(value))) {
        matrix[i][j] = value;
      }
    }
  }

  std::cout << "Original matrix:\n";
  for (int i = 0; i < n; ++i) {
    for (int j = 0; j < n; ++j) {
      std::cout << std::setw(6) << matrix[i][j];
    }
    std::cout << "\n";
  }

  // Считаем сумму элементов в каждом столбце
  std::vector<int> col_sums(n, 0);
  for (int j = 0; j < n; ++j) {
    for (int i = 0; i < n; ++i) {
      col_sums[j] += matrix[i][j];
    }
  }

  // Находим индекс столбца с минимальной суммой
  int min_col = 0;
  for (int j = 1; j < n; ++j) {
    if (col_sums[j] < col_sums[min_col]) {
      min_col = j;
    }
  }

  std::cout << "Column with min sum: " << min_col
            << " (sum = " << col_sums[min_col] << ")\n";

  // Заменяем все столбцы матрицы на найденный 
  for (int i = 0; i < n; ++i) {
    for (int j = 0; j < n; ++j) {
      matrix[i][j] = matrix[i][min_col];
    }
  }

  std::cout << "Matrix after replacement:\n";
  for (int i = 0; i < n; ++i) {
    for (int j = 0; j < n; ++j) {
      std::cout << std::setw(6) << matrix[i][j];
    }
    std::cout << "\n";
  }
}