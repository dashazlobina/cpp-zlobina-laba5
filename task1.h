#ifndef TASK1_H
#define TASK1_H

#include <string>

class Task1 {
 public:
  // Заполняет бинарный файл count случайными целыми числами
  static void FillBinaryFile(const std::string& filename, int count);

  // Переписывает в out_name элементы in_name, кратные k
  static void MultiplesOfK(const std::string& in_name,
                           const std::string& out_name, int k);

  // Печатает содержимое бинарного файла
  static void PrintBinaryFile(const std::string& filename);
};

#endif  