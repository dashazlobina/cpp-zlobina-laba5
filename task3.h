#ifndef TASK3_H
#define TASK3_H

#include <string>

class Task3 {
 public:
  struct Toy {
    char name[64]; 
    double price;    
    int age_from;  
    int age_to;      
  };

  // Заполняет бинарный файл случайными данными об игрушках
  static void FillToysFile(const std::string& filename, int count);

  // Находит и выводит стоимость самого дорогого конструктора
  static void MostExpensiveConstructor(const std::string& in_name);
};

#endif  