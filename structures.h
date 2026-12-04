#pragma once // Предотвращает повторное включение заголовочного файла

#include <string>
#include <vector>

struct Document {
    std::string filename;           // Имя файла (doc.txt)
    std::string filepath;           // Полный путь к файлу (C:/Users/User/Documents/doc.txt)
    std::vector<std::string> lines; // Содержимое файла построчно
};

struct SearchResult {
    std::string filename;           // Имя файла (doc.txt)
    int matches = 0;                // Общее число совпадений в файле
    std::vector<int> lineNumbers;   // Номера строк с совпадениями (начниная с 1)
};