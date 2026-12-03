#include <fstream>
#include <iostream>
#include <limits>
#include <string>

#include "Task1.h"
#include "Task2.h"
#include "Task3.h"
#include "Task4.h"
#include "Task5.h"
#include "Task6.h"

namespace {

// Безопасное чтение целого числа с клавиатуры
int ReadInt(const std::string& prompt) {
  int value;
  while (true) {
    std::cout << prompt;
    if (std::cin >> value) {
      std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
      return value;
    }
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::cout << "Error: please enter an integer.\n";
  }
}

// Выводит содержимое текстового файла с номерами строк 
void DumpTextFile(const std::string& filename) {
  std::ifstream in(filename);
  if (!in) {
    std::cerr << "Error: cannot open file " << filename << "\n";
    return;
  }
  int idx = 0;
  int val;
  while (in >> val) {
    std::cout << "  index " << idx << ": " << val << "\n";
    ++idx;
  }
}

}  

int main() {
  std::cout << "Task 1.6\n";
  int count1 = ReadInt("Enter number of elements: ");
  int k1 = ReadInt("Enter divisor k: ");
  
  Task1::FillBinaryFile("src1.dat", count1);
  std::cout << "Source file: ";
  Task1::PrintBinaryFile("src1.dat");
  
  Task1::MultiplesOfK("src1.dat", "out1.dat", k1);
  std::cout << "Multiples of " << k1 << ": ";
  Task1::PrintBinaryFile("out1.dat");

  std::cout << "\nTask 2.6\n";
  int n = ReadInt("Enter matrix size n: ");
  
  Task2::FillBinaryFile("src2.dat", n * n);
  Task2::MinSumColumnReplace("src2.dat", n);

  std::cout << "\nTask 3.6\n";
  int toys = ReadInt("Enter number of toys: ");
  
  Task3::FillToysFile("src3.dat", toys);
  Task3::MostExpensiveConstructor("src3.dat");

  std::cout << "\nTask 4.6\n";
  int count4 = ReadInt("Enter number of elements: ");
  
  Task4::FillTextFile("src4.txt", count4);
  
  std::cout << "File contents:\n";
  DumpTextFile("src4.txt");
  
  std::cout << "Sum of elements equal to their index: "
            << Task4::SumByIndex("src4.txt") << "\n";

  std::cout << "\nTask 5.6\n";
  int count5 = ReadInt("Enter number of elements: ");
  int per_line = ReadInt("Enter elements per line: ");
  int k5 = ReadInt("Enter divisor k: ");
  
  Task5::FillTextFile("src5.txt", count5, per_line);
  std::cout << "Product of multiples of " << k5 << ": "
            << Task5::ProductOfMultiples("src5.txt", k5) << "\n";

  std::cout << "\nTask 6.6\n";
  int lines = ReadInt("Enter number of lines: ");
  
  Task6::FillTextLines("src6.txt", lines);
  std::cout << "Lines without Russian letters:\n";
  Task6::NoRussianLetters("src6.txt", "out6.txt");

  return 0;
}