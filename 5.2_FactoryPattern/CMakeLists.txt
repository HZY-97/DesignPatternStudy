# Factory 家族
# 1) 简单工厂（Simple Factory）  - 不在 GoF 23 中，但常被讨论
# 2) 工厂方法（Factory Method）  - GoF 23
# 3) 抽象工厂（Abstract Factory）- GoF 23

add_executable(factory_simple        simple_factory.cpp)
add_executable(factory_method        method_factory.cpp)
add_executable(factory_abstract      abstract_factory.cpp)
