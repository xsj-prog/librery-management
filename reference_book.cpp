#include "reference_book.h"

// 工具书继承图书数据结构，但借还操作被策略性地禁用。
#include <iomanip>
#include <sstream>

ReferenceBook::ReferenceBook() : Book(), subject_("") {}

// 工具书拥有馆藏数量，但通过重写借阅接口限制外借。
ReferenceBook::ReferenceBook(int id, const std::string& title, const std::string& author,
                             const std::string& subject, int totalCopies)
    : Book(id, title, author, totalCopies, totalCopies), subject_(subject) {}

std::string ReferenceBook::getSubject() const { return subject_; }
void ReferenceBook::setSubject(const std::string& subject) { subject_ = subject; }

bool ReferenceBook::borrowCopy() { return false; } // 断点建议：确认工具书按规则拒绝外借。
void ReferenceBook::returnCopy() {}
std::string ReferenceBook::getType() const { return "ReferenceBook"; }
// 克隆派生类型以保留工具书主题字段。
std::unique_ptr<LibraryItem> ReferenceBook::clone() const {
    return std::make_unique<ReferenceBook>(*this); // 断点建议：检查克隆结果是否保留工具书主题。
}
void ReferenceBook::display(std::ostream& os) const { os << toString(); }
void ReferenceBook::serialize(std::ostream& os) const {
    // 先写入图书共有字段，再写入主题。
    Book::serialize(os);
    os << ' ' << std::quoted(subject_);
}
void ReferenceBook::input(std::istream& is) {
    // 先读取图书共有字段，成功后再读取主题。
    Book::input(is);
    if (is) is >> std::quoted(subject_);
}
std::string ReferenceBook::toString() const {
    std::ostringstream os;
    os << "ReferenceBook[编号=" << getId() << ", title=" << getTitle()
       << ", author=" << getAuthor()
       << ", subject=" << subject_ << ", copies=" << getTotalCopies()
       << ", lending=not allowed]";
    return os.str();
}