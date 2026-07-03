// 1. 原型模式 - 浅拷贝
// ================================================================
// 特点：
//   - 编译器生成的拷贝构造 / 拷贝赋值。
//   - 共享指针成员，浅拷贝只复制指针（指向同一块资源）。
//   - 修改副本会影响原对象。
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
        return std::make_shared<Sheep>(*this);  // 默认拷贝 = 浅拷贝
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
    std::cout << "===== Prototype (Shallow Copy) =====\n";
    auto dolly = std::make_shared<Sheep>("Dolly", 5);
    dolly->show("original");
    auto copy = dolly->clone();
    copy->show("copy   ");
    copy->setWool("black");
    dolly->show("original");  // 也被影响
    copy->show("copy   ");
    return 0;
}
