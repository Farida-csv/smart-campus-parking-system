#ifndef CSVUTIL_H
#define CSVUTIL_H

// Small CSV helpers shared by the Csv*Repository classes.
// Fields containing commas or quotes are wrapped in "..." with "" for a literal quote.

#include <filesystem>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>
#include <system_error>
#include <vector>

namespace csv {

using Row = std::vector<std::string>;

inline std::string escapeField(const std::string& field) {
    std::string clean;
    for (char c : field) clean += (c == '\n' || c == '\r') ? ' ' : c;

    if (clean.find_first_of(",\"") == std::string::npos) return clean;

    std::string out = "\"";
    for (char c : clean) {
        if (c == '"') out += "\"\"";
        else out += c;
    }
    return out + "\"";
}

inline std::string joinRow(const Row& row) {
    std::string line;
    for (size_t i = 0; i < row.size(); i++) {
        if (i > 0) line += ',';
        line += escapeField(row[i]);
    }
    return line;
}

inline Row parseLine(const std::string& line) {
    Row fields;
    std::string current;
    bool inQuotes = false;

    for (size_t i = 0; i < line.size(); i++) {
        char c = line[i];
        if (inQuotes) {
            if (c == '"') {
                if (i + 1 < line.size() && line[i + 1] == '"') { current += '"'; i++; }
                else inQuotes = false;
            } else {
                current += c;
            }
        } else if (c == '"') {
            inQuotes = true;
        } else if (c == ',') {
            fields.push_back(current);
            current.clear();
        } else {
            current += c;
        }
    }
    fields.push_back(current);
    return fields;
}

// Returns the data rows (header and blank lines skipped). A missing file means "no data yet".
inline std::vector<Row> readFile(const std::string& path) {
    std::vector<Row> rows;
    std::ifstream in(path);
    if (!in) return rows;

    std::string line;
    bool isHeader = true;
    while (std::getline(in, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (isHeader) { isHeader = false; continue; }
        if (line.empty()) continue;
        rows.push_back(parseLine(line));
    }
    return rows;
}

// Writes to "<path>.tmp" first and then renames, so a crash mid-save can't leave a half-written file.
inline void writeFile(const std::string& path, const Row& header, const std::vector<Row>& rows) {
    namespace fs = std::filesystem;
    fs::path target(path);
    if (target.has_parent_path()) fs::create_directories(target.parent_path());

    std::string tmp = path + ".tmp";
    {
        std::ofstream out(tmp, std::ios::trunc);
        if (!out) throw std::runtime_error("Cannot write file: " + path);
        out << joinRow(header) << "\n";
        for (const auto& row : rows) out << joinRow(row) << "\n";
        out.flush();
        if (!out) throw std::runtime_error("Error while writing file: " + path);
    }

    std::error_code ec;
    fs::rename(tmp, target, ec);
    if (ec) {                       // some platforms refuse to rename over an existing file
        fs::remove(target, ec);
        fs::rename(tmp, target, ec);
        if (ec) throw std::runtime_error("Cannot replace file: " + path);
    }
}

inline void warnBadRow(const std::string& path) {
    std::cerr << "Warning: skipped a malformed row in " << path << "\n";
}

}  // namespace csv

#endif
