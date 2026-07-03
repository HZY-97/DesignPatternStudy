// Command 设计模式 (经典版)
// ================================================================
// 意图：将请求封装为对象，从而可以参数化、队列化、撤销、日志。
// 角色：Command / ConcreteCommand / Invoker / Receiver
// ================================================================

#include <iostream>
#include <memory>
#include <string>
#include <vector>

class Command {
public:
    virtual ~Command() = default;
    virtual void execute() = 0;
};

// ---------------- Receiver ----------------
class Light {
public:
    void on() {
        std::cout << "Light ON\n";
    }
    void off() {
        std::cout << "Light OFF\n";
    }
};

// ---------------- ConcreteCommands ----------------
class LightOnCommand : public Command {
public:
    explicit LightOnCommand(Light& l) : light_(l) {
    }
    void execute() override {
        light_.on();
    }

private:
    Light& light_;
};
class LightOffCommand : public Command {
public:
    explicit LightOffCommand(Light& l) : light_(l) {
    }
    void execute() override {
        light_.off();
    }

private:
    Light& light_;
};

// ---------------- Invoker ----------------
class RemoteControl {
public:
    void setCommand(std::unique_ptr<Command> c) {
        cmd_ = std::move(c);
    }
    void pressButton() {
        if (cmd_)
            cmd_->execute();
    }

private:
    std::unique_ptr<Command> cmd_;
};

int main() {
    std::cout << "===== Command (Classic) =====\n";
    Light light;
    RemoteControl remote;
    remote.setCommand(std::make_unique<LightOnCommand>(light));
    remote.pressButton();
    remote.setCommand(std::make_unique<LightOffCommand>(light));
    remote.pressButton();
    return 0;
}
