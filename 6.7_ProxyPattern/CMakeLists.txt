# Proxy 设计模式
# 1) virtual_proxy     - 虚代理：延迟加载大对象
# 2) protection_proxy  - 保护代理：控制访问权限
# 3) remote_proxy      - 远程代理：模拟访问远程对象
# 4) smart_proxy       - 智能代理：std::shared_ptr 风格引用计数

add_executable(proxy_virtual        virtual_proxy.cpp)
add_executable(proxy_protection     protection_proxy.cpp)
add_executable(proxy_remote         remote_proxy.cpp)
add_executable(proxy_smart          smart_proxy.cpp)
