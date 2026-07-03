// Memento 设计模式
// ================================================================
// 意图：在不破坏封装性的前提下，捕获一个对象的内部状态，并在该对象之外保存。
// 适用：撤销/恢复、快照、游戏进度。
// 角色：Originator / Memento / Caretaker。
// ================================================================

#include <iostream>
#include <memory>
#include <string>
#include <vector>

class Memento {
public:
    explicit Memento(std::string s) : state_(std::move(s)) {
    }
    const std::string& state() const {
        return state_;
    }

private:
    std::string state_;
    // Originator 是唯一能访问 state_ 的类
    friend class Originator;
};

class Originator {
public:
    void set(const std::string& s) {
        std::cout << "[Originator] set state = " << s << "\n";
        state_ = s;
    }
    std::unique_ptr<Memento> save() {
        std::cout << "[Originator] save state\n";
        return std::make_unique<Memento>(state_);
    }
    void restore(const Memento& m) {
        state_ = m.state_;
        std::cout << "[Originator] restore state = " << state_ << "\n";
    }
    const std::string& state() const {
        return state_;
    }

private:
    std::string state_;
};

class Caretaker {
public:
    void push(std::unique_ptr<Memento> m) {
        history_.push_back(std::move(m));
    }
    Memento* pop() {
        if (history_.empty())
            return nullptr;
        auto& m = history_.back();
        return m.release();
    }
    void clear() {
        history_.clear();
    }

private:
    std::vector<std::unique_ptr<Memento>> history_;
};

int main() {
    std::cout << "===== Memento =====\n";
    Originator o;
    Caretaker c;
    o.set("v1");
    c.push(o.save());
    o.set("v2");
    c.push(o.save());
    o.set("v3");
    std::cout << "current = " << o.state() << "\n";
    if (auto* m = c.pop()) {
        o.restore(*m);
        delete m;
    }
    if (auto* m = c.pop()) {
        o.restore(*m);
        delete m;
    }
    return 0;
}
