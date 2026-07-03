// Mediator 设计模式
// ================================================================
// 意图：用一个中介对象来封装一系列对象交互。中介使各对象不需要显式相互引用。
// 适用：GUI 控件联动、聊天室、机场调度。
// 优点：减少对象间直接耦合，集中控制。
// ================================================================

#include <iostream>
#include <memory>
#include <string>
#include <vector>

class Colleague;
class Mediator {
public:
    virtual ~Mediator() = default;
    virtual void broadcast(const std::string& from, const std::string& msg) = 0;
    virtual void register_(Colleague* c) = 0;
};

class Colleague {
public:
    explicit Colleague(Mediator& m, std::string n)
        : mediator_(m), name_(std::move(n)) {
        mediator_.register_(this);
    }
    const std::string& name() const {
        return name_;
    }
    void send(const std::string& msg) {
        mediator_.broadcast(name_, msg);
    }
    virtual void receive(const std::string& from, const std::string& msg) = 0;
    virtual ~Colleague() = default;

protected:
    Mediator& mediator_;
    std::string name_;
};

class ChatRoom : public Mediator {
public:
    void register_(Colleague* c) override {
        members_.push_back(c);
    }
    void broadcast(const std::string& from, const std::string& msg) override {
        for (auto* m : members_) {
            if (m->name() != from)
                m->receive(from, msg);
        }
    }

private:
    std::vector<Colleague*> members_;
};

class User : public Colleague {
public:
    User(Mediator& m, std::string n) : Colleague(m, std::move(n)) {
    }
    void receive(const std::string& from, const std::string& msg) override {
        std::cout << "[" << name() << " recv from " << from << "] " << msg
                  << "\n";
    }
};

int main() {
    std::cout << "===== Mediator (ChatRoom) =====\n";
    ChatRoom room;
    User alice(room, "Alice");
    User bob(room, "Bob");
    User carol(room, "Carol");
    alice.send("Hi, all!");
    bob.send("Hello Alice");
    return 0;
}
