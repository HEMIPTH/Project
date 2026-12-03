#include "file_loader.h"

#include <iostream>
#include <string>
#include <vector>

int main() {
    std::string dirPath;
    // Если папка прямо в проекте то просто написпать ее название в терминале : test_data
    // Если папка в другом месте то нужно указать полный путь к ней, например: C:/Users/User/Documents/test_data
    std::cout << "Введите путь к папке с .txt файлами: ";
    std::getline(std::cin, dirPath);

    if (!isDirectoryValid(dirPath)) {
        std::cout << "Ошибка: Директория не существует или не может быть открыта." << std::endl;
        return 1;
    }

    std::vector<Document> docs = loadAllDocuments(dirPath);
    

    if (docs.empty()) {
        std::cout << "В указанной директории нет .txt файлов." << std::endl;
        return 0;
    }

    std::cout << "Загружено файлов: " << docs.size() << std::endl;

    for (int i = 0; i < docs.size(); i++) {
        std::cout << "Файл №" << (i+1) << ": " << docs[i].filename << std::endl;
        std::cout << "Путь: " << docs[i].filepath << std::endl; // Выводим путь к файлу
        std::cout << "Содержимое" << std::endl;

        for (int j = 0; j < docs[i].lines.size(); j++) {
            std::cout << (j+1) << ": " << docs[i].lines[j] << std::endl; // Выводим содержимое файла построчно
        }
    }
    return 0;
}