// Command 设计模式 (支持撤销/重做)
// ================================================================
// 在经典 Command 基础上增加 undo() 和历史栈。
// ================================================================

#include <iostream>
#include <memory>
#include <stack>
#include <string>

class Command {
public:
    virtual ~Command() = default;
    virtual void execute() = 0;
    virtual void undo() = 0;
};

class TextEditor {
public:
    void type(const std::string& s) {
        buf_ += s;
    }
    std::string text() const {
        return buf_;
    }
    void erase(size_t n) {
        if (n > buf_.size())
            n = buf_.size();
        buf_.erase(buf_.size() - n);
    }

private:
    std::string buf_;
};

class TypeCommand : public Command {
public:
    TypeCommand(TextEditor& e, std::string s)
        : editor_(e), text_(std::move(s)) {
    }
    void execute() override {
        editor_.type(text_);
    }
    void undo() override {
        editor_.erase(text_.size());
    }

private:
    TextEditor& editor_;
    std::string text_;
};

class EditorApp {
public:
    void exec(std::unique_ptr<Command> c) {
        c->execute();
        undo_.push(std::move(c));
        // 清空 redo
        while (!redo_.empty())
            redo_.pop();
    }
    void undo() {
        if (undo_.empty())
            return;
        auto c = std::move(undo_.top());
        undo_.pop();
        c->undo();
        redo_.push(std::move(c));
    }
    void redo() {
        if (redo_.empty())
            return;
        auto c = std::move(redo_.top());
        redo_.pop();
        c->execute();
        undo_.push(std::move(c));
    }

private:
    std::stack<std::unique_ptr<Command>> undo_;
    std::stack<std::unique_ptr<Command>> redo_;
};

int main() {
    std::cout << "===== Command with Undo/Redo =====\n";
    TextEditor ed;
    EditorApp app;
    app.exec(std::make_unique<TypeCommand>(ed, std::string("Hello")));
    app.exec(std::make_unique<TypeCommand>(ed, std::string(", World")));
    std::cout << "After type: '" << ed.text() << "'\n";
    app.undo();
    std::cout << "After undo: '" << ed.text() << "'\n";
    app.undo();
    std::cout << "After undo: '" << ed.text() << "'\n";
    app.redo();
    std::cout << "After redo: '" << ed.text() << "'\n";
    return 0;
}
