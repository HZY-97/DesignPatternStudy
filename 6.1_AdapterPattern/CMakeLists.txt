# Adapter 设计模式
# 1) class_adapter   - 类适配器（多继承 Adaptee + 目标接口）
# 2) object_adapter  - 对象适配器（组合 Adaptee，更常用）

add_executable(adapter_class    class_adapter.cpp)
add_executable(adapter_object   object_adapter.cpp)
