// 1. 简单工厂 (Simple Factory)
// ================================================================
// 说明：简单工厂不是 GoF 23 中的一员，但因为常见且简单，被广泛讨论。
// 优点：客户端只需传一个参数即可获得对应产品，封装了创建细节。
// 缺点：增加新产品需要修改工厂类（违反开闭原则）。
// ================================================================

#include <iostream>
#include <memory>
#include <string>

// 抽象产品
class Shape {
public:
    virtual ~Shape() = default;
    virtual void draw() const = 0;
};

// 具体产品
class Circle : public Shape {
public:
    void draw() const override {
        std::cout << "Draw Circle\n";
    }
};
class Rectangle : public Shape {
public:
    void draw() const override {
        std::cout << "Draw Rectangle\n";
    }
};
class Triangle : public Shape {
public:
    void draw() const override {
        std::cout << "Draw Triangle\n";
    }
};

// 简单工厂
class ShapeFactory {
public:
    enum class Type { Circle, Rectangle, Triangle };

    static std::unique_ptr<Shape> create(Type t) {
        switch (t) {
            case Type::Circle:
                return std::make_unique<Circle>();
            case Type::Rectangle:
                return std::make_unique<Rectangle>();
            case Type::Triangle:
                return std::make_unique<Triangle>();
        }
        return nullptr;
    }
};

int main() {
    std::cout << "===== Simple Factory =====\n";
    auto c = ShapeFactory::create(ShapeFactory::Type::Circle);
    auto r = ShapeFactory::create(ShapeFactory::Type::Rectangle);
    auto t = ShapeFactory::create(ShapeFactory::Type::Triangle);
    c->draw();
    r->draw();
    t->draw();
    return 0;
}
