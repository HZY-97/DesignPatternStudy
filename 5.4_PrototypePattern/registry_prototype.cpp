// 3. 原型注册表 (Prototype Registry)
// ================================================================
// 特点：
//   - 在工厂中保存一系列"原型"实例。
//   - 创建新对象时，克隆指定原型的副本并按需定制。
//   - 适合"配置档"场景（例如游戏中的敌人、关卡）。
// ================================================================

#include <iostream>
#include <memory>
#include <string>
#include <unordered_map>

class Monster {
public:
    Monster(std::string n, int hp, int atk)
        : name_(std::move(n)), hp_(hp), atk_(atk) {
    }

    std::unique_ptr<Monster> clone() const {
        return std::make_unique<Monster>(*this);
    }
    void show(const std::string& tag) const {
        std::cout << tag << ": " << name_ << " hp=" << hp_ << " atk=" << atk_
                  << "\n";
    }

    std::string name_;
    int hp_;
    int atk_;
};

class MonsterRegistry {
public:
    void registerPrototype(const std::string& key, std::unique_ptr<Monster> m) {
        prototypes_[key] = std::move(m);
    }
    std::unique_ptr<Monster> create(const std::string& key) {
        auto it = prototypes_.find(key);
        if (it == prototypes_.end())
            return nullptr;
        return it->second->clone();
    }

private:
    std::unordered_map<std::string, std::unique_ptr<Monster>> prototypes_;
};

int main() {
    std::cout << "===== Prototype Registry =====\n";
    MonsterRegistry reg;
    reg.registerPrototype("goblin", std::make_unique<Monster>("Goblin", 30, 5));
    reg.registerPrototype("dragon", std::make_unique<Monster>("Dragon", 500, 50));

    auto g1 = reg.create("goblin");
    g1->show("goblin#1");
    auto g2 = reg.create("goblin");
    g2->name_ = "Goblin Elite";
    g2->show("goblin#2");
    auto d = reg.create("dragon");
    d->show("dragon#1");
    return 0;
}
