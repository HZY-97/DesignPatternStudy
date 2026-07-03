// 3. 远程代理 (Remote Proxy) - 模拟
// ================================================================
// 用途：客户端像访问本地对象一样访问远程对象。
// 真实场景：RPC、gRPC、Corba、Java RMI、CORBA。
// 本例用本地 socket 模拟。
// ================================================================

#include <iostream>
#include <memory>
#include <string>

// 抽象接口
class IRemoteService {
public:
    virtual ~IRemoteService() = default;
    virtual std::string call(const std::string& req) = 0;
};

// "服务端" 实现
class RealRemoteService : public IRemoteService {
public:
    std::string call(const std::string& req) override {
        // 真实场景会通过 socket/RPC 调用
        std::cout << "  [Server] received: " << req << "\n";
        return "ack: " + req;
    }
};

// "客户端" 代理
class RemoteProxy : public IRemoteService {
public:
    std::string call(const std::string& req) override {
        std::cout << "[Proxy] serializing request: " << req << "\n";
        // 序列化 -> 发送 -> 反序列化
        std::string response = real_.call(req);
        std::cout << "[Proxy] received response: " << response << "\n";
        return response;
    }

private:
    RealRemoteService real_;
};

int main() {
    std::cout << "===== Remote Proxy (simulated) =====\n";
    std::unique_ptr<IRemoteService> svc = std::make_unique<RemoteProxy>();
    svc->call("hello");
    return 0;
}
