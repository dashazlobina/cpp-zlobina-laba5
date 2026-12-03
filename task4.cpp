#include "Task4.h"

#include <fstream>
#include <iostream>
#include <random>

namespace {
std::mt19937& Rng() {
  static std::mt19937 rng(20261203);
  return rng;
}
}  

void Task4::FillTextFile(const std::string& filename, int count) {
  std::ofstream out(filename);
  if (!out) {
    std::cerr << "Error: cannot create file " << filename << "\n";
    return;
  }


  std::uniform_int_distribution<int> dist(-5, 15);

  for (int i = 0; i < count; ++i) {
    out << dist(Rng()) << "\n";
  }
}

int Task4::SumByIndex(const std::string& filename) {
  std::ifstream in(filename);
  if (!in) {
    std::cerr << "Error: cannot open file " << filename << "\n";
    return 0;
  }

  int sum = 0;  
  int index = 0;  
  int value;

  while (in >> value) {
    if (value == index) {
      sum += value;
    }
    ++index;  
  }

  return sum;
}