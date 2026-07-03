# Composite 设计模式
# 1) safety_composite     - 安全式：叶子节点不暴露 add/remove
# 2) transparency_composite - 透明式：所有节点统一接口，add/remove 空实现

add_executable(composite_safety        safety_composite.cpp)
add_executable(composite_transparency  transparency_composite.cpp)
