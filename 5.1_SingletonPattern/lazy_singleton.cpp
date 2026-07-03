// 2. 懒汉式单例 (Lazy Initialization, 非线程安全)
// ================================================================
// 特点：
//   - 第一次调用 getInstance() 时才创建对象。
//   - 非线程安全：多线程下可能创建多个实例。
//   - 仅作教学示例，生产请用 Meyers 或 DCL。
// ================================================================

#include <iostream>
#include <string>

class LazySingleton {
public:
    static LazySingleton* getInstance() {
        if (instance_ == nullptr) {
            instance_ = new LazySingleton();
        }
        return instance_;
    }

    void setData(const std::string& d) {
        data_ = d;
    }
    const std::string& getData() const {
        return data_;
    }

    LazySingleton(const LazySingleton&) = delete;
    LazySingleton& operator=(const LazySingleton&) = delete;

private:
    LazySingleton() = default;
    ~LazySingleton() = default;

    std::string data_ = "Lazy-Default";
    static LazySingleton* instance_;
};

LazySingleton* LazySingleton::instance_ = nullptr;

int main() {
    std::cout << "===== Lazy Singleton (NOT thread-safe) =====\n";
    std::cout << "[Lazy] address = " << LazySingleton::getInstance() << "\n";
    LazySingleton::getInstance()->setData("lazy configured");
    std::cout << "[Lazy] data    = " << LazySingleton::getInstance()->getData()
              << "\n";
    return 0;
}
