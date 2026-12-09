#include <algorithm>
#include <iostream>
#include <map>
#include <random>
#include <vector>

#include "avl_tree.h"
#include "bst.h"
#include "dynamic_array.h"
#include "graph.h"
#include "hash_table.h"
#include "linked_list.h"
#include "models.h"
#include "trie.h"
#include "utils.h"

namespace {

int gPassed = 0, gFailed = 0;

void check(bool cond, const char* expr, int line) {
    if (cond) {
        ++gPassed;
    } else {
        ++gFailed;
        std::cerr << "  FAIL (dòng " << line << "): " << expr << "\n";
    }
}
#define CHECK(cond) check((cond), #cond, __LINE__)

void testAvl() {
    std::cout << "[AVL] Cây AVL\n";
    AVLTree<int, int> t;
    for (int i = 1; i <= 1000; ++i) t.insert(i, i * 10);  // chèn tăng dần (trường hợp xấu với BST)
    CHECK(t.size() == 1000);
    CHECK(t.height() <= 15);
    CHECK(t.find(500) != nullptr && *t.find(500) == 5000);
    CHECK(t.find(5000) == nullptr);
    CHECK(!t.insert(500, 1) && *t.find(500) == 1);  // cập nhật
    for (int i = 1; i <= 500; ++i) CHECK(t.remove(i));
    CHECK(t.size() == 500 && t.find(1) == nullptr);
    CHECK(t.height() <= 13);
    std::vector<int> keys;
    t.inorder([&keys](const int& k, const int&) { keys.push_back(k); });
    CHECK(std::is_sorted(keys.begin(), keys.end()) && keys.size() == 500);

    std::mt19937 rng(42);
    AVLTree<int, int> r;
    std::map<int, int> ref;
    for (int i = 0; i < 5000; ++i) {
        int k = static_cast<int>(rng() % 300);
        if (rng() % 3 == 0) {
            bool expected = ref.erase(k) == 1;
            CHECK(r.remove(k) == expected);
        } else {
            r.insert(k, i);
            ref[k] = i;
        }
    }
    CHECK(r.size() == ref.size());
    bool same = true;
    for (const auto& kv : ref) {
        const int* v = r.find(kv.first);
        if (!v || *v != kv.second) same = false;
    }
    CHECK(same);
}

void testBst() {
    std::cout << "[BST] Cây nhị phân tìm kiếm\n";
    BST<std::string, int> t;
    for (const char* s : {"Mắt biếc", "Chí Phèo", "1984", "Nhà giả kim", "Clean Code"})
        t.insert(s, 1);
    CHECK(t.size() == 5);
    std::vector<std::string> order;
    t.inorder([&order](const std::string& k, const int&) { order.push_back(k); });
    CHECK(std::is_sorted(order.begin(), order.end()));
    CHECK(t.remove("Chí Phèo"));
    CHECK(!t.remove("Không có"));
    CHECK(t.find("Chí Phèo") == nullptr && t.find("1984") != nullptr);
    CHECK(t.size() == 4);
}

void testHash() {
    std::cout << "[HASH] Bảng băm separate chaining\n";
    HashTable<int> h(4);
    for (int i = 0; i < 1000; ++i) h.put("CMND" + std::to_string(i), i);
    CHECK(h.size() == 1000);
    CHECK(h.bucketCount() >= 1000);  // đã tự mở rộng
    CHECK(h.loadFactor() <= 0.75);
    CHECK(h.get("CMND777") && *h.get("CMND777") == 777);
    CHECK(h.get("khong-co") == nullptr);
    CHECK(!h.put("CMND5", 55) && *h.get("CMND5") == 55);
    CHECK(h.remove("CMND5") && h.get("CMND5") == nullptr && h.size() == 999);
    size_t visited = 0;
    h.forEach([&visited](const std::string&, const int&) { ++visited; });
    CHECK(visited == 999);
}

void testLinkedList() {
    std::cout << "[LIST] Danh sách liên kết\n";
    LinkedList<int> l;
    for (int i = 1; i <= 5; ++i) l.pushBack(i);
    CHECK(l.size() == 5);
    CHECK(l.findIf([](int x) { return x == 3; }) != nullptr);
    CHECK(l.removeIf([](int x) { return x == 5; }));  // xóa phần tử cuối
    CHECK(l.size() == 4);
    CHECK(l.removeIf([](int x) { return x == 1; }));  // xóa phần tử đầu
    CHECK(!l.removeIf([](int x) { return x == 99; }));
    l.pushBack(9);
    std::vector<int> got;
    l.forEach([&got](int x) { got.push_back(x); });
    CHECK((got == std::vector<int>{2, 3, 4, 9}));
}

void testDynamicArray() {
    std::cout << "[ARRAY] Mảng động\n";
    DynamicArray<int> a;
    for (int i = 0; i < 100; ++i) a.push_back(i);
    CHECK(a.size() == 100 && a.capacity() >= 100);
    CHECK(a.at(42) == 42);
    bool threw = false;
    try { a.at(100); } catch (const std::out_of_range&) { threw = true; }
    CHECK(threw);
}

void testGraph() {
    std::cout << "[GRAPH] Đồ thị: BFS / DFS\n";
    Graph g;
    g.addEdge("A", "B");
    g.addEdge("A", "C");
    g.addEdge("B", "D");
    g.addEdge("C", "D");
    g.addEdge("D", "E");
    g.addEdge("A", "B");  // cạnh trùng: bỏ qua
    CHECK(g.edgeCount() == 5);
    auto bfs = g.bfs("A", 10);
    CHECK((bfs == std::vector<std::string>{"B", "C", "D", "E"}));
    auto dfs = g.dfs("A", 10);
    CHECK(dfs.size() == 4 && dfs.front() == "B");
    CHECK(g.bfs("A", 2).size() == 2);
    CHECK(g.bfs("Z", 5).empty());
    g.removeVertex("D");
    CHECK(g.edgeCount() == 2 && !g.hasVertex("D"));
}

void testTrie() {
    std::cout << "[TRIE] Cây tiền tố (CTDL tự tìm hiểu)\n";
    Trie t;
    t.insert("toan", "111");
    t.insert("toan cao cap", "222");
    t.insert("tam ly", "333");
    t.insert("tat den", "444");
    CHECK(t.size() == 4);
    auto r = t.startsWith("to", 10);
    CHECK((r == std::vector<std::string>{"111", "222"}));
    CHECK(t.startsWith("t", 2).size() == 2);
    CHECK(t.startsWith("xyz", 5).empty());
    CHECK(t.remove("toan", "111") && t.startsWith("toan", 5).size() == 1);
    CHECK(!t.remove("toan", "111"));
}

void testDate() {
    std::cout << "[DATE] Ngày tháng\n";
    Date d{2026, 12, 7};
    CHECK(d.isValid());
    CHECK(Date::fromDays(d.toDays()).year == 2026 && Date::fromDays(d.toDays()).day == 7);
    Date due = d.addDays(14);
    CHECK(due.year == 2026 && due.month == 12 && due.day == 21);
    Date cross = Date{2026, 12, 25}.addDays(14);
    CHECK(cross.year == 2027 && cross.month == 1 && cross.day == 8);
    CHECK(!(Date{2026, 2, 29}).isValid());
    CHECK((Date{2024, 2, 29}).isValid());
    CHECK((Date{2026, 9, 1} < Date{2026, 9, 2}));
    Date p;
    CHECK(Date::parse("12/09/2026", p) && p.month == 9 && p.day == 12);
    CHECK(!Date::parse("31/02/2026", p));
    CHECK(!Date::parse("abc", p));
}

void testUtils() {
    std::cout << "[UTIL] Kiểm tra dữ liệu\n";
    CHECK(util::isValidIsbn("9786040000001"));
    CHECK(util::normalizeIsbn("978-604-0000-001") == "9786040000001");
    CHECK(!util::isValidIsbn("12345"));
    CHECK(util::isValidCardId("001201000001"));
    CHECK(!util::isValidCardId("12345"));
    CHECK(util::isValidEmail("a@b.co") && util::isValidEmail(""));
    CHECK(!util::isValidEmail("abc"));
    CHECK(util::isValidPhone("0912345678") && !util::isValidPhone("12ab"));
    CHECK(util::formatVnd(12000) == "12.000 đ");
    CHECK(util::displayWidth("Nhà") == 3);
    CHECK(util::fitWidth("Nhà giả kim dài quá", 8).size() > 0);
    CHECK(util::displayWidth(util::fitWidth("Nhà giả kim dài quá", 8)) == 8);
}

}  // namespace

int main() {
    testAvl();
    testBst();
    testHash();
    testLinkedList();
    testDynamicArray();
    testGraph();
    testTrie();
    testDate();
    testUtils();
    std::cout << "\nKẾT QUẢ: " << gPassed << " đạt, " << gFailed << " lỗi\n";
    return gFailed == 0 ? 0 : 1;
}
