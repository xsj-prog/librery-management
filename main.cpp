#include "library.h"
#include "audiobook.h"
#include "ebook.h"
#include "reference_book.h"
#include "student.h"
#include "teacher.h"
#include "stranger.h"

// 程序入口：负责界面交互、数据初始化和功能调度。
#include <clocale>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <limits>
#include <memory>
#include <sstream>

#ifdef _WIN32
#include <windows.h>
#endif

namespace {
// 安全读取整数；输入失败时清理流状态并提示用户重新输入。
bool readInteger(const char* prompt, int& value) {
    std::cout << prompt;
    if (std::cin >> value) { // 断点建议：检查菜单选项或编号是否成功读入。
        return true;
    }
    if (std::cin.eof()) {
        return false;
    }

    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::cout << "输入无效，请输入整数。\n";
    return false;
}

bool readNonNegativeInteger(const char* prompt, int& value) {
    while (true) {
        if (!readInteger(prompt, value)) {
            if (std::cin.eof()) return false;
            continue;
        }
        if (value >= 0) return true;
        std::cout << "数量不能为负数，请重新输入。\n";
    }
}

// 让用户从 UTF-8 文本文件导入正文，或直接输入多行文本（单独输入 . 结束）。
bool readBookText(std::string& textContent) {
    int inputMode = 0;
    if (!readInteger("正文录入方式（1. 从txt文件导入 2. 直接输入多行文本）：", inputMode)) {
        return false;
    }

    if (inputMode == 1) {
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::string path;
        std::cout << "请输入UTF-8文本文件路径：";
        if (!std::getline(std::cin, path)) {
            return false;
        }
        if (path.empty()) {
            std::cout << "文件路径不能为空。\n";
            return false;
        }

        std::ifstream input(path, std::ios::binary);
        if (!input) {
            std::cout << "无法打开正文文件：" << path << '\n';
            return false;
        }
        std::ostringstream content;
        content << input.rdbuf();
        if (input.bad()) {
            std::cout << "读取正文文件失败：" << path << '\n';
            return false;
        }
        textContent = content.str();
    } else if (inputMode == 2) {
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "请输入正文；每行输入完成后回车，单独输入 . 结束：\n";
        std::string line;
        bool firstLine = true;
        while (std::getline(std::cin, line)) {
            if (line == ".") {
                break;
            }
            if (!firstLine) {
                textContent.push_back('\n');
            }
            textContent += line;
            firstLine = false;
        }
        if (std::cin.eof()) {
            return false;
        }
    } else {
        std::cout << "正文录入方式无效，请输入 1 或 2。\n";
        return false;
    }

    if (textContent.empty()) {
        std::cout << "正文不能为空。\n";
        return false;
    }
    return true;
}
} // namespace

int main() {
#ifdef _WIN32
    // 设置控制台为 UTF-8，避免中文菜单和提示出现乱码。
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    setlocale(LC_ALL, ".UTF-8");
#endif

    Library library;
    const std::string dataFile = "library_data.txt";
    std::string persistenceError;
    std::error_code fileSystemError;
    const bool savedDataExists = std::filesystem::exists(dataFile, fileSystemError);
    if (fileSystemError) {
        std::cerr << "检查数据文件失败：" << fileSystemError.message() << '\n';
        return 1;
    }

    if (savedDataExists) {
        if (!library.loadFromFile(dataFile, &persistenceError)) {
            std::cerr << "加载数据失败：" << persistenceError << '\n';
            return 1;
        }
        std::cout << "已从 " << dataFile << " 加载保存的数据。\n";
    } else {
        // 首次运行时初始化图书馆示例数据，不同馆藏体现继承与多态。
        Book book1(1, "C++ Primer", "Stanley Lippman", 3, 3);
        Book book2(2, "Effective C++", "Scott Meyers", 2, 2);
        Book book3(7, "The C++ Programming Language", "Bjarne Stroustrup", 2, 2);
        Magazine magazine(3, "C++ Journal", "2026-12", 5, 5);
        EBook ebook(4, "Modern C++", "Nicolai Josuttis", "EPUB", 8);
        AudioBook audiobook(5, "Clean Code", "Bob Martin", 600, 2, 2);
        ReferenceBook referenceBook(6, "C++ Standard Library", "ISO Committee", "C++ reference", 1);

        library.addBook(book1);
        library.addBook(book2);
        library.addBook(book3);
        library.addItem(magazine);
        library.addItem(ebook);
        library.addItem(audiobook);
        library.addItem(referenceBook);
        if (!library.saveToFile(dataFile, &persistenceError)) {
            std::cerr << "初始化数据保存失败：" << persistenceError << '\n';
        }
    }

    int choice = 0;

    while (true) {
        // 菜单循环：每轮读取用户选择并通过 switch 分派功能。
        std::cout << "\n===== 图书馆管理系统 =====\n";
        std::cout << "1. 显示所有馆藏\n";
        std::cout << "2. 查看用户及借阅状态\n";
        std::cout << "3. 借阅馆藏\n";
        std::cout << "4. 归还馆藏\n";
        std::cout << "5. 查看借阅记录\n";
        std::cout << "6. 添加新书\n";
        std::cout << "7. 关键词查询图书\n";
        std::cout << "8. 按用户名查询借阅记录（含已归还）\n";
        std::cout << "9. 查看图书正文\n";
        std::cout << "10. 登记用户\n";
        std::cout << "11. 退出\n";
        if (!readInteger("请选择功能：", choice)) { // 断点建议：观察无效输入和 EOF 处理。
            if (std::cin.eof()) {
                std::cout << "\n未检测到输入，程序退出。\n";
                break;
            }
            continue;
        }

        if (choice == 11) { // 断点建议：检查退出条件是否按预期触发。
            if (!library.saveToFile(dataFile, &persistenceError)) {
                std::cerr << "退出前保存失败：" << persistenceError << '\n';
            }
            std::cout << "程序已退出。\n";
            break;
        }

        switch (choice) { // 断点建议：观察菜单选择进入的功能分支。
            case 1:
                // 展示全部类型的馆藏。
                library.displayItems();
                break;
            case 2:
                // 展示已登记用户。
                library.displayUsers();
                break;
            case 3: {
                int categoryChoice = 0;
                if (!readInteger("请选择身份（1.学生 2.老师）：", categoryChoice)) {
                    if (std::cin.eof()) return 0;
                    break;
                }
                if (categoryChoice != 1 && categoryChoice != 2) {
                    std::cout << "陌生人或无效身份不能借阅。\n";
                    break;
                }
                const std::string category = categoryChoice == 1 ? "Student" : "Teacher";
                const char* numberPrompt =
                    categoryChoice == 1 ? "请输入已登记的学号：" : "请输入已登记的工号：";
                int identityNumber = 0;
                int itemId = 0;
                if (!readInteger(numberPrompt, identityNumber)) {
                    if (std::cin.eof()) return 0;
                    break;
                }
                if (!library.isIdentityRegistered(category, identityNumber)) {
                    std::cout << "身份校验失败：学号/工号未登记或类别不匹配，不能继续借阅。\n";
                    break;
                }
                if (!readInteger("请输入馆藏编号：", itemId)) {
                    if (std::cin.eof()) return 0;
                    break;
                }
                if (library.borrowItemByIdentity(category, identityNumber, itemId)) {
                    std::cout << "身份校验通过，借阅成功。\n";
                    if (!library.saveToFile(dataFile, &persistenceError)) {
                        std::cerr << "借阅状态保存失败：" << persistenceError << '\n';
                    }
                } else {
                    std::cout << "借阅失败：学号/工号未登记或不匹配，或馆藏不可借。\n";
                }
                break;
            }
            case 4: {
                // 归还时由业务层确认用户确实借阅过该馆藏。
                int userId = 0;
                int itemId = 0;
                if (!readInteger("请输入用户编号：", userId) ||
                    !readInteger("请输入馆藏编号：", itemId)) {
                    if (std::cin.eof()) return 0;
                    break;
                }
                if (library.returnItem(userId, itemId)) {
                    std::cout << "归还成功\n";
                    if (!library.saveToFile(dataFile, &persistenceError)) {
                        std::cerr << "归还状态保存失败：" << persistenceError << '\n';
                    }
                } else {
                    std::cout << "归还失败\n";
                }
                break;
            }
            case 5:
                // 查看当前及历史借阅记录。
                library.displayBorrowRecords();
                break;
            case 6: {
                int bookId = 0;
                if (!readInteger("请输入图书编号：", bookId)) {
                    if (std::cin.eof()) return 0;
                    break;
                }
                if (bookId <= 0) {
                    std::cout << "图书编号必须大于 0。\n";
                    break;
                }

                std::cout << "请选择图书类型：\n"
                          << "1. 普通图书\n"
                          << "2. 电子书\n"
                          << "3. 有声书\n"
                          << "4. 参考书\n";
                int bookType = 0;
                if (!readInteger("请输入类型编号：", bookType)) {
                    if (std::cin.eof()) return 0;
                    break;
                }
                if (bookType < 1 || bookType > 4) {
                    std::cout << "图书类型无效，请选择 1 到 4。\n";
                    break;
                }

                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                std::string title;
                std::string author;
                std::string publisher;
                std::string ebookFormat;
                std::string referenceSubject;
                int audioDuration = 0;
                std::cout << "请输入书名：";
                if (!std::getline(std::cin, title)) {
                    if (std::cin.eof()) return 0;
                    break;
                }
                std::cout << (bookType == 3 ? "请输入朗读者：" : "请输入作者：");
                if (!std::getline(std::cin, author)) {
                    if (std::cin.eof()) return 0;
                    break;
                }
                std::cout << "请输入出版社：";
                if (!std::getline(std::cin, publisher)) {
                    if (std::cin.eof()) return 0;
                    break;
                }
                if (title.empty() || author.empty() || publisher.empty()) {
                    std::cout << "书名、作者（或朗读者）和出版社不能为空。\n";
                    break;
                }

                if (bookType == 2) {
                    std::cout << "请输入电子书格式（例如 EPUB 或 PDF）：";
                    if (!std::getline(std::cin, ebookFormat)) {
                        if (std::cin.eof()) return 0;
                        break;
                    }
                    if (ebookFormat.empty()) {
                        std::cout << "电子书格式不能为空。\n";
                        break;
                    }
                } else if (bookType == 3) {
                    if (!readNonNegativeInteger("请输入音频时长（分钟）：", audioDuration)) {
                        if (std::cin.eof()) return 0;
                        break;
                    }
                } else if (bookType == 4) {
                    std::cout << "请输入参考书主题：";
                    if (!std::getline(std::cin, referenceSubject)) {
                        if (std::cin.eof()) return 0;
                        break;
                    }
                    if (referenceSubject.empty()) {
                        std::cout << "参考书主题不能为空。\n";
                        break;
                    }
                }

                int totalCopies = 0;
                int availableCopies = 0;
                if (!readNonNegativeInteger("请输入总数量：", totalCopies) ||
                    !readNonNegativeInteger("请输入可借数量：", availableCopies)) {
                    if (std::cin.eof()) return 0;
                    break;
                }
                if (availableCopies > totalCopies) {
                    std::cout << "可借数量不能大于总数量。\n";
                    break;
                }

                std::string textContent;
                if (!readBookText(textContent)) {
                    if (std::cin.eof()) return 0;
                    break;
                }

                std::unique_ptr<Book> book;
                switch (bookType) {
                    case 1:
                        book = std::make_unique<Book>(
                            bookId, title, author, totalCopies, availableCopies);
                        break;
                    case 2:
                        book = std::make_unique<EBook>(
                            bookId, title, author, ebookFormat, totalCopies);
                        book->setAvailableCopies(availableCopies);
                        break;
                    case 3:
                        book = std::make_unique<AudioBook>(
                            bookId, title, author, audioDuration, totalCopies, availableCopies);
                        break;
                    case 4:
                        book = std::make_unique<ReferenceBook>(
                            bookId, title, author, referenceSubject, totalCopies);
                        book->setAvailableCopies(availableCopies);
                        break;
                }
                book->setPublisher(publisher);
                book->setTextContent(textContent);
                if (!library.addBook(*book)) {
                    std::cout << "该书已存在，不能重复添加\n";
                    break;
                }
                std::cout << "添加成功。\n";
                if (!library.saveToFile(dataFile, &persistenceError)) {
                    std::cerr << "新书保存失败：" << persistenceError << '\n';
                }
                break;
            }
            case 7: {
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                std::string keyword;
                std::cout << "请输入书名、作者或出版社关键词：";
                if (!std::getline(std::cin, keyword)) {
                    if (std::cin.eof()) return 0;
                    break;
                }
                if (keyword.empty()) {
                    std::cout << "关键词不能为空。\n";
                    break;
                }
                library.searchBooks(keyword);
                break;
            }
            case 8: {
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                std::string usernameKeyword;
                std::cout << "请输入用户名关键词：";
                if (!std::getline(std::cin, usernameKeyword)) {
                    if (std::cin.eof()) return 0;
                    break;
                }
                if (usernameKeyword.empty()) {
                    std::cout << "用户名关键词不能为空。\n";
                    break;
                }
                library.searchBorrowStatusByUsername(usernameKeyword);
                break;
            }
            case 9: {
                int bookId = 0;
                if (!readInteger("请输入要查看正文的图书编号：", bookId)) {
                    if (std::cin.eof()) return 0;
                    break;
                }
                library.displayBookText(bookId);
                break;
            }
            case 10: {
                int categoryChoice = 0;
                if (!readInteger("请选择用户类别（1.学生 2.老师 3.陌生人）：", categoryChoice)) {
                    if (std::cin.eof()) return 0;
                    break;
                }
                if (categoryChoice < 1 || categoryChoice > 3) {
                    std::cout << "用户类别无效，请选择 1 到 3。\n";
                    break;
                }

                int identityNumber = 0;
                const char* numberPrompt = categoryChoice == 1 ? "请输入学号："
                                           : categoryChoice == 2 ? "请输入工号："
                                                                 : "请输入用户编号：";
                if (!readInteger(numberPrompt, identityNumber)) {
                    if (std::cin.eof()) return 0;
                    break;
                }
                if (identityNumber <= 0) {
                    std::cout << "编号必须大于 0。\n";
                    break;
                }
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                std::string userName;
                std::cout << "请输入姓名：";
                if (!std::getline(std::cin, userName)) {
                    if (std::cin.eof()) return 0;
                    break;
                }
                if (userName.empty()) {
                    std::cout << "姓名不能为空。\n";
                    break;
                }

                std::unique_ptr<User> user;
                if (categoryChoice == 1) {
                    user = std::make_unique<Student>(identityNumber, userName);
                } else if (categoryChoice == 2) {
                    user = std::make_unique<Teacher>(identityNumber, userName);
                } else {
                    user = std::make_unique<Stranger>(identityNumber, userName);
                }
                if (!library.addUser(*user)) {
                    std::cout << "登记失败：该编号已存在。\n";
                    break;
                }
                std::cout << "用户登记成功。\n";
                if (!library.saveToFile(dataFile, &persistenceError)) {
                    std::cerr << "用户数据保存失败：" << persistenceError << '\n';
                }
                break;
            }
            default:
                std::cout << "无效选择，请重新输入。\n";
                break;
        }
    }

    return 0;
}
