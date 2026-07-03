// 3. 现代 C++17 Builder (链式 + 显式 build)
// ================================================================
// 特点：
//   - 用 build() 显式产生最终对象，避免半成品状态被误用。
//   - 可加入类型校验逻辑。
//   - 现代 C++ 中非常常用的写法。
// ================================================================

#include <iostream>
#include <stdexcept>
#include <string>

class Config {
public:
    const std::string& host() const {
        return host_;
    }
    int port() const {
        return port_;
    }
    bool useTLS() const {
        return useTLS_;
    }
    const std::string& user() const {
        return user_;
    }
    const std::string& token() const {
        return token_;
    }

    void show() const {
        std::cout << "Config: " << user_ << "@" << host_ << ":" << port_
                  << (useTLS_ ? " (TLS)" : "") << " token=" << token_ << "\n";
    }

private:
    std::string host_;
    int port_ = 0;
    bool useTLS_ = false;
    std::string user_;
    std::string token_;

    friend class ConfigBuilder;
};

class ConfigBuilder {
public:
    ConfigBuilder& host(const std::string& h) {
        host_ = h;
        return *this;
    }
    ConfigBuilder& port(int p) {
        port_ = p;
        return *this;
    }
    ConfigBuilder& useTLS(bool t) {
        useTLS_ = t;
        return *this;
    }
    ConfigBuilder& user(const std::string& u) {
        user_ = u;
        return *this;
    }
    ConfigBuilder& token(const std::string& t) {
        token_ = t;
        return *this;
    }

    Config build() const {
        if (host_.empty())
            throw std::runtime_error("host required");
        if (port_ <= 0 || port_ > 65535)
            throw std::runtime_error("invalid port");
        if (user_.empty())
            throw std::runtime_error("user required");
        Config c;
        c.host_ = host_;
        c.port_ = port_;
        c.useTLS_ = useTLS_;
        c.user_ = user_;
        c.token_ = token_;
        return c;
    }

private:
    std::string host_;
    int port_ = 0;
    bool useTLS_ = false;
    std::string user_;
    std::string token_;
};

int main() {
    std::cout << "===== Modern Builder (C++17) =====\n";
    auto c = ConfigBuilder()
                 .host("api.example.com")
                 .port(443)
                 .useTLS(true)
                 .user("alice")
                 .token("tk_xxx")
                 .build();
    c.show();
    return 0;
}
