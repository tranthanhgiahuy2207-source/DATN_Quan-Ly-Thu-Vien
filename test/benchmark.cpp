#include <algorithm>
#include <chrono>
#include <cstdio>
#include <fstream>
#include <iostream>
#include <random>
#include <string>
#include <vector>

#include "avl_tree.h"
#include "bst.h"
#include "hash_table.h"
#include "trie.h"

using Clock = std::chrono::steady_clock;

template <typename F>
double timeMs(F f) {
    auto t0 = Clock::now();
    f();
    auto t1 = Clock::now();
    return std::chrono::duration<double, std::milli>(t1 - t0).count();
}

struct Row {
    size_t n;
    std::string op, structure;
    double ms;
};

int main() {
    std::vector<Row> rows;
    std::mt19937 rng(7);
    const size_t kQueries = 2000;
    volatile long long sink = 0;  // ngăn trình biên dịch tối ưu bỏ vòng lặp

    for (size_t n : {1000u, 10000u, 50000u}) {
        // Tạo n khóa ISBN giả, xáo trộn để BST không suy biến.
        std::vector<std::string> keys;
        keys.reserve(n);
        for (size_t i = 0; i < n; ++i) keys.push_back("978" + std::to_string(1000000000ULL + i));
        std::shuffle(keys.begin(), keys.end(), rng);
        std::vector<std::string> queries;
        for (size_t i = 0; i < kQueries; ++i) queries.push_back(keys[rng() % n]);

        // ---- Chèn ----
        AVLTree<std::string, int> avl;
        BST<std::string, int> bst;
        HashTable<int> ht;
        rows.push_back({n, "Chèn", "AVL", timeMs([&] { for (auto& k : keys) avl.insert(k, 1); })});
        rows.push_back({n, "Chèn", "BST (ngẫu nhiên)", timeMs([&] { for (auto& k : keys) bst.insert(k, 1); })});
        rows.push_back({n, "Chèn", "Hash Table", timeMs([&] { for (auto& k : keys) ht.put(k, 1); })});

        // ---- Tìm kiếm (2000 truy vấn) ----
        rows.push_back({n, "Tìm " + std::to_string(kQueries), "AVL", timeMs([&] {
            for (auto& q : queries) sink += *avl.find(q);
        })});
        rows.push_back({n, "Tìm " + std::to_string(kQueries), "BST (ngẫu nhiên)", timeMs([&] {
            for (auto& q : queries) sink += *bst.find(q);
        })});
        rows.push_back({n, "Tìm " + std::to_string(kQueries), "Hash Table", timeMs([&] {
            for (auto& q : queries) sink += *ht.get(q);
        })});

        // Tìm tuần tự trên mảng (đối chứng cho Hash)
        std::vector<std::pair<std::string, int>> linear;
        linear.reserve(n);
        for (auto& k : keys) linear.emplace_back(k, 1);
        rows.push_back({n, "Tìm " + std::to_string(kQueries), "Tìm tuần tự (mảng)", timeMs([&] {
            for (auto& q : queries) {
                auto it = std::find_if(linear.begin(), linear.end(), [&](const auto& p) { return p.first == q; });
                sink += it->second;
            }
        })});

        // ---- Tiền tố tên sách: Trie vs quét tuyến tính ----
        std::vector<std::string> titles;
        titles.reserve(n);
        for (size_t i = 0; i < n; ++i) {
            std::string t;
            size_t len = 6 + rng() % 12;
            for (size_t j = 0; j < len; ++j) t += static_cast<char>('a' + rng() % 26);
            titles.push_back(t);
        }
        Trie trie;
        for (size_t i = 0; i < n; ++i) trie.insert(titles[i], keys[i]);
        std::vector<std::string> prefixes;
        for (size_t i = 0; i < 500; ++i) prefixes.push_back(titles[rng() % n].substr(0, 3));
        rows.push_back({n, "Tiền tố (500 truy vấn)", "Trie (top 10)", timeMs([&] {
            for (auto& p : prefixes) sink += static_cast<long long>(trie.startsWith(p, 10).size());
        })});
        rows.push_back({n, "Tiền tố (500 truy vấn)", "Quét tuyến tính", timeMs([&] {
            for (auto& p : prefixes) {
                int found = 0;
                for (auto& t : titles) {
                    if (t.compare(0, p.size(), p) == 0 && ++found == 10) break;
                }
                sink += found;
            }
        })});
    }

    // In bảng
    std::printf("%-8s %-24s %-22s %12s\n", "n", "Thao tác", "Cấu trúc", "Thời gian (ms)");
    std::printf("%s\n", std::string(70, '-').c_str());
    for (const auto& r : rows)
        std::printf("%-8zu %-24s %-22s %12.3f\n", r.n, r.op.c_str(), r.structure.c_str(), r.ms);

    std::ofstream csv("docs/benchmark_results.csv");
    if (csv) {
        csv << "n,operation,structure,time_ms\n";
        for (const auto& r : rows) csv << r.n << "," << r.op << "," << r.structure << "," << r.ms << "\n";
        std::cout << "\nĐã ghi docs/benchmark_results.csv\n";
    } else {
        std::cout << "\nKhông ghi được docs/benchmark_results.csv (chạy từ thư mục gốc dự án)\n";
    }
    return 0;
}
