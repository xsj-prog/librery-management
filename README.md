# 图书馆管理系统

基于 C++17 的命令行图书馆管理系统，演示继承、多态、模板、`vector`、流操作和借阅业务。

## 功能

- 查看馆藏、用户当前借阅的图书、借阅时间、应还时间和实时逾期时长，以及借阅历史。
- 借阅期限为 30 天；借阅记录显示应还时间、当前逾期时长或归还时冻结的最终逾期时长。
- 按书名、作者或出版社关键字搜索图书，支持普通图书及其派生类型。
- 用户分为学生、老师和陌生人，分别由 `Student`、`Teacher`、`Stranger` 派生类表示；可先通过“登记用户”录入学号/工号和姓名。
- 借阅必须选择学生或老师并输入已登记的学号/工号进行身份校验；号码未登记、类别不匹配或选择陌生人时不能继续借阅。
- 可按用户名关键词查询读者全部借阅记录，包括仍在借阅和已归还状态、借还时间及逾期时长。
- 添加新书时可选择普通图书、电子书、有声书或参考书，并按类型录入格式、朗读时长或参考主题；编号重复或数量无效时拒绝添加。
- 添加新书时可从 UTF-8 `.txt` 文件导入正文，或直接输入多行正文（单独输入 `.` 结束）；正文会持久化保存，并可通过菜单查看。
- 按学号/工号与馆藏编号借阅，按用户编号与馆藏编号归还；库存不足、身份校验失败、无效编号、重复归还时会失败。
- 支持同一用户借阅同一本书的多个副本，每次归还只归还一个副本。
- 借阅记录包含借阅人、馆藏信息、借出时间、借阅状态及归还时间。
- 参考书不可外借；电子书按许可证数量管理库存。

## 类结构

- `LibraryItem` 是馆藏抽象基类，定义虚函数、克隆和流操作接口。
- `Book`、`Magazine` 派生自 `LibraryItem`。
- `EBook`、`AudioBook`、`ReferenceBook` 派生自 `Book`。
- `Student`、`Teacher`、`Stranger` 派生自 `User`，用户以多态方式保存。
- `Data` 以 `std::vector<std::unique_ptr<LibraryItem>>` 保存馆藏，调用 `clone()` 保留对象的实际派生类型。
- `Library::addItem<T>` 和 `printCollection<T>` 展示模板；借阅记录及用户当前借阅清单使用 `vector` 保存。

## 文件结构

- `library_item.h/.cpp`：抽象馆藏基类和多态流操作。
- `book.h/.cpp`、`magazine.h/.cpp`：普通图书（含出版社信息）和期刊。
- `ebook.h/.cpp`、`audiobook.h/.cpp`、`reference_book.h/.cpp`：三种图书派生类。
- `user.h/.cpp`：用户基类和当前借阅馆藏 ID。
- `student.h/.cpp`、`teacher.h/.cpp`、`stranger.h/.cpp`：学生、老师和陌生人用户类型。
- `data.h/.cpp`：馆藏、用户的数据管理及查找、更新、删除。
- `library.h/.cpp`：借还业务和借阅记录。
- `main.cpp`：控制台菜单、用户登记及身份校验、添加图书、输入校验及示例数据。

## 编译运行

在项目根目录执行：

```bash
g++ -std=c++17 -Wall -Wextra -Wpedantic main.cpp library_item.cpp book.cpp magazine.cpp ebook.cpp audiobook.cpp reference_book.cpp user.cpp student.cpp teacher.cpp stranger.cpp data.cpp library.cpp -o library
./library
```

Windows PowerShell 下运行：

```powershell
g++ -std=c++17 -Wall -Wextra -Wpedantic main.cpp library_item.cpp book.cpp magazine.cpp ebook.cpp audiobook.cpp reference_book.cpp user.cpp student.cpp teacher.cpp stranger.cpp data.cpp library.cpp -o library.exe
.\library.exe
```

## 数据存储

首次运行会创建示例数据并保存到工作目录下的 `library_data.txt`。后续启动会优先加载该文件；新书、用户类别、借还状态和借阅历史会在每次成功变更后自动保存，退出时也会再次保存。新版存档保存用户类别，并兼容读取旧版存档；旧版用户不会自动视为学生或老师，需使用新编号登记身份后才能借阅。请勿手动修改数据文件；若文件损坏，程序会报告错误并停止，避免用示例数据覆盖已有存档。
