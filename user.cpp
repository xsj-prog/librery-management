#include "user.h"

// 用户类维护借阅编号集合，归还时通过查找删除对应编号。
#include <algorithm>
#include <iomanip>
#include <istream>
#include <ostream>
#include <utility>

User::User() : id_(0), name_("") {}

// 新用户初始没有借阅记录。
User::User(int id, const std::string& name) : id_(id), name_(name) {}

int User::getId() const { return id_; }
std::string User::getName() const { return name_; }
const std::vector<int>& User::getBorrowedBookIds() const { return borrowedBookIds_; }

void User::setId(int id) { id_ = id; }
void User::setName(const std::string& name) { name_ = name; }

bool User::borrowBook(int bookId) {
    // 实际库存和用户是否存在由 Library 业务层负责校验。
    borrowedBookIds_.push_back(bookId); // 断点建议：观察馆藏编号加入用户借阅列表。
    return true;
}

bool User::returnBook(int bookId) {
    // 只移除一条匹配记录；未找到时保持列表不变。
    auto it = std::find(borrowedBookIds_.begin(), borrowedBookIds_.end(), bookId);
    if (it == borrowedBookIds_.end()) { // 断点建议：检查用户是否存在对应借阅记录。
        return false;
    }
    borrowedBookIds_.erase(it); // 断点建议：观察归还后借阅编号被移除。
    return true;
}

bool User::hasBorrowed(int bookId) const {
    // 在当前借阅编号列表中查找指定馆藏。
    return std::find(borrowedBookIds_.begin(), borrowedBookIds_.end(), bookId) != borrowedBookIds_.end();
}

int User::borrowCount() const {
    return static_cast<int>(borrowedBookIds_.size());
}

std::string User::getCategory() const { return "Unknown"; }
std::string User::getIdentityNumber() const { return ""; }
std::unique_ptr<User> User::clone() const { return std::make_unique<User>(*this); }

bool User::serialize(std::ostream& os) const {
    os << id_ << ' ' << std::quoted(name_) << ' ' << borrowedBookIds_.size();
    for (const int itemId : borrowedBookIds_) {
        os << ' ' << itemId;
    }
    return static_cast<bool>(os);
}

bool User::deserialize(std::istream& is) {
    int id = 0;
    std::string name;
    std::size_t borrowedCount = 0;
    if (!(is >> id >> std::quoted(name) >> borrowedCount) ||
        id <= 0 || borrowedCount > 1000000) {
        return false;
    }

    std::vector<int> borrowedItemIds;
    borrowedItemIds.reserve(borrowedCount);
    for (std::size_t i = 0; i < borrowedCount; ++i) {
        int itemId = 0;
        if (!(is >> itemId) || itemId <= 0) {
            return false;
        }
        borrowedItemIds.push_back(itemId);
    }

    id_ = id;
    name_ = std::move(name);
    borrowedBookIds_ = std::move(borrowedItemIds);
    return true;
}
