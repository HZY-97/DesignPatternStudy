// Dependency Injection (依赖注入)
// ================================================================
// 简介：将依赖从外部注入对象, 而非由对象自己创建。
// 好处：解耦、易于测试（注入 mock）。
// 三种注入方式：构造注入（最常用）/ Setter 注入 / 接口注入。
// ================================================================

#include <iostream>
#include <memory>
#include <string>

// ---------------- 抽象服务 ----------------
class IMessageService {
public:
    virtual ~IMessageService() = default;
    virtual void send(const std::string& msg) = 0;
};
class EmailService : public IMessageService {
public:
    void send(const std::string& msg) override {
        std::cout << "Email: " << msg << "\n";
    }
};
class SmsService : public IMessageService {
public:
    void send(const std::string& msg) override {
        std::cout << "SMS  : " << msg << "\n";
    }
};

// ---------------- 客户端：通过构造注入 ----------------
class Notification {
public:
    explicit Notification(std::unique_ptr<IMessageService> svc)
        : svc_(std::move(svc)) {
    }
    void notify(const std::string& msg) {
        svc_->send(msg);
    }

private:
    std::unique_ptr<IMessageService> svc_;
};

int main() {
    std::cout << "===== Dependency Injection =====\n";
    auto n1 = std::make_unique<Notification>(std::make_unique<EmailService>());
    n1->notify("hello via email");
    auto n2 = std::make_unique<Notification>(std::make_unique<SmsService>());
    n2->notify("hello via sms");
    return 0;
}
