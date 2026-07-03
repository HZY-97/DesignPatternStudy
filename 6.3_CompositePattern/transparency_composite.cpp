// 2. 透明式组合模式 (Transparency Composite)
// ================================================================
// 特点：Component 中定义 add/remove（叶子节点提供空实现）。
// 优点：客户端无需区分叶子与容器。
// 缺点：叶子节点上的 add/remove 没有意义（运行期会失败或被忽略）。
// ================================================================

#include <iostream>
#include <memory>
#include <string>
#include <vector>

class Component {
public:
    explicit Component(std::string n) : name_(std::move(n)) {
    }
    virtual ~Component() = default;
    virtual void add(std::unique_ptr<Component>) { /* leaf: no-op */
    }
    virtual void display(int depth = 0) const = 0;

protected:
    std::string name_;
};

class Leaf : public Component {
public:
    Leaf(std::string n) : Component(std::move(n)) {
    }
    void display(int depth = 0) const override {
        std::cout << std::string(depth, ' ') << "- " << name_ << "\n";
    }
};

class Composite : public Component {
public:
    Composite(std::string n) : Component(std::move(n)) {
    }
    void add(std::unique_ptr<Component> c) override {
        children_.push_back(std::move(c));
    }
    void display(int depth = 0) const override {
        std::cout << std::string(depth, ' ') << "+ " << name_ << "\n";
        for (auto& c : children_)
            c->display(depth + 2);
    }

private:
    std::vector<std::unique_ptr<Component>> children_;
};

int main() {
    std::cout << "===== Transparency Composite =====\n";
    auto root = std::make_unique<Composite>("root");
    auto sub = std::make_unique<Composite>("sub");
    sub->add(std::make_unique<Leaf>("a.txt"));
    sub->add(std::make_unique<Leaf>("b.txt"));
    root->add(std::move(sub));
    root->add(std::make_unique<Leaf>("c.txt"));
    root->display();
    return 0;
}
