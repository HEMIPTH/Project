
#include "structures.h"
#include <string>
#include <vector>

bool isDirectoryValid(const std::string& dirPath);
std::vector<std::string> getTextFilePaths(const std::string& dirPath);
Document loadSingleDocument(const std::string& filePath);
std::vector<Document> loadAllDocuments(const std::string& dirPath);