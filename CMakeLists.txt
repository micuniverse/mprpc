# 查找 Abseil 包
#find_package(absl REQUIRED)
#find_package(PkgConfig REQUIRED)
#pkg_check_modules(absl REQUIRED IMPORTED_TARGET absl)

#设置cmake的最低版本和项目名称
cmake_minimum_required(VERSION 3.5)
project(mprpc)

#生成debug版本，可以进行gdb调试
set(CMAKE_BUILD_TYPE "Debug")
#设置项目可执行文件输出的路径
set(EXECUTABLE_OUTPUT_PATH ${PROJECT_SOURCE_DIR}/bin)
#设置项目库文件输出的路径
set(LIBRARY_OUTPUT_PATH ${PROJECT_SOURCE_DIR}/lib)

#设置项目编译头文件搜索路径
include_directories(${PROJECT_SOURCE_DIR}/src/include)
include_directories(${PROJECT_SOURCE_DIR}/example)
#设置项目库文件搜索路径
link_directories(${PROJECT_SOURCE_DIR}/lib)

#src是mprpc框架所有的相关代码代码
add_subdirectory(src)
#example里包含了mprpc框架的实例代码
add_subdirectory(example)

#PROJECT_SOURCE_DIR = 你的源码所在目录（项目根目录）
#PROJECT_BINARY_DIR = 构建目录（一般是 build/）