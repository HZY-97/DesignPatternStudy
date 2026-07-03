// State 设计模式
// ================================================================
// 意图：允许一个对象在其内部状态改变时改变它的行为。
// 适用：状态机、订单状态、TCP 连接状态。
// 关键：Context 持有 State 指针，State 切换时行为变化。
// ================================================================

#include <iostream>
#include <memory>
#include <string>

class Context;  // forward

class State {
public:
    virtual ~State() = default;
    virtual void handle(Context& c) = 0;
    virtual const char* name() const = 0;
};

class Context {
public:
    explicit Context(std::unique_ptr<State> s) : state_(std::move(s)) {
    }
    void setState(std::unique_ptr<State> s) {
        state_ = std::move(s);
    }
    void request() {
        std::cout << "[Context] state=" << state_->name() << " -> ";
        state_->handle(*this);
    }
    const char* currentName() const {
        return state_->name();
    }

private:
    std::unique_ptr<State> state_;
};

class LockedState : public State {
public:
    void handle(Context& c) override;
    const char* name() const override {
        return "Locked";
    }
};
class UnlockedState : public State {
public:
    void handle(Context& c) override;
    const char* name() const override {
        return "Unlocked";
    }
};

void LockedState::handle(Context& c) {
    std::cout << "Unlocking...\n";
    c.setState(std::make_unique<UnlockedState>());
}
void UnlockedState::handle(Context& c) {
    std::cout << "Locking...\n";
    c.setState(std::make_unique<LockedState>());
}

int main() {
    std::cout << "===== State =====\n";
    Context c(std::make_unique<LockedState>());
    c.request();  // Locked -> Unlocked
    c.request();  // Unlocked -> Locked
    c.request();  // Locked -> Unlocked
    return 0;
}
