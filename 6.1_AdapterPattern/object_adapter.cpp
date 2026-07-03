// 2. 对象适配器 (Object Adapter, 组合)
// ================================================================
// 特点：Adapter 持有一个 Adaptee 指针/引用（对象组合）。
// 优点：可以适配 Adaptee 及其子类；遵循合成复用原则。
// 这是更推荐的写法。
// ================================================================

#include <iostream>
#include <memory>
#include <string>

// ---------------- Target 接口 ----------------
class Logger {
public:
    virtual ~Logger() = default;
    virtual void info(const std::string& msg) = 0;
    virtual void error(const std::string& msg) = 0;
};

// ---------------- Adaptee：第三方 ----------------
class LegacyLogger {
public:
    void writeLog(int level, const std::string& msg) {
        const char* lvls[] = {"INFO", "WARN", "ERROR"};
        std::cout << "[Legacy:" << lvls[level] << "] " << msg << "\n";
    }
};

// ---------------- 对象适配器 ----------------
class LoggerObjectAdapter : public Logger {
public:
    explicit LoggerObjectAdapter(std::unique_ptr<LegacyLogger> adaptee)
        : adaptee_(std::move(adaptee)) {
    }

    void info(const std::string& msg) override {
        adaptee_->writeLog(0, msg);
    }
    void error(const std::string& msg) override {
        adaptee_->writeLog(2, msg);
    }

private:
    std::unique_ptr<LegacyLogger> adaptee_;
};

int main() {
    std::cout << "===== Object Adapter (composition) =====\n";
    std::unique_ptr<Logger> log =
        std::make_unique<LoggerObjectAdapter>(std::make_unique<LegacyLogger>());
    log->info("object adapter works");
    log->error("object adapter error");
    return 0;
}
