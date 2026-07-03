# Prototype 设计模式
# 1) shallow_copy     - C++ 默认拷贝（浅拷贝）
# 2) deep_copy        - 深拷贝（深克隆）
# 3) prototype_reg    - 原型注册表（用 clone 创建一族对象）

add_executable(prototype_shallow  shallow_copy.cpp)
add_executable(prototype_deep     deep_copy.cpp)
add_executable(prototype_registry registry_prototype.cpp)
