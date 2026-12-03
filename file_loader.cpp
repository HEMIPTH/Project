#include "file_loader.h"

#include <dirent.h> // Работа с папками через указатель DIR* и структуру dirent
#include <fstream>
#include <iostream>
#include <vector>

bool isDirectoryValid(const std::string& dirPath) {
    DIR* dir = opendir(dirPath.c_str()); // Пытаемся открыть папку
    if (dir == nullptr) {
        return false; // Директория не существует или не может быть открыта
    }
    closedir(dir);
    return true; // Директория существует и может быть открыта
}

bool istxtFile(const std::string& filename) {
    if (filename.size() <= 4) {
        return false; // Имя файла слишком короткое, чтобы быть .txt
    }
    return filename.substr(filename.size() - 4) == ".txt"; // Проверка расширения файла
}

std::string extractFileName(const std::string& filePath) {
    int lastSlash = -1;
    for (int i = 0; i < filePath.size(); i++) {
        if (filePath[i] == '/') {
            lastSlash = i;
        }
    }

    if (lastSlash != -1) {
        return filePath.substr(lastSlash + 1); // Возвращаем имя файла после последнего слэша
    }
    return filePath; // Если слэша нет, возвращаем весь путь как имя файла
}

std::vector<std::string> getTextFilePaths(const std::string& dirPath) {
    std::vector<std::string> filePaths;

    DIR* dir = opendir(dirPath.c_str());
    if (dir == nullptr) {
        return filePaths; // Директория не существует или не может быть открыта
    }

    struct dirent* entry = readdir(dir); // Читаем первый элемент в папке
    while (entry != nullptr) {
        std::string name = entry -> d_name; // Получаем имя файла из структуры через указатель

        if (istxtFile(name)) {
            filePaths.push_back(dirPath + "/" + name); // Добавляем полный путь к файлу в вектор
        }

        entry = readdir(dir); // Читаем следующий элемент в папке
    }

    closedir(dir);
    return filePaths; // Возвращаем вектор с полными путями к текстовым
}

Document loadSingleDocument(const std::string& filePath) {
    Document doc;
    doc.filepath = filePath;
    doc.filename = extractFileName(filePath);

    std::ifstream file(filePath); // Открываем файл для чтения
    if (!file.is_open()) {
        std::cout << "Не удалось открыть файл: " << filePath << std::endl;
        return doc; // Возвращаем пустой документ, если файл не открылся
    }

    std::string line;
    while (std::getline(file, line)) {
        doc.lines.push_back(line); // Читаем файл построчно и добавляем строки в вектор
    }

    file.close(); // Закрываем файл после чтения
    return doc; // Возвращаем заполненную структуру Document
}

std::vector<Document> loadALLDocuments(const std::string& dirPath) {
    std::vector<Document> documents;
    std::vector<std::string> paths = getTextFilePaths(dirPath); // Получаем список путей к текстовым файлам в директории

    for (int i = 0; i < paths.size(); i++) {
        Document doc = loadSingleDocument(paths[i]); // Загружаем содержимое каждого файла
        documents.push_back(doc); // Добавляем структуру Document в вектор
    }
    return documents; // Возвращаем вектор структур Document с содержимым всех файлов
}