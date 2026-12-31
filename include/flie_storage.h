#ifndef LIBRARY_FILE_STORAGE_H
#define LIBRARY_FILE_STORAGE_H

#include <string>
#include <vector>

#include "models.h"

// Lưu trữ dữ liệu bằng file nhị phân (.dat), không dùng CSDL.
// Import/export và log dùng file văn bản (.txt).
// Ghi qua file tạm rồi đổi tên để tránh hỏng dữ liệu khi có sự cố.
class FileStorage {
public:
    explicit FileStorage(const std::string& dir);

    bool saveBooks(const std::vector<Book>& books) const;
    bool loadBooks(std::vector<Book>& books, std::string& err) const;
    bool saveReaders(const std::vector<Reader>& readers) const;
    bool loadReaders(std::vector<Reader>& readers, std::string& err) const;
    bool saveLoans(const std::vector<Loan>& loans) const;
    bool loadLoans(std::vector<Loan>& loans, std::string& err) const;
    bool saveHistory(const std::vector<Transaction>& history) const;
    bool loadHistory(std::vector<Transaction>& history, std::string& err) const;

    // Sao lưu các file .dat vào data/backup/yyyymmdd/.
    bool backup(std::string& backupDirOut, std::string& err) const;
    void appendLog(const std::string& message) const;

    static bool writeTextFile(const std::string& path, const std::vector<std::string>& lines);
    static bool readTextFile(const std::string& path, std::vector<std::string>& lines);

    std::string pathOf(const std::string& fileName) const;

private:
    std::string dir_;
    bool ensureDir() const;
};

#endif
