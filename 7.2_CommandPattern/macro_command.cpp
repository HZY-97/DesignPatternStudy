// Command 设计模式 (宏命令)
// ================================================================
// 宏命令：组合多个命令, 一次执行/撤销一组。
// ================================================================

#include <iostream>
#include <memory>
#include <string>
#include <vector>

class Command {
public:
    virtual ~Command() = default;
    virtual void execute() = 0;
    virtual void undo() = 0;
};

class Light {
public:
    void on() {
        std::cout << "Light ON\n";
    }
    void off() {
        std::cout << "Light OFF\n";
    }
};
class TV {
public:
    void on() {
        std::cout << "TV ON\n";
    }
    void off() {
        std::cout << "TV OFF\n";
    }
};

class LightOnCmd : public Command {
public:
    explicit LightOnCmd(Light& l) : l_(l) {
    }
    void execute() override {
        l_.on();
    }
    void undo() override {
        l_.off();
    }
    Light& l_;
};
class LightOffCmd : public Command {
public:
    explicit LightOffCmd(Light& l) : l_(l) {
    }
    void execute() override {
        l_.off();
    }
    void undo() override {
        l_.on();
    }
    Light& l_;
};
class TVOnCmd : public Command {
public:
    explicit TVOnCmd(TV& t) : t_(t) {
    }
    void execute() override {
        t_.on();
    }
    void undo() override {
        t_.off();
    }
    TV& t_;
};
class TVOffCmd : public Command {
public:
    explicit TVOffCmd(TV& t) : t_(t) {
    }
    void execute() override {
        t_.off();
    }
    void undo() override {
        t_.on();
    }
    TV& t_;
};

class MacroCommand : public Command {
public:
    void add(std::unique_ptr<Command> c) {
        cmds_.push_back(std::move(c));
    }
    void execute() override {
        for (auto& c : cmds_)
            c->execute();
    }
    void undo() override {
        // 反向撤销
        for (auto it = cmds_.rbegin(); it != cmds_.rend(); ++it)
            (*it)->undo();
    }

private:
    std::vector<std::unique_ptr<Command>> cmds_;
};

int main() {
    std::cout << "===== Macro Command =====\n";
    Light light;
    TV tv;

    MacroCommand watchMovie;
    watchMovie.add(std::make_unique<LightOffCmd>(light));  // 关灯
    watchMovie.add(std::make_unique<TVOnCmd>(tv));         // 开电视

    std::cout << ">> Press 'Watch Movie' macro\n";
    watchMovie.execute();
    std::cout << ">> Undo\n";
    watchMovie.undo();
    return 0;
}
