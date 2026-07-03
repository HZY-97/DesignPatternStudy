// 5. 模板单例基类 (CRTP 通用模式)
// ================================================================
// 特点：
//   - 通过 CRTP 让任何类继承 Singleton<T> 即可成为单例。
//   - 复用 Meyers 单例的线程安全初始化逻辑。
//   - 适合需要让多个类成为单例的工程。
// ================================================================

#include <iostream>
#include <string>

template <typename T>
class Singleton {
public:
    static T& getInstance() {
        static T instance;
        return instance;
    }

    Singleton(const Singleton&) = delete;
    Singleton& operator=(const Singleton&) = delete;

protected:
    Singleton() = default;
    ~Singleton() = default;
};

// 使用示例
class Logger : public Singleton<Logger> {
    friend class Singleton<Logger>;

public:
    void log(const std::string& msg) {
        std::cout << "[LOG] " << msg << "\n";
    }

private:
    Logger() = default;
};

class AppConfig : public Singleton<AppConfig> {
    friend class Singleton<AppConfig>;

public:
    void set(const std::string& k, const std::string& v) {
        data_[k] = v;
    }
    std::string get(const std::string& k) const {
        return data_.count(k) ? data_.at(k) : "";
    }

private:
    AppConfig() = default;
    std::map<std::string, std::string> data_;
};

#include <map>
void run_template() {
    std::cout << "[Template Singleton]\n";
    Logger::getInstance().log("Hello from logger");
    AppConfig::getInstance().set("version", "1.0.0");
    std::cout << "config.version = " << AppConfig::getInstance().get("version")
              << "\n\n";
}
