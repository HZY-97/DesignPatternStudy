// 1. 安全式组合模式 (Safety Composite)
// ================================================================
// 特点：Component 只暴露公共行为；add/remove 仅在 Composite 中声明。
// 优点：类型安全（叶子节点不能 add/remove）。
// 缺点：客户端需要区分叶子与容器。
// ================================================================

#include <iostream>
#include <memory>
#include <string>
#include <vector>

// 抽象组件
class FileSystemNode {
public:
    explicit FileSystemNode(std::string n) : name_(std::move(n)) {
    }
    virtual ~FileSystemNode() = default;
    virtual void display(int depth = 0) const = 0;
    const std::string& name() const {
        return name_;
    }

protected:
    std::string name_;
};

// 叶子：文件
class File : public FileSystemNode {
public:
    File(std::string n, size_t sz) : FileSystemNode(std::move(n)), size_(sz) {
    }
    void display(int depth = 0) const override {
        std::cout << std::string(depth, ' ') << "- " << name_ << " (" << size_
                  << "B)\n";
    }

private:
    size_t size_;
};

// 容器：目录
class Directory : public FileSystemNode {
public:
    explicit Directory(std::string n) : FileSystemNode(std::move(n)) {
    }

    void add(std::unique_ptr<FileSystemNode> c) {
        children_.push_back(std::move(c));
    }
    void display(int depth = 0) const override {
        std::cout << std::string(depth, ' ') << "+ " << name_ << "/\n";
        for (auto& c : children_)
            c->display(depth + 2);
    }

private:
    std::vector<std::unique_ptr<FileSystemNode>> children_;
};

int main() {
    std::cout << "===== Safety Composite =====\n";
    auto root = std::make_unique<Directory>("root");
    auto home = std::make_unique<Directory>("home");
    home->add(std::make_unique<File>("readme.txt", 100));
    home->add(std::make_unique<File>("a.cpp", 2048));
    root->add(std::move(home));
    root->add(std::make_unique<File>("config.ini", 50));
    root->display();
    return 0;
}
