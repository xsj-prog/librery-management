#ifndef AUDIOBOOK_H
#define AUDIOBOOK_H

/// 有声书馆藏类；继承图书册数管理，并增加时长属性。
#include "book.h"

class AudioBook : public Book { // 多态派生类：重写虚函数以提供有声书行为。
public:
    /// 创建默认有声书，或指定书目信息、朗读者、时长和册数。
    AudioBook();
    AudioBook(int id, const std::string& title, const std::string& narrator,
              int durationMinutes, int totalCopies, int availableCopies);

    /// 获取或修改音频时长，单位为分钟。
    int getDurationMinutes() const;
    void setDurationMinutes(int durationMinutes);

    std::string getType() const override; ///< 重写虚函数：返回有声书类型名称。
    std::unique_ptr<LibraryItem> clone() const override; ///< 重写虚函数：克隆并保留音频时长。
    void display(std::ostream& os) const override; ///< 重写虚函数：输出有声书信息。
    void serialize(std::ostream& os) const override; ///< 重写虚函数：写出图书字段和音频时长。
    void input(std::istream& is) override; ///< 重写虚函数：读取图书字段和音频时长。
    std::string toString() const override; ///< 重写虚函数：生成有声书文本摘要。

private:
    int durationMinutes_; ///< 音频总时长，单位为分钟。
};

#endif // AUDIOBOOK_H