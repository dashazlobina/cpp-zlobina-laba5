#include "Task3.h"

#include <algorithm>
#include <cstring>
#include <fstream>
#include <iostream>
#include <random>
#include <string>

namespace {
std::mt19937& Rng() {
  static std::mt19937 rng(20261203);
  return rng;
}

const char* kToyNames[] = {
    "Lego constructor", "Barbie doll", "Football ball",
    "Racing car", "Wooden blocks", "Transformer robot",
    "Metal constructor", "Teddy bear", "Board game", "Kids puzzle"};
constexpr int kToyNamesCount = 10;

// Проверяет, содержит ли название слово "constructor" 
bool ContainsConstructor(const char* name) {
  std::string lower_name(name);
  std::transform(lower_name.begin(), lower_name.end(), 
                 lower_name.begin(), ::tolower);
  return lower_name.find("constructor") != std::string::npos;
}
}  

void Task3::FillToysFile(const std::string& filename, int count) {
  std::ofstream out(filename, std::ios::binary);
  if (!out) {
    std::cerr << "Error: cannot create file " << filename << "\n";
    return;
  }

  std::uniform_int_distribution<int> name_dist(0, kToyNamesCount - 1);
  std::uniform_int_distribution<int> price_dist(100, 5000);
  std::uniform_int_distribution<int> age_dist(0, 14);

  for (int i = 0; i < count; ++i) {
    Toy t;
    // Копируем случайное название в массив char
    std::strncpy(t.name, kToyNames[name_dist(Rng())], sizeof(t.name) - 1);
    t.name[sizeof(t.name) - 1] = '\0';    
    
    t.price = price_dist(Rng());
    int a1 = age_dist(Rng());
    int a2 = age_dist(Rng());
    t.age_from = std::min(a1, a2);
    t.age_to = std::max(a1, a2);

    // Записываем всю структуру как блок байтов
    out.write(reinterpret_cast<const char*>(&t), sizeof(t));
  }
}

void Task3::MostExpensiveConstructor(const std::string& in_name) {
  std::ifstream in(in_name, std::ios::binary);
  if (!in) {
    std::cerr << "Error: cannot open file " << in_name << "\n";
    return;
  }

  Toy t;
  double max_price = -1.0;
  std::string max_name;
  bool found = false;

  while (in.read(reinterpret_cast<char*>(&t), sizeof(t))) {
    if (ContainsConstructor(t.name)) {
      // Если это конструктор и он дороже 
      if (!found || t.price > max_price) {
        max_price = t.price;
        max_name = t.name;
        found = true;
      }
    }
  }

  if (found) {
    std::cout << "Most expensive constructor: " << max_name
              << " (price: " << max_price << " RUB)\n";
  } else {
    std::cout << "No constructors found in the file.\n";
  }
}