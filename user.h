#ifndef USER_H
#define USER_H

/// 用户实体类；保存用户信息和当前借阅的馆藏编号。
#include <string>
#include <vector>
#include <iosfwd>
#include <memory>

class User {
public:
    /// 创建空用户，或使用编号和姓名创建用户。
    User();
    User(int id, const std::string& name);
    virtual ~User() = default;

    /// 获取用户编号、姓名和当前借阅的馆藏编号列表。
    int getId() const;
    std::string getName() const;
    const std::vector<int>& getBorrowedBookIds() const;

    /// 修改用户编号或姓名。
    void setId(int id);
    void setName(const std::string& name);

    /// 记录借阅编号；成功时返回 true。
    bool borrowBook(int bookId);
    /// 归还指定编号；用户未借阅该项时返回 false。
    bool returnBook(int bookId);
    /// 判断用户当前是否借阅了指定馆藏。
    bool hasBorrowed(int bookId) const;
    /// 返回当前借阅项数量。
    int borrowCount() const;
    virtual std::string getCategory() const;
    virtual std::string getIdentityNumber() const;
    virtual std::unique_ptr<User> clone() const;

    /// 将用户及当前借阅清单写入流，或从流中读取。
    bool serialize(std::ostream& os) const;
    bool deserialize(std::istream& is);

private:
    int id_;                            ///< 用户编号。
    std::string name_;                  ///< 用户姓名。
    std::vector<int> borrowedBookIds_; ///< 当前借阅的馆藏编号。
};

#endif // USER_H
