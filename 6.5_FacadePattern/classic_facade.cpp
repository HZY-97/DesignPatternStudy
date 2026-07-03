// Facade 设计模式
// ================================================================
// 意图：为子系统中的一组接口提供一个一致的、更高层次的入口。
// 适用：复杂子系统对外提供简单接口（编译系统、订单系统）。
// 优点：解耦客户端与子系统；分层。
// ================================================================

#include <iostream>
#include <memory>
#include <string>

// ---------------- 复杂子系统 ----------------
class CPU {
public:
    void freeze() {
        std::cout << "CPU: freeze\n";
    }
    void jump(long) {
        std::cout << "CPU: jump\n";
    }
    void execute() {
        std::cout << "CPU: execute\n";
    }
};
class Memory {
public:
    void load(long, const std::string& data) {
        std::cout << "Memory: load " << data << "\n";
    }
};
class Disk {
public:
    std::string read(long, int size) {
        std::cout << "Disk: read " << size << " bytes\n";
        return "BOOT_DATA";
    }
};

// ---------------- Facade ----------------
class Computer {
public:
    void start() {
        cpu_.freeze();
        auto boot = disk_.read(0, 1024);
        memory_.load(0x0, boot);
        cpu_.jump(0x0);
        cpu_.execute();
    }

private:
    CPU cpu_;
    Memory memory_;
    Disk disk_;
};

int main() {
    std::cout << "===== Facade =====\n";
    Computer c;
    c.start();  // 一行调用, 内部完成启动流程
    return 0;
}
