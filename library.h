#ifndef LIBRARY_H
#define LIBRARY_H

/**
 * @brief 图书馆业务逻辑层。
 *
 * Library 协调 Data、User 和 LibraryItem 完成借阅、归还、
 * 展示馆藏及记录借阅历史，体现了业务逻辑与数据存储的分层。
 */
#include <iostream>
#include <ctime>
#include <memory>
#include <string>
#include <type_traits>
#include <vector>

#include "book.h"
#include "data.h"
#include "magazine.h"
#include "user.h"

// 模板函数：普通对象集合元素直接引用。
template <typename T>
const T& collectionItem(const T& item) {
    return item;
}

// 模板函数：智能指针集合元素解引用后返回底层对象。
template <typename T>
const T& collectionItem(const std::unique_ptr<T>& item) {
    return *item;
}

// 模板函数：将单个集合元素写入输出流。
template <typename T>
void writeCollectionItem(const T& item, std::ostream& os) {
    os << item;
}

inline void writeCollectionItem(const LibraryItem& item, std::ostream& os) {
    item.display(os);
}

// 模板函数：遍历并逐行输出对象或智能指针集合。
template <typename T>
void printCollection(const std::vector<T>& items, std::ostream& os = std::cout) {
    for (const auto& item : items) {
        writeCollectionItem(collectionItem(item), os);
        os << '\n';
    }
}

class Library {
public:
    /// 创建图书馆业务对象及空借阅记录。
    Library();

    /// 添加图书、期刊或用户；addItem 支持任意 LibraryItem 派生类型。
    bool addBook(const Book& book);
    void addMagazine(const Magazine& magazine);
    /// 添加用户；编号无效或已存在时返回 false。
    bool addUser(const User& user);
    /// 借出或归还馆藏；操作成功返回 true。
    bool borrowBook(int userId, int bookId);
    bool returnBook(int userId, int bookId);
    bool borrowItem(int userId, int itemId);
    /// 根据已登记的学生学号或教师工号验证身份后借阅。
    bool isIdentityRegistered(const std::string& category, int identityNumber) const;
    bool borrowItemByIdentity(const std::string& category, int identityNumber, int itemId);
    bool returnItem(int userId, int itemId);
    /// 保存或加载馆藏、读者、当前借阅清单及历史记录；失败时通过 error 返回原因。
    bool saveToFile(const std::string& path, std::string* error = nullptr) const;
    bool loadFromFile(const std::string& path, std::string* error = nullptr);

    /// 显示图书、全部馆藏、用户和借阅历史。
    void displayBooks() const;
    void displayItems() const;
    /// 根据图书编号显示已保存的正文内容。
    void displayBookText(int bookId) const;
    void displayUsers() const;
    void displayBorrowRecords() const;
    /// 按书名、作者或出版社关键词搜索图书（包含 Book 派生类型）。
    void searchBooks(const std::string& keyword) const;
    /// 按用户名部分关键词搜索读者，并显示该读者的借阅历史和当前状态。
    void searchBorrowStatusByUsername(const std::string& keyword) const;

    // 模板函数：添加任意 LibraryItem 派生对象。
    template <typename T>
    void addItem(const T& item) {
        static_assert(std::is_base_of<LibraryItem, T>::value,
                      "T must derive from LibraryItem");
        data_.addItem(item); // 断点建议：观察模板接口将不同派生馆藏交给数据层。
    }

private:
    struct BorrowRecord {
        int userId;                ///< 借阅用户编号。
        std::string userName;      ///< 借阅时记录的用户姓名。
        int itemId;                ///< 馆藏编号。
        std::string itemType;      ///< 馆藏类型名称。
        std::string itemName;      ///< 借阅时记录的馆藏名称。
        std::time_t borrowedAt;    ///< 借出时间。
        std::time_t returnedAt;    ///< 归还时间；未归还时为 0。
        bool returned;             ///< 是否已归还。
    };

    Data data_;                                ///< 馆藏和用户数据。
    std::vector<BorrowRecord> borrowRecords_; ///< 借阅历史记录。

    void displayBorrowRecord(const BorrowRecord& record) const;
};

#endif // LIBRARY_H
