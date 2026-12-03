#ifndef TASK2_H
#define TASK2_H

#include <string>

class Task2 {
 public:
  // Заполняет бинарный файл случайными int 
  static void FillBinaryFile(const std::string& filename, int count);

  // Читает файл в матрицу n×n, находит столбец с минимальной суммой и заменяет им остальные столбцы
  static void MinSumColumnReplace(const std::string& in_name, int n);
};

#endif  