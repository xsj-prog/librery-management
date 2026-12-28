#include "magazine.h"

// 期刊类实现：与图书相同地管理复制、借还和文本序列化。
#include <iomanip>
#include <sstream>

Magazine::Magazine() : LibraryItem(0, ""), issue_(""), totalCopies_(0), availableCopies_(0) {}

// 只给出总册数时，默认所有册数都可借。
Magazine::Magazine(int id, const std::string& name, const std::string& issue, int totalCopies)
    : Magazine(id, name, issue, totalCopies, totalCopies) {}

Magazine::Magazine(int id, const std::string& name, const std::string& issue,
                   int totalCopies, int availableCopies)
    : LibraryItem(id, name), issue_(issue), totalCopies_(totalCopies), availableCopies_(0) {
    setTotalCopies(totalCopies);
    setAvailableCopies(availableCopies);
}

std::string Magazine::getIssue() const { return issue_; }
int Magazine::getTotalCopies() const { return totalCopies_; }
int Magazine::getAvailableCopies() const { return availableCopies_; }

void Magazine::setIssue(const std::string& issue) { issue_ = issue; }
void Magazine::setTotalCopies(int totalCopies) {
    // 保证册数不为负数，并同步约束当前可借数量。
    totalCopies_ = totalCopies < 0 ? 0 : totalCopies;
    if (availableCopies_ > totalCopies_) availableCopies_ = totalCopies_;
}
void Magazine::setAvailableCopies(int availableCopies) {
    if (availableCopies < 0) availableCopies = 0;
    if (availableCopies > totalCopies_) availableCopies = totalCopies_;
    availableCopies_ = availableCopies;
}

bool Magazine::borrowCopy() {
    // 无库存时拒绝借阅，避免可借数量变成负数。
    if (availableCopies_ <= 0) return false; // 断点建议：检查期刊无库存时的拒借分支。
    --availableCopies_; // 断点建议：观察借出后可借期刊数递减。
    return true;
}

void Magazine::returnCopy() {
    // 归还数量不能超过总册数。
    if (availableCopies_ < totalCopies_) ++availableCopies_; // 断点建议：检查归还后的库存上限。
}

std::string Magazine::getType() const { return "Magazine"; }
std::unique_ptr<LibraryItem> Magazine::clone() const {
    return std::make_unique<Magazine>(*this); // 断点建议：检查克隆是否保留期刊类型。
}
void Magazine::display(std::ostream& os) const { os << toString(); }
void Magazine::serialize(std::ostream& os) const {
    // 期刊名称和期号使用引号封装，支持字段中包含空格。
    os << getId() << ' ' << std::quoted(getName()) << ' ' << std::quoted(issue_) << ' '
       << totalCopies_ << ' ' << availableCopies_;
}
void Magazine::input(std::istream& is) {
    // 只有所有字段读取成功后才更新对象。
    int id = 0;
    std::string name;
    std::string issue;
    int totalCopies = 0;
    int availableCopies = 0;
    if (is >> id >> std::quoted(name) >> std::quoted(issue) >> totalCopies >> availableCopies) { // 断点建议：检查期刊字段是否完整读取。
        setId(id);
        setName(name);
        issue_ = issue;
        setTotalCopies(totalCopies);
        setAvailableCopies(availableCopies);
    }
}
std::string Magazine::toString() const {
    std::ostringstream oss;
    oss << "Magazine[编号=" << getId() << ", name=" << getName() << ", issue=" << issue_
        << ", totalCopies=" << totalCopies_ << ", availableCopies=" << availableCopies_ << "]";
    return oss.str();
}

