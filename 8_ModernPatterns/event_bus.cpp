// Event Bus (事件总线)
// ================================================================
// 意图：进程内全局事件分发器, 解耦发布者与订阅者。
// 适用：插件系统、跨模块通信、UI 消息。
// ================================================================

#include <algorithm>
#include <functional>
#include <iostream>
#include <string>
#include <vector>

class EventBus {
public:
    using Handler = std::function<void(const std::string&)>;

    static EventBus& instance() {
        static EventBus b;
        return b;
    }

    int subscribe(const std::string& topic, Handler h) {
        int id = ++counter_;
        handlers_[topic].push_back({id, std::move(h)});
        return id;
    }
    void unsubscribe(const std::string& topic, int id) {
        auto& v = handlers_[topic];
        v.erase(std::remove_if(v.begin(), v.end(),
                               [id](auto& p) { return p.first == id; }),
                v.end());
    }
    void publish(const std::string& topic, const std::string& payload) {
        std::cout << "[Bus] publish '" << topic << "' : " << payload << "\n";
        auto it = handlers_.find(topic);
        if (it == handlers_.end())
            return;
        for (auto& [_, h] : it->second)
            h(payload);
    }

private:
    std::unordered_map<std::string, std::vector<std::pair<int, Handler>>> handlers_;
    int counter_ = 0;
};

int main() {
    std::cout << "===== Event Bus =====\n";
    auto& bus = EventBus::instance();
    int idA = bus.subscribe("user.login", [](const std::string& p) {
        std::cout << "  AuthService: login -> " << p << "\n";
    });
    int idB = bus.subscribe("user.login", [](const std::string& p) {
        std::cout << "  AuditService: login -> " << p << "\n";
    });
    int idC = bus.subscribe("user.logout", [](const std::string& p) {
        std::cout << "  AuditService: logout -> " << p << "\n";
    });
    bus.publish("user.login", "alice");
    bus.publish("user.logout", "alice");
    bus.unsubscribe("user.login", idA);
    bus.publish("user.login", "bob");  // 只有一个订阅者
    (void) idB;
    (void) idC;
    return 0;
}
