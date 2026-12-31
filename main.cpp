#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <limits>
#include <cstdlib>
#include <ctime>

// 图书结点：记录编号、书名和后继结点指针。
struct Book {
    int id;
    std::string title;
    Book* next;

    Book(int bookId, const std::string& bookTitle)
        : id(bookId), title(bookTitle), next(nullptr) {}
};

class BookList {
private:
    Book* head;

public:
    BookList() : head(nullptr) {}

    ~BookList() {
        while (head != nullptr) {
            Book* old = head;
            head = head->next;
            delete old;
        }
    }

    bool add(int id, const std::string& title) {
        if (findById(id) != nullptr) return false;
        Book* node = new Book(id, title);
        if (head == nullptr) {
            head = node;
            return true;
        }
        Book* current = head;
        while (current->next != nullptr) current = current->next;
        current->next = node;
        return true;
    }

    Book* findById(int id) const {
        for (Book* current = head; current != nullptr; current = current->next) {
            if (current->id == id) return current;
        }
        return nullptr;
    }

    bool remove(int id) {
        Book* previous = nullptr;
        Book* current = head;
        while (current != nullptr && current->id != id) {
            previous = current;
            current = current->next;
        }
        if (current == nullptr) return false;
        if (previous == nullptr) head = current->next;
        else previous->next = current->next;
        delete current;
        return true;
    }

    bool modify(int id, const std::string& newTitle) {
        Book* book = findById(id);
        if (book == nullptr) return false;
        book->title = newTitle;
        return true;
    }

    void showAll() const {
        if (head == nullptr) {
            std::cout << "目前没有图书记录。\n";
            return;
        }
        std::cout << "编号\t书名\n";
        for (Book* current = head; current != nullptr; current = current->next) {
            std::cout << current->id << '\t' << current->title << '\n';
        }
    }

    void searchByTitle(const std::string& keyword) const {
        bool found = false;
        for (Book* current = head; current != nullptr; current = current->next) {
            if (current->title.find(keyword) != std::string::npos) {
                std::cout << current->id << '\t' << current->title << '\n';
                found = true;
            }
        }
        if (!found) std::cout << "未找到匹配的图书。\n";
    }

    // 以单链表冒泡排序方式按编号升序排列记录。
    void sortById() {
        if (head == nullptr || head->next == nullptr) return;
        bool changed;
        do {
            changed = false;
            for (Book* current = head; current->next != nullptr; current = current->next) {
                if (current->id > current->next->id) {
                    int tempId = current->id;
                    current->id = current->next->id;
                    current->next->id = tempId;
                    current->title.swap(current->next->title);
                    changed = true;
                }
            }
        } while (changed);
    }

    // 输出藏书总量以及当前编号范围。
    void showStatistics() const {
        int count = 0;
        int minId = 0;
        int maxId = 0;
        for (Book* current = head; current != nullptr; current = current->next) {
            if (count == 0) minId = maxId = current->id;
            else {
                if (current->id < minId) minId = current->id;
                if (current->id > maxId) maxId = current->id;
            }
            ++count;
        }
        std::cout << "图书总数：" << count << '\n';
        if (count > 0) std::cout << "编号范围：" << minId << " - " << maxId << '\n';
        else std::cout << "暂无编号范围。\n";
    }

    // 特色功能：从现有图书中随机推荐一本。
    void recommendRandom() const {
        int count = 0;
        for (Book* current = head; current != nullptr; current = current->next) ++count;
        if (count == 0) {
            std::cout << "目前没有图书，无法推荐。\n";
            return;
        }
        int target = std::rand() % count;
        Book* current = head;
        while (target-- > 0) current = current->next;
        std::cout << "今日推荐：" << current->id << " - " << current->title << '\n';
    }

    bool load(const std::string& fileName) {
        std::ifstream input(fileName);
        if (!input) return false;
        std::string line;
        while (std::getline(input, line)) {
            if (line.empty()) continue;
            std::stringstream row(line);
            std::string idText;
            std::string title;
            if (!std::getline(row, idText, ',') || !std::getline(row, title)) {
                std::cerr << "跳过格式错误的数据行：" << line << '\n';
                continue;
            }
            try {
                std::size_t parsed = 0;
                int id = std::stoi(idText, &parsed);
                if (parsed != idText.size() || title.empty() || !add(id, title))
                    std::cerr << "跳过无效或重复的数据行：" << line << '\n';
            } catch (const std::exception&) {
                std::cerr << "跳过编号格式错误的数据行：" << line << '\n';
            }
        }
        return true;
    }

    bool save(const std::string& fileName) const {
        std::ofstream output(fileName);
        if (!output) return false;
        for (Book* current = head; current != nullptr; current = current->next)
            output << current->id << ',' << current->title << '\n';
        return static_cast<bool>(output);
    }
};

int readInt(const std::string& prompt) {
    int value;
    while (true) {
        std::cout << prompt;
        if (std::cin >> value) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return value;
        }
        std::cout << "请输入有效整数。\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

int main() {
    std::srand(static_cast<unsigned int>(std::time(nullptr)));
    const std::string dataFile = "data/books.csv";
    BookList books;
    if (books.load(dataFile)) std::cout << "已从 " << dataFile << " 加载数据。\n";
    else std::cout << "未找到数据文件，将从空列表开始。\n";

    bool running = true;
    while (running) {
        std::cout << "\n=== 图书管理系统 ===\n"
                  << "1. 添加图书\n2. 查看全部图书\n3. 按书名关键词查询\n"
                  << "4. 修改书名\n5. 删除图书\n6. 保存并退出\n"
                  << "7. 按编号升序排序\n8. 藏书统计\n9. 随机推荐一本图书\n";
        int choice = readInt("请选择：");

        if (choice == 1) {
            int id = readInt("编号：");
            std::string title;
            std::cout << "书名：";
            std::getline(std::cin, title);
            if (title.empty()) std::cout << "添加失败：书名不能为空。\n";
            else if (books.add(id, title)) std::cout << "添加成功。\n";
            else std::cout << "添加失败：编号已存在。\n";
        } else if (choice == 2) {
            books.showAll();
        } else if (choice == 3) {
            std::string keyword;
            std::cout << "请输入书名关键词：";
            std::getline(std::cin, keyword);
            if (keyword.empty()) std::cout << "关键词不能为空。\n";
            else books.searchByTitle(keyword);
        } else if (choice == 4) {
            int id = readInt("请输入要修改的编号：");
            std::string title;
            std::cout << "请输入新书名：";
            std::getline(std::cin, title);
            if (title.empty()) std::cout << "修改失败：书名不能为空。\n";
            else if (books.modify(id, title)) std::cout << "修改成功。\n";
            else std::cout << "修改失败：未找到该编号。\n";
        } else if (choice == 5) {
            int id = readInt("请输入要删除的编号：");
            if (books.remove(id)) std::cout << "删除成功。\n";
            else std::cout << "删除失败：未找到该编号。\n";
        } else if (choice == 6) {
            if (books.save(dataFile)) {
                std::cout << "数据已保存。\n";
                running = false;
            } else std::cout << "保存失败：请检查 data 目录是否存在及是否可写。\n";
        } else if (choice == 7) {
            books.sortById();
            std::cout << "已按编号升序排列。\n";
            books.showAll();
        } else if (choice == 8) {
            books.showStatistics();
        } else if (choice == 9) {
            books.recommendRandom();
        } else {
            std::cout << "无效选项，请重新输入。\n";
        }
    }
    return 0;
}
