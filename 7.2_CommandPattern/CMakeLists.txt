# Command 设计模式
# 1) classic_command     - 经典：命令对象 + Invoker + Receiver
# 2) undo_command        - 支持撤销/重做
# 3) macro_command       - 宏命令：组合多个命令

add_executable(command_classic  classic_command.cpp)
add_executable(command_undo     undo_command.cpp)
add_executable(command_macro    macro_command.cpp)
