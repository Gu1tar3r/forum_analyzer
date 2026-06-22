#include "Filter.h"
#include "KMP.h"

std::pair<bool, std::string> filterText(
    const std::string& text,
    const std::vector<std::string>& sensitiveWords
) {
    bool hasSensitive = false;
    std::string result = text;
    for (const auto& word : sensitiveWords) {
        int pos = kmpSearch(result, word);
        while (pos != -1) {
            hasSensitive = true;
            result.replace(pos, word.length(), "***");
            pos = kmpSearch(result, word);
        }
    }
    return {hasSensitive, result};
}