#ifndef LIBRARY_LIBRARY_H
#define LIBRARY_LIBRARY_H

#include <map>
#include <string>
#include <utility>
#include <vector>

#include "avl_tree.h"
#include "bst.h"
#include "dynamic_array.h"
#include "file_storage.h"
#include "graph.h"
#include "hash_table.h"
#include "linked_list.h"
#include "models.h"
#include "trie.h"

// Lớp điều phối nghiệp vụ: giữ toàn bộ CTDL và xử lý yêu cầu từ menu.
//   Sách        : AVL (theo ISBN) + BST (theo tên) + Trie (tiền tố) + Đồ thị (cùng thể loại)
//   Độc giả     : Bảng băm separate chaining (theo CMND)
//   Phiếu mượn  : Danh sách liên kết đơn
//   Lịch sử GD  : Mảng động tự cài đặt
class Library {
public:
    explicit Library(const std::string& dataDir = "data");
    Library(const Library&) = delete;
    Library& operator=(const Library&) = delete;

    // ---------- Sách ----------
    bool addBook(Book b, std::string& err);
    bool updateBook(const Book& b, std::string& err);
    bool deleteBook(const std::string& isbn, std::string& err);
    const Book* findBook(const std::string& isbn) const;
    std::vector<Book> booksByIsbn() const;   // in-order AVL
    std::vector<Book> booksByTitle() const;  // in-order BST
    std::vector<Book> suggestTitles(const std::string& prefix, size_t maxResults) const;
    size_t bookCount() const { return books_.size(); }

    // ---------- Độc giả ----------
    bool addReader(const Reader& r, std::string& err);
    bool updateReader(const Reader& r, std::string& err);
    bool deleteReader(const std::string& cardId, std::string& err);
    const Reader* findReader(const std::string& cardId) const;
    std::vector<Reader> allReaders() const;
    std::map<int, int> readerCountByType() const;
    size_t readerCount() const { return readers_.size(); }

    // ---------- Mượn / trả ----------
    bool borrowBook(const std::string& cardId, const std::string& isbn, const Date& today,
                    Loan& out, std::string& err);
    bool returnBook(const std::string& loanId, const Date& today, long long& fine, std::string& err);
    std::vector<Loan> loansOf(const std::string& cardId) const;
    std::vector<Loan> allLoans() const;
    size_t loanCount() const { return loans_.size(); }
    std::vector<Transaction> history() const;

    // ---------- Gợi ý & thống kê ----------
    std::vector<std::string> suggestSameGenre(const std::string& isbn, size_t maxResults, bool depthFirst) const;
    std::vector<std::pair<std::string, int>> suggestByHistory(const std::string& isbn, size_t maxResults) const;
    std::map<std::string, int> borrowsPerMonth() const;   // "yyyy-mm" -> số lượt
    std::map<std::string, int> borrowsPerGenre() const;
    std::vector<Book> topBooks(size_t n) const;
    std::vector<std::pair<std::string, int>> topReaders(size_t n) const;  // (CMND, số lượt)
    std::vector<std::string> reportLines(const Date& today) const;

    // ---------- Import / export ----------
    // Trả về số bản ghi nạp thành công (-1 nếu không mở được file). Lỗi từng dòng đưa vào errors.
    int importBooks(const std::string& path, std::vector<std::string>& errors);
    int importReaders(const std::string& path, std::vector<std::string>& errors);
    int importLoans(const std::string& path, std::vector<std::string>& errors);
    bool exportBooks(const std::string& path, std::string& err) const;
    bool exportReport(const std::string& path, const Date& today, std::string& err) const;

    // ---------- Lưu trữ ----------
    bool load(std::string& err);
    bool save(std::string& err);
    bool backup(std::string& backupDir, std::string& err);
    void logEvent(const std::string& msg) const { storage_.appendLog(msg); }

private:
    std::string dataDir_;
    AVLTree<std::string, Book> books_;
    BST<std::string, std::string> titleIndex_;  // khóa "tên|isbn" -> isbn
    HashTable<Reader> readers_;
    LinkedList<Loan> loans_;
    DynamicArray<Transaction> history_;
    Graph graph_;
    Trie trie_;
    FileStorage storage_;

    void rebuildDerivedIndexes();     // dựng lại BST tên, Trie, đồ thị từ AVL
    void recalcAvailability();        // available = quantity - số bản đang mượn
    int activeCopies(const std::string& isbn) const;
    int activeLoanCount(const std::string& cardId) const;
    bool hasActiveLoan(const std::string& cardId, const std::string& isbn) const;
    bool hasOverdue(const std::string& cardId, const Date& today) const;
    bool loanIdExists(const std::string& loanId) const;
    std::string nextLoanId();
};

#endif
