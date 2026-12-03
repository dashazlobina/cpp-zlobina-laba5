#ifndef TASK6_H
#define TASK6_H

#include <string>

class Task6 {
 public:
  // Заполняет текстовый файл случайными строками,
  static void FillTextLines(const std::string& filename, int lines);

  // Переписывает в out_name только те строки из in_name,
  // в которых нет русских букв (кириллицы).
  static void NoRussianLetters(const std::string& in_name,
                               const std::string& out_name);
};

#endif  // TASK6_H