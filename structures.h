
#include <string>
#include <vector>

struct Document {
    std::string filename;
    std::string filepath;
    std::vector<std::string> lines;
};

struct SearchResult {
    std::string filename;
    int matches = 0;
    std::vector<int> lineNumbers;
};