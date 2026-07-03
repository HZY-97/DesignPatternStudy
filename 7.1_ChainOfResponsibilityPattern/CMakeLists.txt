# Chain of Responsibility 设计模式
# 1) classic_chain    - 经典：链式传递请求
# 2) pipeline_chain   - pipeline 风格：每个 handler 处理后传递结果

add_executable(chain_classic     classic_chain.cpp)
add_executable(chain_pipeline    pipeline_chain.cpp)
