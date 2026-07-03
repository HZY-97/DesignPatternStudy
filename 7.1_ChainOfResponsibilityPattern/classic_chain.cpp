// Chain of Responsibility 设计模式 (经典版)
// ================================================================
// 意图：使多个对象都有机会处理请求，从而避免请求的发送者与接收者耦合。
// 适用：审批流程、HTTP middleware、事件冒泡。
// ================================================================

#include <iostream>
#include <memory>
#include <string>

// ---------------- 请求 ----------------
struct Request {
    std::string type;  // "leave", "salary", "hire"
    int amount;        // 数量/天数
    std::string requester;
};

// ---------------- 抽象 handler ----------------
class Handler {
public:
    explicit Handler(std::string n) : name_(std::move(n)) {
    }
    virtual ~Handler() = default;

    // 客户端通过这个方法串联责任链
    void setNext(std::unique_ptr<Handler> n) {
        next_ = std::move(n);
    }
    // 取出 chain 末端供外面继续追加
    Handler* tail() {
        return next_ ? next_->tail() : this;
    }

    void handle(const Request& req) {
        if (canHandle(req)) {
            std::cout << "[" << name_ << "] handled " << req.type
                      << " (amount=" << req.amount << ") from " << req.requester
                      << "\n";
        } else if (next_) {
            std::cout << "[" << name_ << "] pass to next...\n";
            next_->handle(req);
        } else {
            std::cout << "[" << name_ << "] nobody handled " << req.type << "\n";
        }
    }

protected:
    virtual bool canHandle(const Request& req) const = 0;
    std::string name_;
    std::unique_ptr<Handler> next_;
};

// ---------------- 具体 handlers ----------------
class TeamLead : public Handler {
public:
    TeamLead() : Handler("TeamLead") {
    }

protected:
    bool canHandle(const Request& r) const override {
        return r.type == "leave" && r.amount <= 1;
    }
};
class Manager : public Handler {
public:
    Manager() : Handler("Manager") {
    }

protected:
    bool canHandle(const Request& r) const override {
        return r.type == "leave" && r.amount <= 5;
    }
};
class Director : public Handler {
public:
    Director() : Handler("Director") {
    }

protected:
    bool canHandle(const Request& r) const override {
        return r.type == "leave" || r.type == "hire";
    }
};
class CEO : public Handler {
public:
    CEO() : Handler("CEO") {
    }

protected:
    bool canHandle(const Request& /*r*/) const override {
        return true;
    }
};

int main() {
    std::cout << "===== Chain of Responsibility (Classic) =====\n";

    // 用 helper 函数串联: 链尾追加新 handler
    auto chain = std::make_unique<TeamLead>();
    chain->tail()->setNext(std::make_unique<Manager>());
    chain->tail()->setNext(std::make_unique<Director>());
    chain->tail()->setNext(std::make_unique<CEO>());

    chain->handle({"leave", 1, "Bob"});  // TeamLead 处理
    chain->handle({"leave", 3, "Bob"});  // Manager
    chain->handle({"hire", 1, "Bob"});   // Director
    chain->handle({"hack", 1, "Bob"});   // CEO (fallthrough)
    return 0;
}
