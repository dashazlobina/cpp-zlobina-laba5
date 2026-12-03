#ifndef TASK5_H
#define TASK5_H

#include <string>

class Task5 {
 public:
  // Заполняет текстовый файл случайными целыми числами
  static void FillTextFile(const std::string& filename,
                           int count, int per_line);

  // Возвращает произведение элементов файла, кратных k.
  static long long ProductOfMultiples(const std::string& filename, int k);
};

#endif  // TASK5_H