#include <iostream>

// 图书记录的基本字段，后续提交再扩展和使用。
struct Book {
    int id;
    char title[100];
};

int main() {
    int choice = 0;

    while (choice != 2) {
        std::cout << "\n=== 图书管理系统 ===\n"
                  << "1. 图书管理（功能待实现）\n"
                  << "2. 退出\n"
                  << "请选择：";

        if (!(std::cin >> choice)) {
            std::cout << "输入无效，程序结束。\n";
            return 1;
        }

        if (choice == 1) {
            std::cout << "图书管理功能将在后续提交中实现。\n";
        } else if (choice == 2) {
            std::cout << "程序结束。\n";
        } else {
            std::cout << "无效选项，请重新输入。\n";
        }
    }
    return 0;
}
