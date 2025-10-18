# CMakeList.txt: MyCompiler 的 CMake 项目，在此处包括源代码并定义
# 项目特定的逻辑。
#
# cmake_minimum_required(VERSION 3.16)
project(Compilerlab2)
set(CMAKE_CXX_STANDARD 14)

# 使用 cmake 的 flex 模块
include(FindFLEX)
if(FLEX_FOUND)
	message("Info: flex found!")
else()
	message("Error: flex not found!")
endif()
# 为了 flex 新增头文件搜索路径
include_directories(${CMAKE_SOURCE_DIR})
include_directories(${CMAKE_SOURCE_DIR}/MyCompiler)
# 指定 flex 编译目标
FLEX_TARGET(MyScanner lexer.l ${CMAKE_CURRENT_BINARY_DIR}/lexer.cpp)

# 将源代码添加到此项目的可执行文件。
add_executable (Compilerlab2 "MyCompiler.cpp" "parse/parse.cpp" ${FLEX_MyScanner_OUTPUTS} "parse/code_gen.cpp" "parse/code_gen.h")

if (CMAKE_VERSION VERSION_GREATER 3.12)
  set_property(TARGET Compilerlab2 PROPERTY CXX_STANDARD 20)
endif()

# TODO: 如有需要，请添加测试并安装目标。
