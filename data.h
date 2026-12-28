#ifndef DATA_H
#define DATA_H

/**
 * @brief 内存数据访问层。
 *
 * Data 统一保存馆藏和用户，提供新增、查询、更新和删除等操作；
 * 对馆藏使用唯一多态对象管理，对用户使用编号索引管理。
 */
#include <memory>
#include <string>
#include <vector>

#include "book.h"
#include "user.h"

class Data {
public:
    /// 创建空的数据容器。
    Data();

    /// 新增馆藏、图书或用户；编号无效或重复时不插入。
    void addItem(const LibraryItem& item);
    void addBook(const Book& book);
    /// 添加编号有效且未重复的用户；添加成功返回 true。
    bool addUser(const User& user);

    /// 更新已有图书或用户；不满足更新条件时返回 false。
    bool updateBook(int bookId, const Book& newBook);
    bool updateUser(int userId, const User& newUser);

    /// 删除指定图书或用户；存在未归还借阅时不允许删除。
    bool deleteBook(int bookId);
    bool deleteUser(int userId);

    /// 按编号查找馆藏、图书或用户；未找到时返回 nullptr。
    LibraryItem* findItemById(int itemId);
    const LibraryItem* findItemById(int itemId) const;
    Book* findBookById(int bookId);
    const Book* findBookById(int bookId) const;
    User* findUserById(int userId);
    const User* findUserById(int userId) const;

    /// 以只读方式返回所有馆藏和用户。
    const std::vector<std::unique_ptr<LibraryItem>>& getItems() const;
    const std::vector<std::unique_ptr<User>>& getUsers() const;

private:
    // 基类智能指针容纳不同派生馆藏，调用虚函数时按实际类型动态分派。
    std::vector<std::unique_ptr<LibraryItem>> items_; ///< 多态馆藏对象集合。
    std::vector<std::unique_ptr<User>> users_;        ///< 多态用户集合。
};

#endif // DATA_H
