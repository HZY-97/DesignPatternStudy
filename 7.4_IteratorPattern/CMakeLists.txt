# Iterator 设计模式
# 1) external_iterator - 外部迭代器（C++ STL 风格）
# 2) internal_iterator - 内部迭代器（回调式，函数式风格）

add_executable(iterator_external external_iterator.cpp)
add_executable(iterator_internal internal_iterator.cpp)
