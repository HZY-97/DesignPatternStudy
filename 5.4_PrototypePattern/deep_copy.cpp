// 2. 原型模式 - 深拷贝
// ================================================================
// 特点：
//   - 显式 clone()，在内部 deep-copy 指针/资源。
//   - 修改副本不会影响原对象（安全）。
// ================================================================

#include <iostream>
#include <memory>
#include <string>

class Sheep {
public:
    Sheep(std::string n, int a)
        : name_(std::move(n)),
          age_(a),
          wool_(std::make_shared<std::string>("white")) {
    }
    std::shared_ptr<Sheep> clone() const {
        auto s = std::make_shared<Sheep>(name_, age_);  // 先创建独立空对象
        s->wool_ = std::make_shared<std::string>(*wool_);  // 再深拷贝资源
        return s;
    }
    void show(const std::string& tag) const {
        std::cout << tag << ": name=" << name_ << " age=" << age_
                  << " wool=" << *wool_ << " wool@=" << wool_.get() << "\n";
    }
    void setWool(const std::string& w) {
        *wool_ = w;
    }

    std::string name_;
    int age_;
    std::shared_ptr<std::string> wool_;
};

int main() {
    std::cout << "===== Prototype (Deep Copy) =====\n";
    auto dolly = std::make_shared<Sheep>("Dolly", 5);
    dolly->show("original");
    auto copy = dolly->clone();
    copy->show("copy   ");
    copy->setWool("black");
    dolly->show("original");  // 不受影响
    copy->show("copy   ");
    return 0;
}
