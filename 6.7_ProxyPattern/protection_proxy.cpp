// 2. 保护代理 (Protection Proxy) - 访问控制
// ================================================================
// 用途：在调用真实对象前检查调用方权限。
// ================================================================

#include <iostream>
#include <memory>
#include <string>

class Secret {
public:
    explicit Secret(std::string s) : data_(std::move(s)) {
    }
    void read() const {
        std::cout << "Secret: " << data_ << "\n";
    }

private:
    std::string data_;
};

class SecretProxy {
public:
    explicit SecretProxy(std::string s) : data_(std::move(s)) {
    }

    // 任何人都能"知道"有数据, 但只有 admin 能读
    void read(const std::string& role) {
        if (role == "admin") {
            if (!real_)
                real_ = std::make_unique<Secret>(data_);
            real_->read();
        } else {
            std::cout << "[Proxy] access denied for role '" << role << "'\n";
        }
    }

private:
    std::string data_;
    std::unique_ptr<Secret> real_;
};

int main() {
    std::cout << "===== Protection Proxy =====\n";
    SecretProxy sp("42");
    sp.read("guest");
    sp.read("admin");
    sp.read("admin");
    return 0;
}
