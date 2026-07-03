// 2. 流式 Builder (Fluent Builder)
// ================================================================
// 特点：把 buildXxx 函数返回 *this，实现链式调用。
// 适用：参数较多、但构造顺序无关的场景。
// ================================================================

#include <iostream>
#include <map>
#include <string>

class HttpRequest {
public:
    HttpRequest& url(const std::string& u) {
        url_ = u;
        return *this;
    }
    HttpRequest& method(const std::string& m) {
        method_ = m;
        return *this;
    }
    HttpRequest& header(const std::string& k, const std::string& v) {
        headers_[k] = v;
        return *this;
    }
    HttpRequest& body(const std::string& b) {
        body_ = b;
        return *this;
    }
    HttpRequest& timeout(int s) {
        timeout_ = s;
        return *this;
    }

    void show() const {
        std::cout << method_ << " " << url_ << "\n";
        std::cout << "Headers:\n";
        for (auto& [k, v] : headers_)
            std::cout << "  " << k << ": " << v << "\n";
        std::cout << "Body: " << body_ << "\n";
        std::cout << "Timeout: " << timeout_ << "s\n";
    }

private:
    std::string url_;
    std::string method_ = "GET";
    std::string body_;
    int timeout_ = 30;
    std::map<std::string, std::string> headers_;
};

int main() {
    std::cout << "===== Fluent Builder =====\n";
    HttpRequest req;
    req.url("https://api.example.com/users")
        .method("POST")
        .header("Content-Type", "application/json")
        .header("Authorization", "Bearer xxx")
        .body(R"({"name":"Alice"})")
        .timeout(10)
        .show();
    return 0;
}
