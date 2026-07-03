// 4. Meyers' Singleton (C++11 静态局部变量, 强烈推荐)
// ================================================================
// 特点：
//   - 函数内 static 变量由 C++11 标准保证线程安全初始化。
//   - 写法最简洁，性能也几乎最优。
//   - 现代 C++ 实现单例的事实标准。
// ================================================================

#include <iostream>
#include <string>

class MeyersSingleton {
public:
    static MeyersSingleton& getInstance() {
        static MeyersSingleton instance;  // C++11 起线程安全
        return instance;
    }

    void setData(const std::string& d) {
        data_ = d;
    }
    const std::string& getData() const {
        return data_;
    }

    MeyersSingleton(const MeyersSingleton&) = delete;
    MeyersSingleton& operator=(const MeyersSingleton&) = delete;

private:
    MeyersSingleton() = default;
    ~MeyersSingleton() = default;
    std::string data_ = "Meyers-Default";
};

int main() {
    std::cout << "===== Meyers' Singleton (Recommended) =====\n";
    std::cout << "[Meyers] address = " << &MeyersSingleton::getInstance() << "\n";
    MeyersSingleton::getInstance().setData("meyers configured");
    std::cout << "[Meyers] data    = "
              << MeyersSingleton::getInstance().getData() << "\n";
    return 0;
}
