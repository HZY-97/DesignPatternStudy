# Strategy 设计模式
# 1) classic_strategy - 经典：Strategy 抽象类 + 多种算法
# 2) modern_strategy  - 现代：std::function / lambda 实现

add_executable(strategy_classic  classic_strategy.cpp)
add_executable(strategy_modern   modern_strategy.cpp)
