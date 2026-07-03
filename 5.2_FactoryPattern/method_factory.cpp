// 2. 工厂方法 (Factory Method)
// ================================================================
// 意图：定义一个创建对象的接口，让子类决定实例化哪一个类。
// 优点：符合开闭原则，新增产品只需新增具体工厂。
// 缺点：类的个数容易膨胀。
// ================================================================

#include <iostream>
#include <memory>
#include <string>

// 抽象产品
class Logger {
public:
    virtual ~Logger() = default;
    virtual void write(const std::string& msg) = 0;
};

// 具体产品
class ConsoleLogger : public Logger {
public:
    void write(const std::string& msg) override {
        std::cout << "[Console] " << msg << "\n";
    }
};
class FileLogger : public Logger {
public:
    void write(const std::string& msg) override {
        std::cout << "[File   ] " << msg << "\n";
    }
};
class NetworkLogger : public Logger {
public:
    void write(const std::string& msg) override {
        std::cout << "[Net    ] " << msg << "\n";
    }
};

// 抽象工厂
class LoggerFactory {
public:
    virtual ~LoggerFactory() = default;
    virtual std::unique_ptr<Logger> createLogger() = 0;
};

// 具体工厂
class ConsoleLoggerFactory : public LoggerFactory {
public:
    std::unique_ptr<Logger> createLogger() override {
        return std::make_unique<ConsoleLogger>();
    }
};
class FileLoggerFactory : public LoggerFactory {
public:
    std::unique_ptr<Logger> createLogger() override {
        return std::make_unique<FileLogger>();
    }
};
class NetworkLoggerFactory : public LoggerFactory {
public:
    std::unique_ptr<Logger> createLogger() override {
        return std::make_unique<NetworkLogger>();
    }
};

int main() {
    std::cout << "===== Factory Method =====\n";
    std::unique_ptr<LoggerFactory> f = std::make_unique<FileLoggerFactory>();
    auto logger = f->createLogger();
    logger->write("hello factory method");

    f = std::make_unique<NetworkLoggerFactory>();
    f->createLogger()->write("hello over network");
    return 0;
}
