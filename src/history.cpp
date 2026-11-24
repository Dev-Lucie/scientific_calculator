#include "history.h"

#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>

namespace fs = std::filesystem;

namespace {

std::string escapeCsvField(const std::string& field) {
    bool needsQuotes = field.find_first_of(",\"\n\r") != std::string::npos;
    if (!needsQuotes) {
        return field;
    }
    std::string escaped = "\"";
    for (char ch : field) {
        if (ch == '"') {
            escaped += "\"\"";
        } else {
            escaped += ch;
        }
    }
    escaped += "\"";
    return escaped;
}

bool parseCsvLine(const std::string& line, std::vector<std::string>& fields) {
    fields.clear();
    std::string current;
    bool inQuotes = false;

    for (size_t i = 0; i < line.size(); ++i) {
        char ch = line[i];
        if (inQuotes) {
            if (ch == '"') {
                if (i + 1 < line.size() && line[i + 1] == '"') {
                    current += '"';
                    ++i;
                } else {
                    inQuotes = false;
                }
            } else {
                current += ch;
            }
        } else {
            if (ch == '"') {
                inQuotes = true;
            } else if (ch == ',') {
                fields.push_back(current);
                current.clear();
            } else if (ch == '\r') {
                // Ignore CR for CRLF line endings
            } else {
                current += ch;
            }
        }
    }

    if (inQuotes) {
        return false; // Malformed unclosed quote
    }

    fields.push_back(current);
    return true;
}

void ensureParentDirectory(const std::string& filePath) {
    fs::path p(filePath);
    if (p.has_parent_path() && !fs::exists(p.parent_path())) {
        fs::create_directories(p.parent_path());
    }
}

} // namespace

bool loadHistoryFromCsv(const std::string& filePath, std::vector<HistoryEntry>& outEntries) {
    outEntries.clear();

    if (!fs::exists(filePath)) {
        return true; // Missing file on first run is normal
    }

    std::ifstream in(filePath);
    if (!in.is_open()) {
        return false;
    }

    std::string line;
    bool firstLine = true;
    while (std::getline(in, line)) {
        if (line.empty()) {
            continue;
        }
        std::vector<std::string> cols;
        if (!parseCsvLine(line, cols)) {
            continue;
        }
        if (firstLine) {
            firstLine = false;
            if (cols.size() >= 3 && cols[0] == "mode" && cols[1] == "expression" && cols[2] == "result") {
                continue; // Skip header row
            }
        }
        if (cols.size() >= 3) {
            outEntries.push_back(HistoryEntry{cols[0], cols[1], cols[2]});
        }
    }

    return true;
}

bool appendHistoryToCsv(const std::string& filePath, const HistoryEntry& entry) {
    ensureParentDirectory(filePath);

    bool needsHeader = !fs::exists(filePath) || fs::file_size(filePath) == 0;
    std::ofstream out(filePath, std::ios::app);
    if (!out.is_open()) {
        return false;
    }

    if (needsHeader) {
        out << "mode,expression,result\n";
    }

    out << escapeCsvField(entry.mode) << ","
        << escapeCsvField(entry.expression) << ","
        << escapeCsvField(entry.result) << "\n";

    return out.good();
}

void printHistory(const std::vector<HistoryEntry>& entries) {
    if (entries.empty()) {
        std::cout << "No calculation history found.\n";
        return;
    }

    std::cout << "\n--- Calculation History (" << entries.size() << ") ---\n";
    for (size_t i = 0; i < entries.size(); ++i) {
        std::cout << (i + 1) << ". [" << entries[i].mode << "] "
                  << entries[i].expression << " = " << entries[i].result << "\n";
    }
}