// 1. 虚代理 (Virtual Proxy) - 延迟加载
// ================================================================
// 用途：只有真正使用时才创建开销大的真实对象。
// ================================================================

#include <iostream>
#include <memory>
#include <string>

class Image {
public:
    virtual ~Image() = default;
    virtual void display() = 0;
};

class BigImage : public Image {
public:
    explicit BigImage(const std::string& p) : path_(p) {
        std::cout << "[BigImage] loading " << path_ << " from disk (heavy)...\n";
    }
    void display() override {
        std::cout << "[BigImage] display " << path_ << "\n";
    }

private:
    std::string path_;
};

class LazyImageProxy : public Image {
public:
    explicit LazyImageProxy(std::string p) : path_(std::move(p)) {
    }
    void display() override {
        if (!real_)
            real_ = std::make_unique<BigImage>(path_);
        real_->display();
    }

private:
    std::string path_;
    std::unique_ptr<BigImage> real_;
};

int main() {
    std::cout << "===== Virtual Proxy (Lazy Load) =====\n";
    auto img = std::make_unique<LazyImageProxy>("huge_photo.jpg");
    std::cout << "Proxy created, no real image loaded yet.\n";
    img->display();
    img->display();
    return 0;
}
