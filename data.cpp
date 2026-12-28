#include "data.h"

// 内存数据实现：使用智能指针管理馆藏多态对象，使用 vector 保存用户。
#include <algorithm>

Data::Data() = default;

// 多态克隆：通过基类引用调用虚函数，保留传入对象的实际派生类型。
void Data::addItem(const LibraryItem& item) {
    // 编号大于零且不存在重复编号时，才克隆并保存。
    if (item.getId() > 0 && findItemById(item.getId()) == nullptr) { // 断点建议：检查馆藏编号唯一性。
        items_.push_back(item.clone()); // 断点建议：观察多态克隆并保存派生对象。
    }
}

void Data::addBook(const Book& book) {
    addItem(book);
}

bool Data::addUser(const User& user) {
    // 用户编号必须有效且唯一。
    if (user.getId() > 0 && findUserById(user.getId()) == nullptr) { // 断点建议：检查用户编号校验结果。
        users_.push_back(user.clone()); // 断点建议：观察新用户写入数据集合。
        return true;
    }
    return false;
}

bool Data::updateBook(int bookId, const Book& newBook) {
    // 禁止在用户仍借阅该书时更新，避免改变借阅中的馆藏信息。
    if (newBook.getId() != bookId) { // 断点建议：检查更新时编号是否匹配。
        return false;
    }
    Book* book = findBookById(bookId);
    if (book == nullptr) { // 断点建议：检查目标图书是否存在。
        return false;
    }

    for (const auto& user : users_) {
        if (user->hasBorrowed(bookId)) { // 断点建议：确认借阅中的图书不能更新。
            return false;
        }
    }

    *book = newBook; // 断点建议：观察图书信息实际更新。
    return true;
}

bool Data::updateUser(int userId, const User& newUser) {
    // 更新时保留原编号，只替换用户姓名。
    if (newUser.getId() != userId) { // 断点建议：检查用户更新编号是否匹配。
        return false;
    }
    for (auto& user : users_) {
        if (user->getId() == userId) {
            user->setName(newUser.getName()); // 断点建议：观察用户姓名更新。
            return true;
        }
    }
    return false;
}

bool Data::deleteBook(int bookId) {
    // 有用户借阅该书时不允许删除。
    for (const auto& user : users_) {
        if (user->hasBorrowed(bookId)) {
            return false;
        }
    }

    auto it = std::find_if(items_.begin(), items_.end(), [bookId](const auto& item) {
        return item->getId() == bookId && dynamic_cast<Book*>(item.get()) != nullptr;
    });
    if (it == items_.end()) {
        return false;
    }
    items_.erase(it); // 断点建议：观察图书馆藏从集合删除。
    return true;
}

bool Data::deleteUser(int userId) {
    // 仅允许删除存在且没有未归还借阅的用户。
    auto it = std::find_if(users_.begin(), users_.end(),
                           [userId](const std::unique_ptr<User>& user) {
                               return user->getId() == userId;
                           });
    if (it == users_.end() || (*it)->borrowCount() > 0) { // 断点建议：检查用户不存在或仍有借阅。
        return false;
    }
    users_.erase(it); // 断点建议：观察用户从集合删除。
    return true;
}

LibraryItem* Data::findItemById(int itemId) {
    // 查找失败返回 nullptr，调用方需检查结果后再使用。
    auto it = std::find_if(items_.begin(), items_.end(), [itemId](const auto& item) {
        return item->getId() == itemId;
    });
    return it == items_.end() ? nullptr : it->get();
}

const LibraryItem* Data::findItemById(int itemId) const {
    auto it = std::find_if(items_.begin(), items_.end(), [itemId](const auto& item) {
        return item->getId() == itemId;
    });
    return it == items_.end() ? nullptr : it->get();
}

Book* Data::findBookById(int bookId) {
    // 运行时类型识别：确认该多态馆藏对象属于 Book 或其派生类。
    return dynamic_cast<Book*>(findItemById(bookId));
}

const Book* Data::findBookById(int bookId) const {
    return dynamic_cast<const Book*>(findItemById(bookId));
}

User* Data::findUserById(int userId) {
    auto it = std::find_if(users_.begin(), users_.end(),
                           [userId](const std::unique_ptr<User>& user) {
                               return user->getId() == userId;
                           });
    return it == users_.end() ? nullptr : it->get();
}

const User* Data::findUserById(int userId) const {
    auto it = std::find_if(users_.begin(), users_.end(),
                           [userId](const std::unique_ptr<User>& user) {
                               return user->getId() == userId;
                           });
    return it == users_.end() ? nullptr : it->get();
}

const std::vector<std::unique_ptr<LibraryItem>>& Data::getItems() const {
    return items_;
}

const std::vector<std::unique_ptr<User>>& Data::getUsers() const { return users_; }
