// Object Pool 设计模式
// ================================================================
// 意图：管理一组已创建好的对象, 反复借用/归还, 避免频繁 new/delete。
// 适用：数据库连接池、线程池、网络 socket 池。
// ================================================================

#include <iostream>
#include <memory>
#include <queue>
#include <string>

class Connection {
public:
    explicit Connection(int id) : id_(id) {
    }
    int id() const {
        return id_;
    }
    void use() {
        std::cout << "using conn " << id_ << "\n";
    }

private:
    int id_;
};

class ConnectionPool {
public:
    explicit ConnectionPool(size_t size) {
        for (size_t i = 0; i < size; ++i) {
            pool_.push(std::make_unique<Connection>(static_cast<int>(i)));
        }
    }
    std::unique_ptr<Connection> acquire() {
        if (pool_.empty())
            return nullptr;
        auto c = std::move(pool_.front());
        pool_.pop();
        return c;
    }
    void release(std::unique_ptr<Connection> c) {
        if (c)
            pool_.push(std::move(c));
    }

private:
    std::queue<std::unique_ptr<Connection>> pool_;
};

int main() {
    std::cout << "===== Object Pool =====\n";
    ConnectionPool pool(3);
    auto a = pool.acquire();
    auto b = pool.acquire();
    a->use();
    b->use();
    pool.release(std::move(a));
    auto c = pool.acquire();
    c->use();
    return 0;
}
