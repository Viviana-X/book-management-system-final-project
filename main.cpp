#include <iostream>
#include <fstream>
#include <sstream>
#include <string>

// 图书结点：图书记录由手写单链表保存。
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
        for (Book* current = head; current != nullptr; current = current->next) {
            if (current->id == id) return false;
        }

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

    // 从 CSV 文件逐行读取编号和书名，重复编号会被忽略。
    bool load(const std::string& fileName) {
        std::ifstream input(fileName);
        if (!input) return false;

        std::string line;
        while (std::getline(input, line)) {
            if (line.empty()) continue;
            std::stringstream row(line);
            std::string idText;
            std::string title;
            if (!std::getline(row, idText, ',')) continue;
            if (!std::getline(row, title)) continue;
            try {
                add(std::stoi(idText), title);
            } catch (const std::exception&) {
                std::cerr << "跳过格式错误的数据行：" << line << '\n';
            }
        }
        return true;
    }

    // 将当前链表内容写回 CSV 文件。
    bool save(const std::string& fileName) const {
        std::ofstream output(fileName);
        if (!output) return false;
        for (Book* current = head; current != nullptr; current = current->next) {
            output << current->id << ',' << current->title << '\n';
        }
        return static_cast<bool>(output);
    }
};

int main() {
    const std::string dataFile = "data/books.csv";
    BookList books;
    if (books.load(dataFile)) {
        std::cout << "已从 " << dataFile << " 加载数据。\n";
    } else {
        std::cout << "未找到数据文件，将从空列表开始。\n";
    }

    int choice = 0;
    while (choice != 3) {
        std::cout << "\n=== 图书管理系统 ===\n"
                  << "1. 添加图书\n"
                  << "2. 查看全部图书\n"
                  << "3. 保存并退出\n"
                  << "请选择：";

        if (!(std::cin >> choice)) {
            std::cout << "输入无效，程序结束。\n";
            return 1;
        }
        std::cin.ignore(10000, '\n');

        if (choice == 1) {
            int id;
            std::string title;
            std::cout << "编号：";
            if (!(std::cin >> id)) {
                std::cout << "编号必须是整数。\n";
                return 1;
            }
            std::cin.ignore(10000, '\n');
            std::cout << "书名：";
            std::getline(std::cin, title);

            if (title.empty()) {
                std::cout << "书名不能为空。\n";
            } else if (books.add(id, title)) {
                std::cout << "添加成功。\n";
            } else {
                std::cout << "添加失败：编号已存在。\n";
            }
        } else if (choice == 2) {
            books.showAll();
        } else if (choice == 3) {
            if (books.save(dataFile)) std::cout << "数据已保存，程序结束。\n";
            else std::cout << "保存失败：请检查 data 目录是否存在及是否可写。\n";
        } else {
            std::cout << "无效选项，请重新输入。\n";
        }
    }
    return 0;
}
