#ifndef EBOOK_H
#define EBOOK_H

/// 电子书馆藏类；通过授权数量使用基类的可借册数机制。
#include <string>

#include "book.h"

class EBook : public Book { // 多态派生类：重写虚函数以提供电子书行为。
public:
    /// 创建默认电子书，或指定书目信息、格式和授权数量。
    EBook();
    EBook(int id, const std::string& title, const std::string& author,
          const std::string& format, int licenses);

    /// 获取或修改电子书文件格式。
    std::string getFormat() const;
    void setFormat(const std::string& format);

    std::string getType() const override; ///< 重写虚函数：返回电子书类型名称。
    std::unique_ptr<LibraryItem> clone() const override; ///< 重写虚函数：克隆并保留文件格式。
    void display(std::ostream& os) const override; ///< 重写虚函数：输出电子书信息。
    void serialize(std::ostream& os) const override; ///< 重写虚函数：写出图书字段和文件格式。
    void input(std::istream& is) override; ///< 重写虚函数：读取图书字段和文件格式。
    std::string toString() const override; ///< 重写虚函数：生成电子书文本摘要。

private:
    std::string format_; ///< 文件格式，例如 PDF 或 EPUB。
};

#endif // EBOOK_H