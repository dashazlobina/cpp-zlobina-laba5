#include "Task6.h"

#include <fstream>
#include <iostream>
#include <random>
#include <string>

namespace {
std::mt19937& Rng() {
  static std::mt19937 rng(20261203);
  return rng;
}

const char* kWords[] = {
    "cat", "dog", "sun", "file", "code", "test",
    "data", "line", "word", "task",
    "привет", "мир", "тест", "код", "файл", "строка"};
constexpr int kWordsCount = 16;

// Проверяет, содержит ли строка русские буквы 
bool HasRussianLetters(const std::string& s) {
  for (size_t i = 0; i < s.size(); ++i) {
    unsigned char c = static_cast<unsigned char>(s[i]);
    if (c == 0xD0 || c == 0xD1) {
      return true;
    }
  }
  return false;
}
}  

void Task6::FillTextLines(const std::string& filename, int lines) {
  std::ofstream out(filename);
  if (!out) {
    std::cerr << "Error: cannot create file " << filename << "\n";
    return;
  }

  // Случайная длина строки: от 1 до 5 слов.
  std::uniform_int_distribution<int> len_dist(1, 5);
  std::uniform_int_distribution<int> w_dist(0, kWordsCount - 1);

  for (int i = 0; i < lines; ++i) {
    int len = len_dist(Rng());
    for (int j = 0; j < len; ++j) {
      if (j > 0) out << " ";
      out << kWords[w_dist(Rng())];
    }
    out << "\n";
  }
}

void Task6::NoRussianLetters(const std::string& in_name,
                             const std::string& out_name) {
  std::ifstream in(in_name);
  if (!in) {
    std::cerr << "Error: cannot open file " << in_name << "\n";
    return;
  }

  std::ofstream out(out_name);
  if (!out) {
    std::cerr << "Error: cannot create file " << out_name << "\n";
    return;
  }

  std::string line;
  int kept = 0;    
  int skipped = 0; 

  while (std::getline(in, line)) {
    if (!HasRussianLetters(line)) {
      out << line << "\n";
      std::cout << "  -> " << line << "\n";
      ++kept;
    } else {
      ++skipped;
    }
  }

  std::cout << "Kept " << kept << " line(s), skipped "
            << skipped << " line(s) with Russian letters.\n";
}