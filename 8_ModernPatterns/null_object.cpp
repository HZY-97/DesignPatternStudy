// Null Object 设计模式
// ================================================================
// 意图：用一个"什么都不做"的对象代替 null，避免到处判空。
// 适用：日志器、回调链、默认策略。
// ================================================================

#include <iostream>
#include <memory>
#include <string>
#include <vector>

class Logger {
public:
    virtual ~Logger() = default;
    virtual void log(const std::string& msg) = 0;
};
class ConsoleLogger : public Logger {
public:
    void log(const std::string& msg) override {
        std::cout << "[Log] " << msg << "\n";
    }
};
class NullLogger : public Logger {
public:
    void log(const std::string& msg) override {
        (void) msg; /* swallow */
    }
};

class App {
public:
    explicit App(std::shared_ptr<Logger> l) : logger_(std::move(l)) {
    }
    void run() {
        logger_->log("App is running");
        // ... 不需要 if(logger_) logger_->log(...)
    }

private:
    std::shared_ptr<Logger> logger_;
};

int main() {
    std::cout << "===== Null Object =====\n";
    auto app1 = std::make_unique<App>(std::make_shared<ConsoleLogger>());
    app1->run();
    auto app2 = std::make_unique<App>(std::make_shared<NullLogger>());
    app2->run();  // 不输出任何东西
    return 0;
}
