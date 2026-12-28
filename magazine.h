#ifndef MAGAZINE_H
#define MAGAZINE_H

/// 期刊馆藏类；在基类编号和名称之外保存期号及册数。
#include <string>

#include "library_item.h"

class Magazine : public LibraryItem { // 多态派生类：实现期刊专属的馆藏行为。
public:
    /// 创建空期刊，或使用编号、名称、期号和册数创建期刊。
    Magazine();
    Magazine(int id, const std::string& name, const std::string& issue, int totalCopies);
    Magazine(int id, const std::string& name, const std::string& issue,
             int totalCopies, int availableCopies);

    /// 获取期号、总册数和当前可借册数。
    std::string getIssue() const;
    int getTotalCopies() const;
    int getAvailableCopies() const;

    /// 修改期号和册数；册数保持在 0 到总册数之间。
    void setIssue(const std::string& issue);
    void setTotalCopies(int totalCopies);
    void setAvailableCopies(int availableCopies);

    bool borrowCopy() override; ///< 重写虚函数：有库存时借出期刊。
    void returnCopy() override; ///< 重写虚函数：归还期刊并恢复可借册数。

    std::string getType() const override; ///< 重写虚函数：返回期刊类型名称。
    std::unique_ptr<LibraryItem> clone() const override; ///< 重写虚函数：克隆期刊对象。
    void display(std::ostream& os) const override; ///< 重写虚函数：输出期刊信息。
    void serialize(std::ostream& os) const override; ///< 重写虚函数：写出期刊字段。
    void input(std::istream& is) override; ///< 重写虚函数：读取期刊字段。
    std::string toString() const override; ///< 重写虚函数：生成期刊文本摘要。

private:
    std::string issue_;    ///< 期号或出版年月。
    int totalCopies_;      ///< 馆藏总册数。
    int availableCopies_; ///< 当前可借册数。
};

#endif // MAGAZINE_H