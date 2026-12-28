#include "ebook.h"

// 电子书继承 Book；licenses 被映射为总册数和可借授权数。
#include <iomanip>
#include <sstream>

EBook::EBook() : Book(), format_("PDF") {}

// 将电子书授权数量作为基类总册数和可借册数管理。
EBook::EBook(int id, const std::string& title, const std::string& author,
             const std::string& format, int licenses)
    : Book(id, title, author, licenses, licenses), format_(format) {}

std::string EBook::getFormat() const { return format_; }
void EBook::setFormat(const std::string& format) { format_ = format; }

std::string EBook::getType() const { return "EBook"; }
// 克隆实际派生类型，保留电子书格式等专属数据。
std::unique_ptr<LibraryItem> EBook::clone() const {
    return std::make_unique<EBook>(*this); // 断点建议：检查克隆结果是否保留电子书类型和格式。
}
void EBook::display(std::ostream& os) const { os << toString(); }
void EBook::serialize(std::ostream& os) const {
    // 先写入图书共有字段，再写入电子书格式。
    Book::serialize(os);
    os << ' ' << std::quoted(format_);
}
void EBook::input(std::istream& is) {
    // 读取图书字段成功后再读取格式字段。
    Book::input(is);
    if (is) is >> std::quoted(format_); // 断点建议：检查电子书格式是否读取成功。
}
std::string EBook::toString() const {
    // 生成包含格式和授权信息的电子书摘要。
    std::ostringstream os;
    os << "EBook[编号=" << getId() << ", title=" << getTitle() << ", author=" << getAuthor()
       << ", format=" << format_ << ", licenses=" << getTotalCopies()
       << ", available=" << getAvailableCopies() << "]";
    return os.str();
}