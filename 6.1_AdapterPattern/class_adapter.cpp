// 1. 类适配器 (Class Adapter, 多继承)
// ================================================================
// 特点：Adapter 同时继承 Target（接口）和 Adaptee（被适配者）。
// 局限：需要多继承，C++ 才方便使用；不能适配 Adaptee 的子类。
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

// ---------------- 第三方库：Adaptee ----------------
class LegacyLogger {
public:
    void writeLog(int level, const std::string& msg) {
        const char* lvls[] = {"INFO", "WARN", "ERROR"};
        std::cout << "[Legacy:" << lvls[level] << "] " << msg << "\n";
    }
};

// ---------------- 类适配器 ----------------
class LoggerClassAdapter : public Logger, private LegacyLogger {
public:
    void info(const std::string& msg) override {
        writeLog(0, msg);
    }
    void error(const std::string& msg) override {
        writeLog(2, msg);
    }
};

int main() {
    std::cout << "===== Class Adapter (multi-inheritance) =====\n";
    std::unique_ptr<Logger> log = std::make_unique<LoggerClassAdapter>();
    log->info("class adapter works");
    log->error("class adapter error");
    return 0;
}
