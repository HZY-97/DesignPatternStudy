# Singleton 设计模式
# 演示单例模式的多种实现方式
# 每个变形成立独立可执行, 可单独运行

add_executable(singleton_eager   eager_singleton.cpp)
add_executable(singleton_lazy    lazy_singleton.cpp)
add_executable(singleton_dcl     dcl_singleton.cpp)
add_executable(singleton_meyers  meyers_singleton.cpp)
add_executable(singleton_crtp    crtp_singleton.cpp)
