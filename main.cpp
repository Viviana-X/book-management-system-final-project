#include <iostream>
#include <fstream>
#include <string>
#include <stdexcept>
#include <cctype>
#include <cstdlib>
#include <ctime>

// 去掉字符串首尾的空白字符。数据行和键盘输入都使用同一套规则。
std::string trim(const std::string& text) {
    std::size_t begin = 0;
    std::size_t end = text.size();
    while (begin < end && std::isspace(static_cast<unsigned char>(text[begin]))) ++begin;
    while (end > begin && std::isspace(static_cast<unsigned char>(text[end - 1]))) --end;
    return text.substr(begin, end - begin);
}

// 严格解析一个十进制整数：不允许“12abc”这类带多余字符的输入。
bool parseInt(const std::string& text, int& value) {
    if (text.empty()) return false;
    try {
        std::size_t parsed = 0;
        int parsedValue = std::stoi(text, &parsed);
        if (parsed != text.size()) return false;
        value = parsedValue;
        return true;
    } catch (const std::exception&) {
        return false;
    }
}

// 读取一行文本并去掉首尾空白；输入流结束时返回 false。
bool readLine(const std::string& prompt, std::string& text) {
    std::cout << prompt;
    if (!std::getline(std::cin, text)) return false;
    text = trim(text);
    return true;
}

// 读取整数；输入非法时重新输入，输入流结束时返回 false。
bool readInt(const std::string& prompt, int& value) {
    std::string line;
    while (true) {
        if (!readLine(prompt, line)) return false;
        if (parseInt(line, value)) return true;
        std::cout << "请输入有效整数。\n";
    }
}

// 图书结点：图书记录保存在手写单链表中。
struct Book {
    int id;
    std::string title;
    Book* next;
    Book(int bookId, const std::string& bookTitle)
        : id(bookId), title(bookTitle), next(nullptr) {}
};

// BookList 用头指针管理单链表，析构时逐个释放结点。
class BookList {
private:
    Book* head;

public:
    BookList() : head(nullptr) {}
    BookList(const BookList&) = delete;
    BookList& operator=(const BookList&) = delete;

    // 释放所有结点，避免程序结束时内存泄漏。
    ~BookList() {
        while (head != nullptr) {
            Book* old = head;
            head = head->next;
            delete old;
        }
    }

    // 在链表尾部插入新结点；编号重复时返回 false。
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

    // 按编号查找结点；未找到时返回 nullptr。
    Book* findById(int id) const {
        for (Book* current = head; current != nullptr; current = current->next)
            if (current->id == id) return current;
        return nullptr;
    }

    // 删除指定编号的结点，同时维护头指针和前驱结点的 next 指针。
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

    // 找到编号后更新书名；未找到时返回 false。
    bool modify(int id, const std::string& newTitle) {
        Book* book = findById(id);
        if (book == nullptr) return false;
        book->title = newTitle;
        return true;
    }

    // 依次输出所有结点；空链表时给出提示。
    void showAll() const {
        if (head == nullptr) {
            std::cout << "目前没有图书记录。\n";
            return;
        }
        std::cout << "编号\t书名\n";
        for (Book* current = head; current != nullptr; current = current->next)
            std::cout << current->id << '\t' << current->title << '\n';
    }

    // 输出指定编号的图书；未找到时给出提示。
    bool showById(int id) const {
        Book* book = findById(id);
        if (book == nullptr) {
            std::cout << "未找到该编号的图书。\n";
            return false;
        }
        std::cout << "编号\t书名\n" << book->id << '\t' << book->title << '\n';
        return true;
    }

    // 按书名子串查询，输出所有匹配结点；无匹配时输出提示。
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

    // 按编号升序插入排序：只修改 next 指针，不交换结点的数据域。
    void sortById() {
        if (head == nullptr || head->next == nullptr) return;
        Book* sorted = nullptr;
        Book* current = head;
        while (current != nullptr) {
            Book* nextNode = current->next;
            current->next = nullptr;
            if (sorted == nullptr || current->id < sorted->id) {
                current->next = sorted;
                sorted = current;
            } else {
                Book* previous = sorted;
                while (previous->next != nullptr && previous->next->id < current->id)
                    previous = previous->next;
                current->next = previous->next;
                previous->next = current;
            }
            current = nextNode;
        }
        head = sorted;
    }

    // 统计结点数量以及编号的最小值和最大值。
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
        if (count == 0) std::cout << "暂无编号范围。\n";
        else std::cout << "编号范围：" << minId << " - " << maxId << '\n';
    }

    // 特色功能：统计结点数量后随机选择一个结点作为推荐。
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

    // 文件每行格式为“编号,书名”；书名可以包含逗号，但不能包含换行。
    bool load(const std::string& fileName) {
        std::ifstream input(fileName);
        if (!input) return false;
        std::string line;
        while (std::getline(input, line)) {
            line = trim(line);
            if (line.empty()) continue;
            std::size_t comma = line.find(',');
            if (comma == std::string::npos) {
                std::cerr << "跳过格式错误的数据行：" << line << '\n';
                continue;
            }
            std::string idText = trim(line.substr(0, comma));
            std::string title = trim(line.substr(comma + 1));
            int id;
            if (!parseInt(idText, id)) {
                std::cerr << "跳过编号格式错误的数据行：" << line << '\n';
            } else if (title.empty() || !add(id, title)) {
                std::cerr << "跳过无效或重复的数据行：" << line << '\n';
            }
        }
        return true;
    }

    // 按行写出编号和书名；关闭文件后检查写入是否成功。
    bool save(const std::string& fileName) const {
        std::ofstream output(fileName);
        if (!output) return false;
        for (Book* current = head; current != nullptr; current = current->next)
            output << current->id << ',' << current->title << '\n';
        output.close();
        return !output.fail();
    }
};

// 程序入口：选择数据文件，循环执行菜单操作，退出时保存数据。
int main() {
    std::srand(static_cast<unsigned int>(std::time(nullptr)));
    const std::string defaultDataFile = "data/books.csv";
    std::string dataFile;
    if (!readLine("数据文件路径（回车默认 " + defaultDataFile + "）：", dataFile)) {
        std::cout << "\n检测到输入结束，将使用默认数据文件。\n";
        dataFile = defaultDataFile;
    }
    if (dataFile.size() >= 2 && dataFile.front() == '"' && dataFile.back() == '"')
        dataFile = dataFile.substr(1, dataFile.size() - 2);
    if (dataFile.empty()) dataFile = defaultDataFile;

    BookList books;
    if (books.load(dataFile)) std::cout << "已从 " << dataFile << " 加载数据。\n";
    else std::cout << "未找到数据文件，将从空列表开始。\n";

    bool running = true;
    while (running) {
        std::cout << "\n=== 图书管理系统 ===\n"
                  << "1. 添加图书\n2. 查看全部图书\n3. 按编号查询\n"
                  << "4. 按书名关键词查询\n5. 修改书名\n6. 删除图书\n"
                  << "7. 保存并退出\n8. 按编号升序排序\n9. 藏书统计\n"
                  << "10. 随机推荐一本图书\n";
        int choice;
        if (!readInt("请选择：", choice)) {
            std::cout << "检测到输入结束，正在保存数据。\n";
            running = false;
            break;
        }

        if (choice == 1) {
            int id;
            if (!readInt("编号：", id)) { running = false; break; }
            std::string title;
            if (!readLine("书名：", title)) { running = false; break; }
            if (title.empty()) std::cout << "添加失败：书名不能为空。\n";
            else if (books.add(id, title)) std::cout << "添加成功。\n";
            else std::cout << "添加失败：编号已存在。\n";
        } else if (choice == 2) {
            books.showAll();
        } else if (choice == 3) {
            int id;
            if (!readInt("请输入要查询的编号：", id)) { running = false; break; }
            books.showById(id);
        } else if (choice == 4) {
            std::string keyword;
            if (!readLine("请输入书名关键词：", keyword)) { running = false; break; }
            if (keyword.empty()) std::cout << "关键词不能为空。\n";
            else books.searchByTitle(keyword);
        } else if (choice == 5) {
            int id;
            if (!readInt("请输入要修改的编号：", id)) { running = false; break; }
            std::string title;
            if (!readLine("请输入新书名：", title)) { running = false; break; }
            if (title.empty()) std::cout << "修改失败：书名不能为空。\n";
            else if (books.modify(id, title)) std::cout << "修改成功。\n";
            else std::cout << "修改失败：未找到该编号。\n";
        } else if (choice == 6) {
            int id;
            if (!readInt("请输入要删除的编号：", id)) { running = false; break; }
            if (books.remove(id)) std::cout << "删除成功。\n";
            else std::cout << "删除失败：未找到该编号。\n";
        } else if (choice == 7) {
            running = false;
        } else if (choice == 8) {
            books.sortById();
            std::cout << "已按编号升序排列。\n";
            books.showAll();
        } else if (choice == 9) {
            books.showStatistics();
        } else if (choice == 10) {
            books.recommendRandom();
        } else {
            std::cout << "无效选项，请重新输入。\n";
        }
    }

    if (books.save(dataFile)) std::cout << "数据已保存。\n";
    else std::cout << "保存失败：请检查数据文件所在目录是否存在及是否可写。\n";
    return 0;
}
