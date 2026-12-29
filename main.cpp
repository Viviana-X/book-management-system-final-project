#include <iostream>
#include <string>

// 图书结点：本次提交开始用单链表保存图书记录。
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

    // 释放动态申请的结点。
    ~BookList() {
        while (head != nullptr) {
            Book* old = head;
            head = head->next;
            delete old;
        }
    }

    // 在链表尾部添加图书，编号不能重复。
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

    // 遍历链表并显示图书。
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
};

int main() {
    BookList books;
    int choice = 0;

    while (choice != 3) {
        std::cout << "\n=== 图书管理系统 ===\n"
                  << "1. 添加图书\n"
                  << "2. 查看全部图书\n"
                  << "3. 退出\n"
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
            std::cout << "程序结束。\n";
        } else {
            std::cout << "无效选项，请重新输入。\n";
        }
    }
    return 0;
}
