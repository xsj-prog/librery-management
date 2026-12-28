#include "book.h"

// 图书类实现：维护册数边界，并重写馆藏类型和序列化接口。
#include <iomanip>
#include <sstream>

Book::Book()
    : LibraryItem(0, ""), author_(""), publisher_(""), textContent_(""),
      totalCopies_(0), availableCopies_(0) {}

// 只有总册数时，默认所有册数均可借。
Book::Book(int id, const std::string& title, const std::string& author, int totalCopies)
    : Book(id, title, author, totalCopies, totalCopies) {}

Book::Book(int id, const std::string& title, const std::string& author,
           int totalCopies, int availableCopies)
        : LibraryItem(id, title), author_(author), publisher_(""), textContent_(""),
          totalCopies_(totalCopies), availableCopies_(availableCopies) {
        // 构造时进行数据校验，防止负数册数或可借数量超过总册数。
        if (totalCopies_ < 0) {
                totalCopies_ = 0;
        }
    if (availableCopies_ < 0) {
        availableCopies_ = 0;
    }
    if (availableCopies_ > totalCopies_) {
        availableCopies_ = totalCopies_;
    }
}

int Book::getId() const { return LibraryItem::getId(); }
std::string Book::getTitle() const { return getName(); }
std::string Book::getAuthor() const { return author_; }
std::string Book::getPublisher() const { return publisher_; }
std::string Book::getTextContent() const { return textContent_; }
int Book::getTotalCopies() const { return totalCopies_; }
int Book::getAvailableCopies() const { return availableCopies_; }

void Book::setId(int id) { LibraryItem::setId(id); }
void Book::setTitle(const std::string& title) { LibraryItem::setName(title); }
void Book::setAuthor(const std::string& author) { author_ = author; }
void Book::setPublisher(const std::string& publisher) { publisher_ = publisher; }
void Book::setTextContent(const std::string& textContent) { textContent_ = textContent; }
void Book::setTotalCopies(int totalCopies) {
    // 缩减总册数时同步限制可借册数。
    totalCopies_ = totalCopies < 0 ? 0 : totalCopies;
    if (availableCopies_ > totalCopies_) {
        availableCopies_ = totalCopies_;
    }
}
void Book::setAvailableCopies(int availableCopies) {
    if (availableCopies < 0) availableCopies = 0;
    if (availableCopies > totalCopies_) availableCopies = totalCopies_;
    availableCopies_ = availableCopies;
}

bool Book::borrowCopy() {
    // 有库存时减一；无库存时拒绝借阅。
    if (availableCopies_ <= 0) return false; // 断点建议：检查无库存时的借阅拒绝。
    --availableCopies_; // 断点建议：观察借出后可借册数递减。
    return true;
}

void Book::returnCopy() {
    // 避免归还操作令可借册数超过馆藏总数。
    if (availableCopies_ < totalCopies_) ++availableCopies_; // 断点建议：检查归还后的库存上限。
}

// 以下方法实现图书的类型标识、独立复制及流式读写。
std::string Book::getType() const { return "Book"; }
std::unique_ptr<LibraryItem> Book::clone() const {
    return std::make_unique<Book>(*this); // 断点建议：检查克隆出的图书对象及其字段。
}
void Book::display(std::ostream& os) const { os << toString(); }
void Book::serialize(std::ostream& os) const {
    // 使用 quoted 保护包含空格的书名和作者名。
    os << getId() << ' ' << std::quoted(getTitle()) << ' ' << std::quoted(author_) << ' '
       << totalCopies_ << ' ' << availableCopies_;
}
void Book::input(std::istream& is) {
    // 完整读取成功后才替换当前对象，避免部分输入覆盖已有数据。
    int id = 0;
    std::string title;
    std::string author;
    int totalCopies = 0;
    int availableCopies = 0;
    if (is >> id >> std::quoted(title) >> std::quoted(author) >> // 断点建议：检查输入字段是否完整有效。
            totalCopies >> availableCopies) {
        *this = Book(id, title, author, totalCopies, availableCopies);
    }
}
std::string Book::toString() const {
    // 生成适合控制台显示的图书摘要。
    std::ostringstream oss;
    oss << "Book[编号=" << getId() << ", title=" << getTitle() << ", author=" << author_
        << ", publisher=" << publisher_
        << ", totalCopies=" << totalCopies_ << ", availableCopies=" << availableCopies_ << "]";
    return oss.str();
}

