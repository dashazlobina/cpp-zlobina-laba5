#ifndef TASK4_H
#define TASK4_H

#include <string>

class Task4 {
 public:
  // Заполняет текстовый файл случайными целыми числами 
  static void FillTextFile(const std::string& filename, int count);

  // Находит сумму элементов, которые равны своему индексу 
  static int SumByIndex(const std::string& filename);
};

#endif  