// Observer 设计模式 (现代版: signal/slot 风格)
// ================================================================
// 特点：使用 std::function + 任意可调用对象订阅, 无需定义 Observer 接口。
// 适用：现代 C++ 内部消息分发、轻量事件总线。
// ================================================================

#include <algorithm>
#include <functional>
#include <iostream>
#include <string>
#include <vector>

template <typename... Args>
class Signal {
public:
    using Slot = std::function<void(Args...)>;

    // 返回一个 token (int id), 调用方用其解订阅
    int connect(Slot s) {
        int id = nextId_++;
        slots_.emplace_back(id, std::move(s));
        return id;
    }
    void disconnect(int id) {
        slots_.erase(std::remove_if(slots_.begin(), slots_.end(),
                                    [id](auto& p) { return p.first == id; }),
                     slots_.end());
    }
    void emit(Args... args) {
        for (auto& [_, s] : slots_)
            s(args...);
    }

private:
    std::vector<std::pair<int, Slot>> slots_;
    int nextId_ = 0;
};

int main() {
    std::cout << "===== Observer (Modern Signal/Slot) =====\n";
    Signal<const std::string&> sig;

    int id1 = sig.connect(
        [](const std::string& m) { std::cout << "Slot1 got: " << m << "\n"; });
    int id2 = sig.connect(
        [](const std::string& m) { std::cout << "Slot2 got: " << m << "\n"; });
    int id3 = sig.connect(
        [](const std::string& m) { std::cout << "Slot3 got: " << m << "\n"; });

    sig.emit("hello");
    sig.disconnect(id2);
    sig.emit("after unsubscribed slot2");
    (void) id1;
    (void) id3;
    return 0;
}
