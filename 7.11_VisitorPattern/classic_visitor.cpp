// Visitor 设计模式 (经典版)
// ================================================================
// 意图：在不改变各元素类的前提下, 定义作用于这些元素的新操作。
// 关键：双重分派 - Element::accept(Visitor&) -> Visitor::visit(ConcreteElement&)
// 适用：编译器 AST、对象结构上的多种操作。
// 缺点：难以增加新的 Element 类型（要改所有 Visitor）。
// ================================================================

#include <iostream>
#include <memory>
#include <string>
#include <vector>

class Circle;
class Rect;
class Visitor {
public:
    virtual ~Visitor() = default;
    virtual void visit(Circle& c) = 0;
    virtual void visit(Rect& r) = 0;
};

class Shape {
public:
    virtual ~Shape() = default;
    virtual void accept(Visitor& v) = 0;
};

class Circle : public Shape {
public:
    explicit Circle(double r) : r_(r) {
    }
    void accept(Visitor& v) override {
        v.visit(*this);
    }
    double r() const {
        return r_;
    }

private:
    double r_;
};
class Rect : public Shape {
public:
    Rect(double w, double h) : w_(w), h_(h) {
    }
    void accept(Visitor& v) override {
        v.visit(*this);
    }
    double w() const {
        return w_;
    }
    double h() const {
        return h_;
    }

private:
    double w_, h_;
};

// 具体 Visitor: 计算面积
class AreaVisitor : public Visitor {
public:
    double total = 0.0;
    void visit(Circle& c) override {
        total += 3.14159 * c.r() * c.r();
    }
    void visit(Rect& r) override {
        total += r.w() * r.h();
    }
};

int main() {
    std::cout << "===== Visitor (Classic) =====\n";
    std::vector<std::unique_ptr<Shape>> shapes;
    shapes.push_back(std::make_unique<Circle>(2.0));
    shapes.push_back(std::make_unique<Rect>(3.0, 4.0));
    AreaVisitor av;
    for (auto& s : shapes)
        s->accept(av);
    std::cout << "Total area = " << av.total << "\n";
    return 0;
}
