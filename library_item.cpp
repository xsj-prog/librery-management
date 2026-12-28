#include "library_item.h"

// 基类只保存公共编号与名称，派生类负责具体馆藏信息和行为。
#include <istream>
#include <ostream>

// 默认状态使用 0 编号和空名称，供后续赋值或输入。
LibraryItem::LibraryItem() : id_(0), name_("") {}

// 初始化所有馆藏共有的编号和名称。
LibraryItem::LibraryItem(int id, const std::string& name) : id_(id), name_(name) {}

int LibraryItem::getId() const { return id_; }
std::string LibraryItem::getName() const { return name_; }
void LibraryItem::setId(int id) { id_ = id; }
void LibraryItem::setName(const std::string& name) { name_ = name; }

std::ostream& operator<<(std::ostream& os, const LibraryItem& item) {
    // 多态序列化：调用对象的实际派生类 serialize 方法。
    item.serialize(os); // 断点建议：观察基类引用触发派生类序列化实现。
    return os;
}

std::istream& operator>>(std::istream& is, LibraryItem& item) {
    // 多态读取：调用实际馆藏类型实现的 input 方法。
    item.input(is); // 断点建议：观察基类引用触发派生类输入实现。
    return is;
}