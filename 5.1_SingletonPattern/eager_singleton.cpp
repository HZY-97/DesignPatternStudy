// 1. 饿汉式单例 (Eager Initialization)
// ================================================================
// 特点：
//   - 在程序启动阶段（main 执行前）就完成实例化。
//   - 由 C++ 静态初始化保证线程安全。
//   - 缺点：无论是否使用都会创建；多个单例之间初始化顺序不可控。
// ================================================================

#include <iostream>
#include <string>

class EagerSingleton {
public:
    static EagerSingleton& getInstance() {
        return instance_;
    }

    void setData(const std::string& data) {
        data_ = data;
    }
    const std::string& getData() const {
        return data_;
    }

    EagerSingleton(const EagerSingleton&) = delete;
    EagerSingleton& operator=(const EagerSingleton&) = delete;

private:
    EagerSingleton() = default;
    ~EagerSingleton() = default;

    std::string data_ = "Eager-Default";
    static EagerSingleton instance_;  // 饿汉式: 类外定义, 程序启动时即构造
};

// 类外静态成员定义
EagerSingleton EagerSingleton::instance_;

int main() {
    std::cout << "===== Eager Singleton =====\n";
    std::cout << "[Eager] address = " << &EagerSingleton::getInstance() << "\n";
    EagerSingleton::getInstance().setData("configured by main");
    std::cout << "[Eager] data    = " << EagerSingleton::getInstance().getData()
              << "\n";
    return 0;
}
