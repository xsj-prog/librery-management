#include "audiobook.h"

// 有声书继承图书的册数管理，仅额外保存播放时长。
#include <sstream>

AudioBook::AudioBook() : Book(), durationMinutes_(0) {}

// 有声书沿用图书作者字段记录朗读者，并限制时长为非负数。
AudioBook::AudioBook(int id, const std::string& title, const std::string& narrator,
                     int durationMinutes, int totalCopies, int availableCopies)
    : Book(id, title, narrator, totalCopies, availableCopies),
      durationMinutes_(durationMinutes < 0 ? 0 : durationMinutes) {}

int AudioBook::getDurationMinutes() const { return durationMinutes_; }
void AudioBook::setDurationMinutes(int durationMinutes) {
    // 时长无效时归零，保证对象状态合法。
    durationMinutes_ = durationMinutes < 0 ? 0 : durationMinutes;
}

std::string AudioBook::getType() const { return "AudioBook"; }
// 返回派生类副本，避免通过基类指针复制时丢失有声书字段。
std::unique_ptr<LibraryItem> AudioBook::clone() const {
    return std::make_unique<AudioBook>(*this); // 断点建议：检查克隆结果是否保留有声书类型和时长。
}
void AudioBook::display(std::ostream& os) const { os << toString(); }
void AudioBook::serialize(std::ostream& os) const {
    // 先写入图书共有字段，再追加有声书时长。
    Book::serialize(os);
    os << ' ' << durationMinutes_;
}
void AudioBook::input(std::istream& is) {
    // 先读取图书字段，再读取有声书专属字段。
    Book::input(is);
    int durationMinutes = 0;
    if (is >> durationMinutes) setDurationMinutes(durationMinutes); // 断点建议：检查音频时长读取和校验。
}
std::string AudioBook::toString() const {
    std::ostringstream os;
    os << "AudioBook[编号=" << getId() << ", title=" << getTitle()
       << ", narrator=" << getAuthor()
       << ", duration=" << durationMinutes_ << " min, copies=" << getAvailableCopies()
       << '/' << getTotalCopies() << "]";
    return os.str();
}