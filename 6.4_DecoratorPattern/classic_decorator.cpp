// Decorator 设计模式
// ================================================================
// 意图：动态地给一个对象添加额外的职责。比继承更灵活。
// 关键：装饰器与被装饰对象实现同一接口，装饰器持有该接口的引用。
// 适用：IO 流、GUI 控件、Middleware 链。
// ================================================================

#include <iostream>
#include <memory>
#include <string>

// ---------------- Component ----------------
class Notifier {
public:
    virtual ~Notifier() = default;
    virtual void send(const std::string& msg) = 0;
};

// ---------------- ConcreteComponent ----------------
class BasicNotifier : public Notifier {
public:
    void send(const std::string& msg) override {
        std::cout << "[Email] " << msg << "\n";
    }
};

// ---------------- Decorator 抽象 ----------------
class NotifierDecorator : public Notifier {
public:
    explicit NotifierDecorator(std::unique_ptr<Notifier> w)
        : wrap_(std::move(w)) {
    }

protected:
    std::unique_ptr<Notifier> wrap_;
};

// ---------------- ConcreteDecorators ----------------
class SMSDecorator : public NotifierDecorator {
public:
    using NotifierDecorator::NotifierDecorator;
    void send(const std::string& msg) override {
        wrap_->send(msg);
        std::cout << "[SMS  ] " << msg << "\n";
    }
};
class WechatDecorator : public NotifierDecorator {
public:
    using NotifierDecorator::NotifierDecorator;
    void send(const std::string& msg) override {
        wrap_->send(msg);
        std::cout << "[WeChat] " << msg << "\n";
    }
};
class SlackDecorator : public NotifierDecorator {
public:
    using NotifierDecorator::NotifierDecorator;
    void send(const std::string& msg) override {
        wrap_->send(msg);
        std::cout << "[Slack ] " << msg << "\n";
    }
};

int main() {
    std::cout << "===== Decorator =====\n";
    // 自由组合装饰器
    std::unique_ptr<Notifier> n =
        std::make_unique<SlackDecorator>(std::make_unique<WechatDecorator>(
            std::make_unique<SMSDecorator>(std::make_unique<BasicNotifier>())));
    n->send("server is on fire");
    return 0;
}
