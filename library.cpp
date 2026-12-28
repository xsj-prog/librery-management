#include "library.h"

// 图书馆业务实现；使用 Data 完成数据查询，并维护借阅记录。
#include <algorithm>
#include <cctype>
#include <ctime>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <sstream>
#include <utility>

#include "audiobook.h"
#include "ebook.h"
#include "reference_book.h"
#include "student.h"
#include "teacher.h"
#include "stranger.h"

#if defined(LIBRARY_ENABLE_BORROW_BREAKPOINT)
#ifdef _WIN32
#include <windows.h>
#else
#include <csignal>
#endif
#endif

namespace {
// 统一借阅期限为 30 天，借阅记录和逾期计算共用此值。
constexpr std::time_t kLoanPeriodSeconds = 30 * 24 * 60 * 60;

// 将时间戳格式化为本地时间；转换失败时返回提示文字。
std::string formatTimestamp(std::time_t timestamp) {
    const std::tm* localTime = std::localtime(&timestamp);
    if (localTime == nullptr) { // 断点建议：检查时间转换失败的异常分支。
        return "时间不可用";
    }

    std::ostringstream formatted;
    formatted << std::put_time(localTime, "%Y-%m-%d %H:%M:%S");
    return formatted.str();
}

// 将关键词和待搜索文本转为小写，便于进行不区分大小写的匹配。
std::string normalizeKeyword(std::string text) {
    std::transform(text.begin(), text.end(), text.begin(), [](unsigned char character) {
        return static_cast<char>(std::tolower(character));
    });
    return text;
}

// 根据借出时间和结束时间计算逾期时长；未超过 30 天时返回“未逾期”。
std::string formatOverdueDuration(std::time_t borrowedAt, std::time_t endedAt) {
    const double overdueSeconds =
        std::difftime(endedAt, borrowedAt) - static_cast<double>(kLoanPeriodSeconds);
    if (overdueSeconds <= 0) {
        return "未逾期";
    }

    const auto overdueMinutes = static_cast<long long>(overdueSeconds / 60);
    if (overdueMinutes == 0) {
        return "不足1分钟";
    }
    const auto days = overdueMinutes / (24 * 60);
    const auto hours = (overdueMinutes % (24 * 60)) / 60;
    const auto minutes = overdueMinutes % 60;
    std::ostringstream formatted;
    formatted << days << "天" << hours << "小时" << minutes << "分钟";
    return formatted.str();
}

// 读取存档中的记录数量，并限制最大值以拒绝异常数据。
bool readRecordCount(std::istream& is, std::size_t& count) {
    return static_cast<bool>(is >> count) && count <= 1000000;
}
} // namespace

Library::Library() = default;

// 添加普通图书；图书编号必须为正数且不能与任何已有馆藏重复。
bool Library::addBook(const Book& book) {
    if (book.getId() <= 0 || data_.findItemById(book.getId()) != nullptr) {
        return false;
    }
    data_.addBook(book);
    return true;
}

// 添加期刊馆藏，复用模板接口克隆并保存其多态对象。
void Library::addMagazine(const Magazine& magazine) {
    addItem(magazine);
}

// 添加读者；由 Data 检查读者编号是否合法且唯一。
bool Library::addUser(const User& user) {
    if (user.getId() <= 0 ||
        (user.getCategory() != "Student" && user.getCategory() != "Teacher" &&
         user.getCategory() != "Stranger")) {
        return false;
    }
    return data_.addUser(user);
}

// 图书专用借阅接口：先确认编号对应图书，再调用通用借阅流程。
bool Library::borrowBook(int userId, int bookId) {
    // 兼容仅针对图书调用的接口，确认类型后复用通用借阅逻辑。
    if (data_.findBookById(bookId) == nullptr) { // 断点建议：检查编号是否对应图书。
        return false;
    }
    return borrowItem(userId, bookId);
}

// 图书专用归还接口：非图书馆藏不能通过此接口归还。
bool Library::returnBook(int userId, int bookId) {
    // 先检查目标为图书，再复用通用归还处理。
    if (data_.findBookById(bookId) == nullptr) { // 断点建议：检查归还目标是否为图书。
        return false;
    }
    return returnItem(userId, bookId);
}

// 借阅已登记读者的馆藏：检查用户和馆藏、扣减库存、记录用户借阅及历史。
bool Library::borrowItem(int userId, int itemId) {
#if defined(LIBRARY_ENABLE_BORROW_BREAKPOINT)
#ifdef _WIN32
    // 仅调试器已连接时暂停，普通运行不会因断点而中止。
    if (IsDebuggerPresent()) {
        DebugBreak();
    }
#else
    std::raise(SIGTRAP);
#endif
#endif
    // 先检查用户和馆藏是否存在，再分别检查馆藏容量及用户借阅状态。
    User* user = data_.findUserById(userId);
    LibraryItem* item = data_.findItemById(itemId);
    if (user == nullptr || item == nullptr ||
        (user->getCategory() != "Student" && user->getCategory() != "Teacher")) {
        // 断点建议：检查身份类别、用户或馆藏查找失败。
        return false;
    }
    // 多态调用：通过基类指针调用虚函数，由馆藏实际类型决定借阅规则。
    if (!item->borrowCopy()) { // 断点建议：观察多态借阅规则及库存不足情况。
        return false;
    }
    // 用户借阅失败时回退馆藏库存，保证借还操作保持一致性。
    if (!user->borrowBook(itemId)) { // 断点建议：检查用户记录失败时的库存回滚。
        item->returnCopy();
        return false;
    }
    borrowRecords_.push_back({userId, user->getName(), itemId, item->getType(), // 断点建议：核对新增借阅记录内容。
                              item->getName(), std::time(nullptr), 0, false});
    return true;
}

bool Library::isIdentityRegistered(const std::string& category, int identityNumber) const {
    if ((category != "Student" && category != "Teacher") || identityNumber <= 0) {
        return false;
    }
    for (const auto& user : data_.getUsers()) {
        if (user->getCategory() == category &&
            user->getIdentityNumber() == std::to_string(identityNumber)) {
            return true;
        }
    }
    return false;
}

bool Library::borrowItemByIdentity(const std::string& category, int identityNumber, int itemId) {
    if (!isIdentityRegistered(category, identityNumber)) {
        return false;
    }
    return borrowItem(identityNumber, itemId);
}

// 归还读者已借馆藏，恢复库存并为最近一条未归还记录写入归还时间。
bool Library::returnItem(int userId, int itemId) {
    // 核对用户确实借阅过该馆藏后再执行归还。
    User* user = data_.findUserById(userId);
    LibraryItem* item = data_.findItemById(itemId);
    if (user == nullptr || item == nullptr) { // 断点建议：检查归还时用户或馆藏是否存在。
        return false;
    }
    if (!user->hasBorrowed(itemId)) { // 断点建议：检查该用户是否借过此馆藏。
        return false;
    }
    if (!user->returnBook(itemId)) { // 断点建议：检查用户借阅记录移除结果。
        return false;
    }
    item->returnCopy(); // 断点建议：观察多态归还规则及库存恢复。

    // 倒序查找对应未归还记录，并补充归还时间。
    const auto record = std::find_if(borrowRecords_.rbegin(), borrowRecords_.rend(),
                                     [userId, itemId](const BorrowRecord& entry) {
                                         return entry.userId == userId && entry.itemId == itemId &&
                                                !entry.returned;
                                     });
    if (record != borrowRecords_.rend()) { // 断点建议：检查历史记录是否找到并更新。
        record->returned = true;
        record->returnedAt = std::time(nullptr);
    }
    return true;
}

// 将馆藏、读者借阅清单和完整借阅历史保存为带版本号的文本存档。
bool Library::saveToFile(const std::string& path, std::string* error) const {
    // 文件按版本头、馆藏、读者借阅清单和借阅历史的顺序保存。
    std::ofstream output(path, std::ios::trunc);
    if (!output) {
        if (error != nullptr) *error = "无法打开数据文件进行写入：" + path;
        return false;
    }

    // 每条馆藏先写类型，再调用多态序列化；图书额外保存出版社。
    output << "LIBRARY_DATA 4\n";
    output << data_.getItems().size() << '\n';
    for (const auto& item : data_.getItems()) {
        output << item->getType() << ' ' << *item;
        if (const auto* book = dynamic_cast<const Book*>(item.get())) {
            output << ' ' << std::quoted(book->getPublisher())
                   << ' ' << std::quoted(book->getTextContent());
        }
        output << '\n';
    }

    // 保存读者当前借阅清单，确保重启后借阅状态仍然有效。
    output << data_.getUsers().size() << '\n';
    for (const auto& user : data_.getUsers()) {
        output << user->getCategory() << ' ';
        if (!user->serialize(output)) {
            if (error != nullptr) *error = "写入用户数据失败。";
            return false;
        }
        output << '\n';
    }

    // 保存借阅时间、归还时间和状态，用于历史查询及逾期统计。
    output << borrowRecords_.size() << '\n';
    for (const auto& record : borrowRecords_) {
        output << record.userId << ' ' << std::quoted(record.userName) << ' '
               << record.itemId << ' ' << std::quoted(record.itemType) << ' '
               << std::quoted(record.itemName) << ' ' << record.borrowedAt << ' '
               << record.returnedAt << ' ' << (record.returned ? 1 : 0) << '\n';
    }
    output.flush();
    if (!output) {
        if (error != nullptr) *error = "写入数据文件失败：" + path;
        return false;
    }
    return true;
}

// 读取并校验整个存档；所有内容验证成功后才替换当前内存数据。
bool Library::loadFromFile(const std::string& path, std::string* error) {
    std::ifstream input(path);
    if (!input) {
        if (error != nullptr) *error = "无法打开数据文件：" + path;
        return false;
    }

    std::string magic;
    int version = 0;
    if (!(input >> magic >> version) || magic != "LIBRARY_DATA" ||
        (version < 1 || version > 4)) {
        if (error != nullptr) *error = "数据文件格式无效或版本不受支持。";
        return false;
    }

    // 使用临时容器解析，避免损坏的文件只加载一部分便覆盖当前数据。
    Data loadedData;
    std::size_t itemCount = 0;
    if (!readRecordCount(input, itemCount)) {
        if (error != nullptr) *error = "数据文件中的馆藏数量无效。";
        return false;
    }
    for (std::size_t i = 0; i < itemCount; ++i) {
        std::string type;
        if (!(input >> type)) {
            if (error != nullptr) *error = "读取馆藏类型失败。";
            return false;
        }

        // 先按类型标签创建派生对象，再通过虚输入接口恢复完整字段。
        std::unique_ptr<LibraryItem> item;
        if (type == "Book") {
            item = std::make_unique<Book>();
        } else if (type == "Magazine") {
            item = std::make_unique<Magazine>();
        } else if (type == "EBook") {
            item = std::make_unique<EBook>();
        } else if (type == "AudioBook") {
            item = std::make_unique<AudioBook>();
        } else if (type == "ReferenceBook") {
            item = std::make_unique<ReferenceBook>();
        } else {
            if (error != nullptr) *error = "数据文件包含未知馆藏类型：" + type;
            return false;
        }

        if (!(input >> *item) || item->getId() <= 0 ||
            loadedData.findItemById(item->getId()) != nullptr) {
            if (error != nullptr) *error = "馆藏数据损坏或编号重复。";
            return false;
        }
        if (version >= 2) {
            if (auto* book = dynamic_cast<Book*>(item.get())) {
                std::string publisher;
                if (!(input >> std::quoted(publisher))) {
                    if (error != nullptr) *error = "图书出版社数据缺失或损坏。";
                    return false;
                }
                book->setPublisher(publisher);
                if (version >= 3) {
                    std::string textContent;
                    if (!(input >> std::quoted(textContent))) {
                        if (error != nullptr) *error = "图书正文数据缺失或损坏。";
                        return false;
                    }
                    book->setTextContent(textContent);
                }
            }
        }
        loadedData.addItem(*item);
    }

    std::size_t userCount = 0;
    if (!readRecordCount(input, userCount)) {
        if (error != nullptr) *error = "数据文件中的用户数量无效。";
        return false;
    }
    for (std::size_t i = 0; i < userCount; ++i) {
        std::string category;
        if (version >= 4 && !(input >> category)) {
            if (error != nullptr) *error = "读取用户类别失败。";
            return false;
        }
        std::unique_ptr<User> user;
        if (category == "Student") {
            user = std::make_unique<Student>();
        } else if (category == "Teacher") {
            user = std::make_unique<Teacher>();
        } else if (category == "Stranger") {
            user = std::make_unique<Stranger>();
        } else if (category == "Unknown" && version >= 4) {
            user = std::make_unique<User>();
        } else if (version < 4) {
            user = std::make_unique<User>();
        } else {
            if (error != nullptr) *error = "数据文件包含未知用户类别：" + category;
            return false;
        }
        if (!user->deserialize(input) || !loadedData.addUser(*user)) {
            if (error != nullptr) *error = "用户数据损坏或编号重复。";
            return false;
        }
    }

    std::size_t recordCount = 0;
    if (!readRecordCount(input, recordCount)) {
        if (error != nullptr) *error = "数据文件中的借阅记录数量无效。";
        return false;
    }
    std::vector<BorrowRecord> loadedRecords;
    loadedRecords.reserve(recordCount);
    for (std::size_t i = 0; i < recordCount; ++i) {
        BorrowRecord record{};
        int returned = 0;
        if (!(input >> record.userId >> std::quoted(record.userName) >> record.itemId >>
              std::quoted(record.itemType) >> std::quoted(record.itemName) >>
              record.borrowedAt >> record.returnedAt >> returned) ||
            (returned != 0 && returned != 1)) {
            if (error != nullptr) *error = "借阅记录数据损坏。";
            return false;
        }
        record.returned = returned == 1;
        loadedRecords.push_back(std::move(record));
    }

    input >> std::ws;
    if (!input.eof()) {
        if (error != nullptr) *error = "数据文件包含无法识别的多余内容。";
        return false;
    }

    // 文件全部读取成功后一次性提交馆藏、读者和借阅历史。
    data_ = std::move(loadedData);
    borrowRecords_ = std::move(loadedRecords);
    return true;
}

// 只显示 Book 及其派生类馆藏，不显示期刊等其他类型。
void Library::displayBooks() const {
    // dynamic_cast 过滤出 Book 及其派生类馆藏。
    for (const auto& item : data_.getItems()) {
        if (const auto* book = dynamic_cast<const Book*>(item.get())) {
            book->display(std::cout);
            std::cout << '\n';
        }
    }
}

// 显示所有馆藏；通过多态 display 输出各类馆藏的专属信息。
void Library::displayItems() const {
    // 多态展示：基类接口统一处理馆藏，display 实际调用各派生类实现。
    printCollection(data_.getItems()); // 断点建议：观察馆藏通过虚函数多态展示。
}

// 显示所有读者，并列出其未归还馆藏及借阅、应还和逾期信息。
// 按编号查找图书并显示正文；没有图书或未保存正文时分别提示。
void Library::displayBookText(int bookId) const {
    const Book* book = data_.findBookById(bookId);
    if (book == nullptr) {
        std::cout << "未找到该图书。\n";
        return;
    }
    if (book->getTextContent().empty()) {
        std::cout << "该图书尚未保存正文。\n";
        return;
    }

    std::cout << "《" << book->getTitle() << "》正文：\n"
              << book->getTextContent() << '\n';
}

void Library::displayUsers() const {
    const auto& users = data_.getUsers();
    for (const auto& user : users) {
        std::cout << user->getCategory() << "[编号=" << user->getId()
                  << ", name=" << user->getName() << "]\n";
        bool hasActiveLoans = false;
        for (const auto& record : borrowRecords_) {
            if (record.userId == user->getId() && !record.returned) {
                displayBorrowRecord(record);
                hasActiveLoans = true;
            }
        }
        if (!hasActiveLoans) {
            std::cout << "  当前没有未归还的图书。\n";
        }
    }
}

// 显示全部借阅历史；空记录时给出明确提示。
void Library::displayBorrowRecords() const {
    // 无记录时直接提示，避免输出空列表。
    if (borrowRecords_.empty()) { // 断点建议：检查借阅记录为空时的处理。
        std::cout << "暂无借阅记录。\n";
        return;
    }

    for (const auto& record : borrowRecords_) {
        displayBorrowRecord(record);
    }
}

// 输出单条借阅记录，并按归还状态计算当前或最终逾期时长。
void Library::displayBorrowRecord(const BorrowRecord& record) const {
    const std::time_t endTime = record.returned ? record.returnedAt : std::time(nullptr);
    std::cout << "借阅人：" << record.userName << "（编号: " << record.userId << "）"
              << " | 馆藏：" << record.itemName << "（" << record.itemType
              << ", 编号: " << record.itemId << "）"
              << " | 借出时间：" << formatTimestamp(record.borrowedAt)
              << " | 应还时间：" << formatTimestamp(record.borrowedAt + kLoanPeriodSeconds)
              << " | 状态：";
    if (record.returned) {
        std::cout << "已归还，归还时间：" << formatTimestamp(record.returnedAt)
                  << " | 最终逾期时长："
                  << formatOverdueDuration(record.borrowedAt, endTime);
    } else {
        std::cout << "借阅中 | 当前逾期时长："
                  << formatOverdueDuration(record.borrowedAt, endTime);
    }
    std::cout << '\n';
}

// 搜索书名、作者或出版社包含关键词的图书，包含 Book 派生类型。
void Library::searchBooks(const std::string& keyword) const {
    const std::string normalizedKeyword = normalizeKeyword(keyword);
    bool found = false;
    for (const auto& item : data_.getItems()) {
        const auto* book = dynamic_cast<const Book*>(item.get());
        if (book == nullptr) {
            continue;
        }

        if (normalizeKeyword(book->getTitle()).find(normalizedKeyword) != std::string::npos ||
            normalizeKeyword(book->getAuthor()).find(normalizedKeyword) != std::string::npos ||
            normalizeKeyword(book->getPublisher()).find(normalizedKeyword) != std::string::npos) {
            book->display(std::cout);
            std::cout << '\n';
            found = true;
        }
    }
    if (!found) {
        std::cout << "没有找到匹配的图书。\n";
    }
}

// 按用户名部分匹配读者，显示全部借阅记录，包括已归还状态和归还时间。
void Library::searchBorrowStatusByUsername(const std::string& keyword) const {
    const std::string normalizedKeyword = normalizeKeyword(keyword);
    bool foundUser = false;
    for (const auto& user : data_.getUsers()) {
        if (normalizeKeyword(user->getName()).find(normalizedKeyword) == std::string::npos) {
            continue;
        }

        foundUser = true;
        std::cout << "读者：" << user->getName() << "（编号: " << user->getId()
                  << "，类别: " << user->getCategory() << "）\n";
        bool hasBorrowRecords = false;
        for (const auto& record : borrowRecords_) {
            if (record.userId == user->getId()) {
                displayBorrowRecord(record);
                hasBorrowRecords = true;
            }
        }
        if (!hasBorrowRecords) {
            std::cout << "该读者当前没有借阅记录。\n";
        }
    }

    if (!foundUser) {
        std::cout << "未找到匹配的读者。\n";
    }
}
