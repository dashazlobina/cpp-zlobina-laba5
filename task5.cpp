#include "Task5.h"

#include <fstream>
#include <iostream>
#include <random>

namespace {
std::mt19937& Rng() {
  static std::mt19937 rng(20261203);
  return rng;
}
}  

void Task5::FillTextFile(const std::string& filename,
                         int count, int per_line) {
  std::ofstream out(filename);
  if (!out) {
    std::cerr << "Error: cannot create file " << filename << "\n";
    return;
  }

  std::uniform_int_distribution<int> dist(-10, 10);

  for (int i = 0; i < count; ++i) {
    out << dist(Rng());

    // После каждого per_line-го числа добавляем перенос строки
    if ((i + 1) % per_line == 0) {
      out << "\n";
    } else {
      out << " ";
    }
  }
  // Если количество чисел не кратно per_line, добавляем финальный перенос.
  if (count % per_line != 0) {
    out << "\n";
  }
}

long long Task5::ProductOfMultiples(const std::string& filename, int k) {
  if (k == 0) {
    std::cerr << "Error: divisor k cannot be zero.\n";
    return 0;
  }

  std::ifstream in(filename);
  if (!in) {
    std::cerr << "Error: cannot open file " << filename << "\n";
    return 0;
  }

  long long product = 1;  
  int value;              
  bool found = false;    


  while (in >> value) {
    if (value % k == 0) {
      product *= value;
      found = true;
    }
  }

  if (!found) {
    std::cout << "No elements divisible by " << k << " found.\n";
    return 0;
  }

  return product;
}