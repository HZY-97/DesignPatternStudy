cmake_minimum_required(VERSION 3.16)
project(DesignPatternStudy VERSION 0.0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    add_compile_options(-Wall -Wextra -Wpedantic)
endif()

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

# 创建型
add_subdirectory(5.1_SingletonPattern)
add_subdirectory(5.2_FactoryPattern)
add_subdirectory(5.3_BuilderPattern)
add_subdirectory(5.4_PrototypePattern)

# 结构型
add_subdirectory(6.1_AdapterPattern)
add_subdirectory(6.2_BridgePattern)
add_subdirectory(6.3_CompositePattern)
add_subdirectory(6.4_DecoratorPattern)
add_subdirectory(6.5_FacadePattern)
add_subdirectory(6.6_FlyweightPattern)
add_subdirectory(6.7_ProxyPattern)

# 行为型
add_subdirectory(7.1_ChainOfResponsibilityPattern)
add_subdirectory(7.2_CommandPattern)
add_subdirectory(7.3_InterpreterPattern)
add_subdirectory(7.4_IteratorPattern)
add_subdirectory(7.5_MediatorPattern)
add_subdirectory(7.6_MementoPattern)
add_subdirectory(7.7_ObserverPattern)
add_subdirectory(7.8_StatePattern)
add_subdirectory(7.9_StrategyPattern)
add_subdirectory(7.10_TemplateMethodPattern)
add_subdirectory(7.11_VisitorPattern)

# 现代模式
add_subdirectory(8_ModernPatterns)

enable_testing()