// Flyweight 设计模式
// ================================================================
// 意图：运用共享技术有效地支持大量细粒度的对象。
// 关键：分离"内部状态"（共享、不变）和"外部状态"（每个对象不同）。
// 适用：字符 / 棋子 / 粒子系统中存在海量相似对象。
// ================================================================

#include <iostream>
#include <memory>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

// ---------------- Flyweight (内部状态：key) ----------------
class TreeType {
public:
    TreeType(std::string name, std::string color)
        : name_(std::move(name)), color_(std::move(color)) {
    }
    void draw(int x, int y) const {  // 外部状态 x,y 由调用方传入
        std::cout << "Draw " << color_ << " " << name_ << " at (" << x << ","
                  << y << ")\n";
    }

private:
    std::string name_;
    std::string color_;
};

// ---------------- FlyweightFactory ----------------
class TreeFactory {
public:
    static TreeFactory& instance() {
        static TreeFactory inst;
        return inst;
    }
    std::shared_ptr<TreeType> getTreeType(const std::string& name,
                                          const std::string& color) {
        std::string key = name + ":" + color;
        auto it = pool_.find(key);
        if (it == pool_.end()) {
            auto t = std::make_shared<TreeType>(name, color);
            pool_[key] = t;
            return t;
        }
        return it->second;
    }
    size_t size() const {
        return pool_.size();
    }

private:
    std::unordered_map<std::string, std::shared_ptr<TreeType>> pool_;
};

// ---------------- 客户端 ----------------
struct Tree {
    int x, y;
    std::shared_ptr<TreeType> type;
};

int main() {
    std::cout << "===== Flyweight =====\n";
    auto& f = TreeFactory::instance();
    std::vector<Tree> forest;
    for (int i = 0; i < 5; ++i)
        forest.push_back({i, i, f.getTreeType("Oak", "Green")});
    for (int i = 0; i < 3; ++i)
        forest.push_back({i, 10, f.getTreeType("Pine", "DarkGreen")});

    for (auto& t : forest)
        t.type->draw(t.x, t.y);
    std::cout << "Distinct TreeType in pool: " << f.size() << "\n";
    return 0;
}
