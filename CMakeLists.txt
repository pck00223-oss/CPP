cmake_minimum_required(VERSION 3.16)

project(CPP LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# 源文件
# set(SOURCES
#     src/main.cpp
#     src/Vehicle.cpp
#     src/Car.cpp
#     src/Bus.cpp
#     src/Executor.cpp
# )
# 测试文件
set(SOURCES
    tests/executor_tests.cpp
    src/Vehicle.cpp
    src/Car.cpp
    src/Bus.cpp
    src/Executor.cpp
)


# 可执行程序名 executor（也可改成 CPP）
add_executable(executor ${SOURCES})

# 头文件目录
target_include_directories(executor
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# 编译器警告
if (MSVC)
    target_compile_options(executor PRIVATE /W4 /permissive-)
else()
    target_compile_options(executor PRIVATE -Wall -Wextra -Wpedantic)
endif()
