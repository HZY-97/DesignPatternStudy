// Service Locator (服务定位器)
// ================================================================
// 意图：把"获取依赖"集中到一个全局可访问的注册表中。
// 与 DI 对比：
//   - DI: 依赖被显式注入, 测试友好
//   - Service Locator: 客户端主动向 Locator 拉, 简单但隐藏依赖
// ================================================================

#include <functional>
#include <iostream>
#include <memory>
#include <string>
#include <unordered_map>

class Locator {
public:
    static Locator& instance() {
        static Locator l;
        return l;
    }

    template <typename T>
    void registerService(const std::string& name, std::shared_ptr<T> svc) {
        services_[name] = std::static_pointer_cast<void>(svc);
    }

    template <typename T>
    std::shared_ptr<T> get(const std::string& name) {
        return std::static_pointer_cast<T>(services_[name]);
    }

private:
    std::unordered_map<std::string, std::shared_ptr<void>> services_;
};

class ILogger {
public:
    virtual ~ILogger() = default;
    virtual void log(const std::string& m) = 0;
};
class ConsoleLogger : public ILogger {
public:
    void log(const std::string& m) override {
        std::cout << "[Log] " << m << "\n";
    }
};

class App {
public:
    void run() {
        auto logger = Locator::instance().get<ILogger>("logger");
        logger->log("App is running");
    }
};

int main() {
    std::cout << "===== Service Locator =====\n";
    Locator::instance().registerService<ILogger>(
        "logger", std::make_shared<ConsoleLogger>());
    App app;
    app.run();
    return 0;
}
