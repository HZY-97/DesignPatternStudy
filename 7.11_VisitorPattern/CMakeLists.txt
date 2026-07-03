# Visitor 设计模式
# 1) classic_visitor   - 经典：双重 dispatch, Element 接受 Visitor
# 2) acyclic_visitor  - 非循环版本：使用 RTTI/dynamic_cast 替代基类 visit

add_executable(visitor_classic  classic_visitor.cpp)
add_executable(visitor_acyclic  acyclic_visitor.cpp)
