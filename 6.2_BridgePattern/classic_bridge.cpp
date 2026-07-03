// Bridge 设计模式
// ================================================================
// 意图：将抽象部分与实现部分分离，使它们都可以独立变化。
// 关键点：组合 (HAS-A) 而不是继承 (IS-A)。
// 适用：类存在两个独立变化的维度（如 形状 × 渲染器、消息 × 渠道）。
// ================================================================

#include <iostream>
#include <memory>
#include <string>

// ---------------- Implementor ----------------
class Renderer {
public:
    virtual ~Renderer() = default;
    virtual void renderCircle(float x, float y, float r) = 0;
};
class OpenGLRenderer : public Renderer {
public:
    void renderCircle(float x, float y, float r) override {
        std::cout << "OpenGL: circle @(" << x << "," << y << ") r=" << r << "\n";
    }
};
class VulkanRenderer : public Renderer {
public:
    void renderCircle(float x, float y, float r) override {
        std::cout << "Vulkan: circle @(" << x << "," << y << ") r=" << r << "\n";
    }
};

// ---------------- Abstraction ----------------
class Shape {
public:
    explicit Shape(std::unique_ptr<Renderer> r) : renderer_(std::move(r)) {
    }
    virtual ~Shape() = default;
    virtual void draw() = 0;

protected:
    std::unique_ptr<Renderer> renderer_;
};

class Circle : public Shape {
public:
    Circle(std::unique_ptr<Renderer> r, float x, float y, float rad)
        : Shape(std::move(r)), x_(x), y_(y), r_(rad) {
    }
    void draw() override {
        renderer_->renderCircle(x_, y_, r_);
    }

private:
    float x_, y_, r_;
};

int main() {
    std::cout << "===== Bridge =====\n";
    Circle c1(std::make_unique<OpenGLRenderer>(), 1.0f, 2.0f, 0.5f);
    Circle c2(std::make_unique<VulkanRenderer>(), 3.0f, 4.0f, 1.5f);
    c1.draw();
    c2.draw();
    return 0;
}
