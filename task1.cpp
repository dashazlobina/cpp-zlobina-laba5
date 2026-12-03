#include "Task1.h"

#include <fstream>
#include <iostream>
#include <random>

namespace {
// генератор случайных чисел с фиксированным seed
std::mt19937& Rng() {
  static std::mt19937 rng(20261203);
  return rng;
}
}   

void Task1::FillBinaryFile(const std::string& filename, int count) {
  std::ofstream out(filename, std::ios::binary);
  if (!out) {
    std::cerr << "Error: cannot create file " << filename << "\n";
    return;
  }

  std::uniform_int_distribution<int> dist(-50, 50);

  for (int i = 0; i < count; ++i) {
    int value = dist(Rng());
    // Записываем 4 байта числа
    out.write(reinterpret_cast<const char*>(&value), sizeof(value));
  }
}

void Task1::MultiplesOfK(const std::string& in_name,
                         const std::string& out_name, int k) {
  if (k == 0) {
    std::cerr << "Error: divisor k cannot be zero.\n";
    return;
  }

  std::ifstream in(in_name, std::ios::binary);
  std::ofstream out(out_name, std::ios::binary);
  if (!in || !out) {
    std::cerr << "Error: cannot open files for Task 1\n";
    return;
  }

  int value;
  int count = 0;

  // Читаем по 4 байта, пока файл не закончится
  while (in.read(reinterpret_cast<char*>(&value), sizeof(value))) {
    if (value % k == 0) {
      out.write(reinterpret_cast<const char*>(&value), sizeof(value));
      ++count;
    }
  }

  std::cout << "Found " << count
            << " elements divisible by " << k << ".\n";
}

void Task1::PrintBinaryFile(const std::string& filename) {
  std::ifstream in(filename, std::ios::binary);
  if (!in) {
    std::cerr << "Error: cannot open file " << filename << "\n";
    return;
  }

  int value;
  while (in.read(reinterpret_cast<char*>(&value), sizeof(value))) {
    std::cout << value << " ";
  }
  std::cout << "\n";
}