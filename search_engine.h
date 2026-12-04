
#include "structures.h"
#include "string"
#include <vector>

int countInLine(const std::string& line, const std::string& ask);
SearchResult searchInDoc(const Document& doc, const std::string& ask);
std::vector<SearchResult> searchAll(const std::vector<Document>& docs, const std::string& ask);
