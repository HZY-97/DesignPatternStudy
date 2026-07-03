// 1. 经典 Builder (GoF, 带 Director)
// ================================================================
// 角色：
//   - Product         复杂产品
//   - Builder         抽象构造者，定义构造步骤
//   - ConcreteBuilder 具体构造者，实现步骤并提供产品
//   - Director        指挥者，按固定流程调用 Builder
// 适用：构造过程稳定，但产品由不同 Builder 表达。
// ================================================================

#include <iostream>
#include <memory>
#include <string>
#include <vector>

// ---------------- Product: 一份套餐 ----------------
class Meal {
public:
    void setBurger(const std::string& s) {
        burger_ = s;
    }
    void setDrink(const std::string& s) {
        drink_ = s;
    }
    void setSide(const std::string& s) {
        side_ = s;
    }
    void setDessert(const std::string& s) {
        dessert_ = s;
    }

    void show() const {
        std::cout << "Meal: " << burger_ << " + " << drink_ << " + " << side_
                  << " + " << dessert_ << "\n";
    }

private:
    std::string burger_;
    std::string drink_;
    std::string side_;
    std::string dessert_;
};

// ---------------- Abstract Builder ----------------
class MealBuilder {
public:
    virtual ~MealBuilder() = default;
    virtual void buildBurger() = 0;
    virtual void buildDrink() = 0;
    virtual void buildSide() = 0;
    virtual void buildDessert() = 0;
    virtual std::unique_ptr<Meal> getMeal() = 0;
};

// ---------------- Concrete Builders ----------------
class AdultMealBuilder : public MealBuilder {
public:
    AdultMealBuilder() {
        meal_ = std::make_unique<Meal>();
    }
    void buildBurger() override {
        meal_->setBurger("BeefBurger");
    }
    void buildDrink() override {
        meal_->setDrink("Coke");
    }
    void buildSide() override {
        meal_->setSide("Fries");
    }
    void buildDessert() override {
        meal_->setDessert("IceCream");
    }
    std::unique_ptr<Meal> getMeal() override {
        return std::move(meal_);
    }

private:
    std::unique_ptr<Meal> meal_;
};

class ChildMealBuilder : public MealBuilder {
public:
    ChildMealBuilder() {
        meal_ = std::make_unique<Meal>();
    }
    void buildBurger() override {
        meal_->setBurger("MiniBurger");
    }
    void buildDrink() override {
        meal_->setDrink("Juice");
    }
    void buildSide() override {
        meal_->setSide("Salad");
    }
    void buildDessert() override {
        meal_->setDessert("Cookie");
    }
    std::unique_ptr<Meal> getMeal() override {
        return std::move(meal_);
    }

private:
    std::unique_ptr<Meal> meal_;
};

// ---------------- Director ----------------
class Director {
public:
    void construct(MealBuilder& b) {
        b.buildBurger();
        b.buildDrink();
        b.buildSide();
        b.buildDessert();
    }
};

int main() {
    std::cout << "===== Classic Builder (with Director) =====\n";
    Director d;
    AdultMealBuilder adult;
    d.construct(adult);
    adult.getMeal()->show();

    ChildMealBuilder child;
    d.construct(child);
    child.getMeal()->show();
    return 0;
}
