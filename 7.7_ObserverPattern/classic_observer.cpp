// Observer 设计模式 (经典版)
// ================================================================
// 意图：定义对象间一对多依赖, 一个对象状态改变, 所有依赖者都被通知。
// 角色：Subject（被观察）+ Observer（观察者接口）+ ConcreteObserver
// 适用：事件系统、MVC 视图更新、消息总线。
// ================================================================

#include <algorithm>
#include <iostream>
#include <memory>
#include <string>
#include <vector>

class Observer {
public:
    virtual ~Observer() = default;
    virtual void update(const std::string& msg) = 0;
};

class Subject {
public:
    void attach(std::shared_ptr<Observer> o) {
        observers_.push_back(std::move(o));
    }
    void detach(std::shared_ptr<Observer> o) {
        observers_.erase(std::remove(observers_.begin(), observers_.end(), o),
                         observers_.end());
    }
    void notify(const std::string& msg) {
        for (auto& o : observers_)
            o->update(msg);
    }

private:
    std::vector<std::shared_ptr<Observer>> observers_;
};

class NewsAgency : public Subject {
public:
    void publish(const std::string& news) {
        notify(news);
    }
};

class NewsChannel : public Observer {
public:
    explicit NewsChannel(std::string n) : name_(std::move(n)) {
    }
    void update(const std::string& msg) override {
        std::cout << "[" << name_ << "] received: " << msg << "\n";
    }

private:
    std::string name_;
};

int main() {
    std::cout << "===== Observer (Classic) =====\n";
    NewsAgency agency;
    auto cnn = std::make_shared<NewsChannel>("CNN");
    auto bbc = std::make_shared<NewsChannel>("BBC");
    auto ntv = std::make_shared<NewsChannel>("NTV");
    agency.attach(cnn);
    agency.attach(bbc);
    agency.attach(ntv);
    agency.publish("Breaking: Design Patterns are awesome!");
    agency.detach(bbc);
    agency.publish("BBC unsubscribed, so this is for CNN/NTV only");
    return 0;
}
