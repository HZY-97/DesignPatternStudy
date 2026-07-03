// Repository 设计模式
// ================================================================
// 意图：抽象数据访问层, 用面向对象的方式操作数据, 与底层存储解耦。
// 适用：领域驱动设计 (DDD) 中聚合根的持久化。
// ================================================================

#include <iostream>
#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

struct User {
    int id;
    std::string name;
};

class UserRepository {
public:
    virtual ~UserRepository() = default;
    virtual void save(const User& u) = 0;
    virtual std::shared_ptr<User> findById(int id) = 0;
    virtual std::vector<User> findAll() = 0;
};

// 内存版实现
class InMemoryUserRepository : public UserRepository {
public:
    void save(const User& u) override {
        store_[u.id] = u;
    }
    std::shared_ptr<User> findById(int id) override {
        auto it = store_.find(id);
        if (it == store_.end())
            return nullptr;
        return std::make_shared<User>(it->second);
    }
    std::vector<User> findAll() override {
        std::vector<User> out;
        for (auto& [_, u] : store_)
            out.push_back(u);
        return out;
    }

private:
    std::unordered_map<int, User> store_;
};

// 客户端业务代码
class UserService {
public:
    explicit UserService(std::unique_ptr<UserRepository> r)
        : repo_(std::move(r)) {
    }
    void registerUser(int id, const std::string& name) {
        repo_->save({id, name});
        std::cout << "Saved user " << name << "\n";
    }
    void showAll() {
        for (auto& u : repo_->findAll())
            std::cout << "  #" << u.id << " " << u.name << "\n";
    }

private:
    std::unique_ptr<UserRepository> repo_;
};

int main() {
    std::cout << "===== Repository =====\n";
    auto svc =
        std::make_unique<UserService>(std::make_unique<InMemoryUserRepository>());
    svc->registerUser(1, "Alice");
    svc->registerUser(2, "Bob");
    svc->showAll();
    return 0;
}
