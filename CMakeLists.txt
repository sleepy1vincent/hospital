cmake_minimum_required(VERSION 3.10)
# 定义项目名称
project(hospital)

# 添加一个可执行文件目标，名为 myapp，由 main.cpp 构建而成
add_executable(main main.cpp src/doctor.cpp src/patient.cpp src/global.cpp src/person.cpp)

# 头文件
target_include_directories(main PRIVATE include)