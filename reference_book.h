#ifndef REFERENCE_BOOK_H
#define REFERENCE_BOOK_H

/// 工具书馆藏类；允许查阅但不允许外借。
#include <string>

#include "book.h"

class ReferenceBook : public Book { // 多态派生类：重写借阅规则，禁止工具书外借。
public:
    /// 创建默认工具书，或指定书目信息、主题和馆藏册数。
    ReferenceBook();
    ReferenceBook(int id, const std::string& title, const std::string& author,
                  const std::string& subject, int totalCopies);

    /// 获取或修改工具书所属主题。
    std::string getSubject() const;
    void setSubject(const std::string& subject);

    bool borrowCopy() override; ///< 重写虚函数：拒绝外借工具书。
    void returnCopy() override; ///< 重写虚函数：工具书归还时不调整库存。
    std::string getType() const override; ///< 重写虚函数：返回工具书类型名称。
    std::unique_ptr<LibraryItem> clone() const override; ///< 重写虚函数：克隆并保留主题信息。
    void display(std::ostream& os) const override; ///< 重写虚函数：输出工具书信息。
    void serialize(std::ostream& os) const override; ///< 重写虚函数：写出图书字段和主题。
    void input(std::istream& is) override; ///< 重写虚函数：读取图书字段和主题。
    std::string toString() const override; ///< 重写虚函数：生成工具书文本摘要。

private:
    std::string subject_; ///< 工具书主题或学科分类。
};

#endif // REFERENCE_BOOK_H