// 3. 抽象工厂 (Abstract Factory)
// ================================================================
// 意图：提供一个创建一系列相关或相互依赖对象的接口，而无需指定它们具体的类。
// 适用场景：UI 主题（按钮+文本框+滚动条一组），跨平台 UI 库。
// 优点：保证产品族的一致性；便于切换产品族。
// 缺点：扩展产品族困难（需要修改抽象工厂接口）。
// ================================================================

#include <iostream>
#include <memory>
#include <string>

// 抽象产品：按钮
class Button {
public:
    virtual ~Button() = default;
    virtual void render() = 0;
};
// 抽象产品：文本框
class TextBox {
public:
    virtual ~TextBox() = default;
    virtual void render() = 0;
};

// 浅色主题
class LightButton : public Button {
public:
    void render() override {
        std::cout << "Light Button\n";
    }
};
class LightTextBox : public TextBox {
public:
    void render() override {
        std::cout << "Light TextBox\n";
    }
};

// 深色主题
class DarkButton : public Button {
public:
    void render() override {
        std::cout << "Dark  Button\n";
    }
};
class DarkTextBox : public TextBox {
public:
    void render() override {
        std::cout << "Dark  TextBox\n";
    }
};

// 抽象工厂
class UIFactory {
public:
    virtual ~UIFactory() = default;
    virtual std::unique_ptr<Button> createButton() = 0;
    virtual std::unique_ptr<TextBox> createTextBox() = 0;
};

class LightUIFactory : public UIFactory {
public:
    std::unique_ptr<Button> createButton() override {
        return std::make_unique<LightButton>();
    }
    std::unique_ptr<TextBox> createTextBox() override {
        return std::make_unique<LightTextBox>();
    }
};
class DarkUIFactory : public UIFactory {
public:
    std::unique_ptr<Button> createButton() override {
        return std::make_unique<DarkButton>();
    }
    std::unique_ptr<TextBox> createTextBox() override {
        return std::make_unique<DarkTextBox>();
    }
};

// 客户端：只依赖抽象
void renderUI(UIFactory& f) {
    auto b = f.createButton();
    auto t = f.createTextBox();
    b->render();
    t->render();
}

int main() {
    std::cout << "===== Abstract Factory =====\n";
    LightUIFactory light;
    renderUI(light);
    DarkUIFactory dark;
    renderUI(dark);
    return 0;
}
