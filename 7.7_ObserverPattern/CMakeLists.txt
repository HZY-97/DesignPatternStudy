# Observer 设计模式
# 1) classic_observer  - GoF 经典：Subject + Observer 接口
# 2) modern_observer   - 现代：std::function + signal/slot 风格

add_executable(observer_classic classic_observer.cpp)
add_executable(observer_modern  modern_observer.cpp)
