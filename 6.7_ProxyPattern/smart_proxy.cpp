// 4. 智能代理 (Smart Pointer Proxy) - 引用计数 + 访问计数
// ================================================================
// 用途：shared_ptr 风格，统计引用计数、访问次数等。
// ================================================================

#include <iostream>
#include <memory>
#include <string>

class Resource {
public:
    explicit Resource(std::string n) : name_(std::move(n)) {
        std::cout << "[Resource] constructed " << name_ << "\n";
    }
    ~Resource() {
        std::cout << "[Resource] destroyed " << name_ << "\n";
    }
    void use() {
        ++useCount_;
        std::cout << "[Resource] used " << name_ << " (count=" << useCount_
                  << ")\n";
    }

private:
    std::string name_;
    int useCount_ = 0;
};

class SmartProxy {
public:
    explicit SmartProxy(std::string n)
        : res_(std::make_shared<Resource>(std::move(n))) {
    }

    // 复制时共享底层资源, 引用计数+1
    SmartProxy(const SmartProxy&) = default;
    SmartProxy& operator=(const SmartProxy&) = default;

    void use() {
        std::cout << "[Proxy] ref_count=" << res_.use_count() << "\n";
        res_->use();
    }

private:
    std::shared_ptr<Resource> res_;
};

int main() {
    std::cout << "===== Smart Proxy =====\n";
    SmartProxy a("doc-1");
    SmartProxy b = a;  // 共享
    a.use();
    b.use();
    b.use();
    return 0;
}
