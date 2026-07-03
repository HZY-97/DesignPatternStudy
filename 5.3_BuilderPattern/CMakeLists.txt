# Builder 设计模式
# 1) classic_builder  - GoF 经典：Director 指挥 Builder
# 2) fluent_builder   - 流式 API（链式调用）
# 3) modern_builder   - C++17 链式 API + 强类型字段

add_executable(builder_classic    classic_builder.cpp)
add_executable(builder_fluent     fluent_builder.cpp)
add_executable(builder_modern     modern_builder.cpp)
