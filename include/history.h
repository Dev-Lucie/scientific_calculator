#ifndef HISTORY_H
#define HISTORY_H

#include <string>
#include <vector>

struct HistoryEntry {
    std::string mode;
    std::string expression;
    std::string result;
};

bool loadHistoryFromCsv(const std::string& filePath, std::vector<HistoryEntry>& outEntries);
bool appendHistoryToCsv(const std::string& filePath, const HistoryEntry& entry);
void printHistory(const std::vector<HistoryEntry>& entries);

#endif // HISTORY_H