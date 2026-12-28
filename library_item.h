#ifndef LIBRARY_ITEM_H
#define LIBRARY_ITEM_H

/**
 * @file library_item.h
 * @brief 馆藏条目的抽象基类声明。
 *
 * 使用多态保存图书、电子书、期刊、音频书等不同类型的馆藏；
 * 派生类负责实现各自的类型标识、拷贝和借还规则。
 */

#include <iosfwd>
#include <memory>
#include <string>

// 所有馆藏共有的编号、名称以及借还接口。
class LibraryItem { // 多态基类：统一定义不同馆藏共有的操作接口。
public:
    // 创建编号为 0、名称为空的馆藏对象。
    LibraryItem();
    // 使用编号和名称创建馆藏对象。
    explicit LibraryItem(int id, const std::string& name = "");
    virtual ~LibraryItem() = default; ///< 虚析构函数：通过基类指针销毁时正确析构派生对象。

    // 获取馆藏编号和名称。
    int getId() const;
    std::string getName() const;
    // 修改馆藏编号和名称。
    void setId(int id);
    void setName(const std::string& name);

    // 多态接口：通过基类指针或引用调用时，会执行对象实际类型的重写版本。
    virtual std::string getType() const = 0; ///< 纯虚函数：返回实际派生类的馆藏类型名称。
    virtual std::unique_ptr<LibraryItem> clone() const = 0; ///< 纯虚函数：克隆实际派生对象。
    virtual bool borrowCopy() = 0; ///< 纯虚函数：尝试借出一份馆藏，成功返回 true。
    virtual void returnCopy() = 0; ///< 纯虚函数：归还馆藏并更新可借数量。
    virtual void display(std::ostream& os) const = 0; ///< 纯虚函数：向输出流显示馆藏信息。
    virtual void serialize(std::ostream& os) const = 0; ///< 纯虚函数：将馆藏字段写入流。
    virtual void input(std::istream& is) = 0; ///< 纯虚函数：从输入流读取馆藏字段。
    virtual std::string toString() const = 0; ///< 纯虚函数：生成馆藏的字符串表示。

private:
    int id_;                 ///< 馆藏唯一编号。
    std::string name_;       ///< 馆藏名称或书名。
};

// 重载流运算符，使馆藏对象可以直接进行序列化和反序列化。
std::ostream& operator<<(std::ostream& os, const LibraryItem& item);
std::istream& operator>>(std::istream& is, LibraryItem& item);

#endif // LIBRARY_ITEM_H