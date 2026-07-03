// Visitor 设计模式 (非循环版 Acyclic Visitor)
// ================================================================
// 经典 Visitor 的问题：新增 Element 类型必须修改所有 Visitor。
// 非循环 Visitor 把每个 visit 方法拆到独立的基类,
// Visitor 通过多继承选择自己关心的类型。
// 优点：新增 Element 时, 已有 Visitor 不需要改动。
// 缺点：依赖 dynamic_cast / RTTI。
// ================================================================

#include <iostream>
#include <memory>
#include <string>
#include <vector>

// 前向声明
class Circle;
class Rect;

// 每个具体 Element 都有一个对应的 Visitor 基类
class CircleVisitor {
public:
    virtual ~CircleVisitor() = default;
    virtual void visit(Circle& c) = 0;
};
class RectVisitor {
public:
    virtual ~RectVisitor() = default;
    virtual void visit(Rect& r) = 0;
};

class Shape {
public:
    virtual ~Shape() = default;
    virtual void accept(CircleVisitor& v) {
        (void) v; /* default: ignore */
    }
    virtual void accept(RectVisitor& v) {
        (void) v; /* default: ignore */
    }
};

class Circle : public Shape, public CircleVisitor, public RectVisitor {
public:
    explicit Circle(double r) : r_(r) {
    }
    void accept(CircleVisitor& v) override {
        v.visit(*this);
    }
    void visit(Circle& c) override {
        (void) c;
        std::cout << "self visit Circle r=" << c.r_ << "\n";
    }
    void visit(Rect& r) override {
        (void) r;
    }
    double r() const {
        return r_;
    }

private:
    double r_;
};
class Rect : public Shape, public CircleVisitor, public RectVisitor {
public:
    Rect(double w, double h) : w_(w), h_(h) {
    }
    void accept(RectVisitor& v) override {
        v.visit(*this);
    }
    void visit(Circle& c) override {
        (void) c;
    }
    void visit(Rect& r) override {
        std::cout << "self visit Rect " << r.w_ << "x" << r.h_ << "\n";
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

// 一个只关心 Rect 的新 Visitor, 不需要继承所有 visit 方法
class RectAreaVisitor : public RectVisitor {
public:
    double total = 0.0;
    void visit(Rect& r) override {
        total += r.w() * r.h();
    }
};

int main() {
    std::cout << "===== Visitor (Acyclic) =====\n";
    std::vector<std::unique_ptr<Shape>> shapes;
    shapes.push_back(std::make_unique<Circle>(2.0));
    shapes.push_back(std::make_unique<Rect>(3.0, 4.0));

    RectAreaVisitor rav;
    for (auto& s : shapes)
        s->accept(rav);
    std::cout << "Rect total area = " << rav.total << "\n";
    return 0;
}
