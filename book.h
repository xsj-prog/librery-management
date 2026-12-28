#ifndef BOOK_H
#define BOOK_H

/// 图书馆藏类；负责保存图书作者、馆藏册数和可借册数。
#include <string>

#include "library_item.h"

class Book : public LibraryItem { // 多态派生类：实现普通图书的馆藏行为。
public:
    /// 创建字段为空、册数为 0 的图书。
    Book();
    /// 创建所有册数均可借的图书。
    Book(int id, const std::string& title, const std::string& author, int totalCopies);
    /// 创建总册数和当前可借册数分别指定的图书。
    Book(int id, const std::string& title, const std::string& author,
         int totalCopies, int availableCopies);

    /// 获取图书编号、书名、作者和册数信息。
    int getId() const;
    std::string getTitle() const;
    std::string getAuthor() const;
    std::string getPublisher() const;
    std::string getTextContent() const;
    int getTotalCopies() const;
    int getAvailableCopies() const;

    /// 修改图书编号、书名、作者或册数；册数会限制在有效范围内。
    void setId(int id);
    void setTitle(const std::string& title);
    void setAuthor(const std::string& author);
    void setPublisher(const std::string& publisher);
    void setTextContent(const std::string& textContent);
    void setTotalCopies(int totalCopies);
    void setAvailableCopies(int availableCopies);

    bool borrowCopy() override; ///< 重写虚函数：库存充足时借出一册。
    void returnCopy() override; ///< 重写虚函数：归还一册且不超过总册数。

    std::string getType() const override; ///< 重写虚函数：返回图书类型名称。
    std::unique_ptr<LibraryItem> clone() const override; ///< 重写虚函数：克隆图书对象。
    void display(std::ostream& os) const override; ///< 重写虚函数：输出图书信息。
    void serialize(std::ostream& os) const override; ///< 重写虚函数：写出图书字段。
    void input(std::istream& is) override; ///< 重写虚函数：读取图书字段。
    std::string toString() const override; ///< 重写虚函数：生成图书文本摘要。

private:
    std::string author_;    ///< 作者姓名。
    std::string publisher_; ///< 出版社名称。
    std::string textContent_; ///< 图书正文文本。
    int totalCopies_;       ///< 馆藏总册数。
    int availableCopies_;  ///< 当前可借册数。
};

#endif // BOOK_H
