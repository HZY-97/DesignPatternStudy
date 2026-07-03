// 3. 双重检查锁定 (Double-Checked Locking)
// ================================================================
// 特点：
//   - 兼顾性能（已存在时不上锁）和线程安全。
//   - 需 std::atomic + memory order 防止指令重排。
//   - 复杂度高，现代 C++ 建议直接用 Meyers' Singleton。
// ================================================================

#include <atomic>
#include <iostream>
#include <mutex>
#include <string>

class DCLSingleton {
public:
    static DCLSingleton* getInstance() {
        DCLSingleton* tmp = instance_.load(std::memory_order_acquire);
        if (tmp == nullptr) {
            std::lock_guard<std::mutex> lock(mtx_);
            tmp = instance_.load(std::memory_order_relaxed);
            if (tmp == nullptr) {
                tmp = new DCLSingleton();
                instance_.store(tmp, std::memory_order_release);
            }
        }
        return tmp;
    }

    void setData(const std::string& d) {
        data_ = d;
    }
    const std::string& getData() const {
        return data_;
    }

    DCLSingleton(const DCLSingleton&) = delete;
    DCLSingleton& operator=(const DCLSingleton&) = delete;

private:
    DCLSingleton() = default;
    ~DCLSingleton() = default;

    std::string data_ = "DCL-Default";
    static std::atomic<DCLSingleton*> instance_;
    static std::mutex mtx_;
};

std::atomic<DCLSingleton*> DCLSingleton::instance_(nullptr);
std::mutex DCLSingleton::mtx_;

int main() {
    std::cout << "===== Double-Checked Locking Singleton =====\n";
    std::cout << "[DCL] address = " << DCLSingleton::getInstance() << "\n";
    DCLSingleton::getInstance()->setData("dcl configured");
    std::cout << "[DCL] data    = " << DCLSingleton::getInstance()->getData()
              << "\n";
    return 0;
}
