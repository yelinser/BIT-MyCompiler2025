# CMakeList.txt: 顶层 CMake 项目文件，在此处执行全局配置
# 并包含子项目。
#
cmake_minimum_required (VERSION 3.8)

# 如果支持，请为 MSVC 编译器启用热重载。
if (POLICY CMP0141)
  cmake_policy(SET CMP0141 NEW)
  set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT "$<IF:$<AND:$<C_COMPILER_ID:MSVC>,$<CXX_COMPILER_ID:MSVC>>,$<$<CONFIG:Debug,RelWithDebInfo>:EditAndContinue>,$<$<CONFIG:Debug,RelWithDebInfo>:ProgramDatabase>>")
endif()

project ("MyCompiler")

# 包含子项目。
add_subdirectory ("MyCompiler")

if(CMAKE_SYSTEM_NAME STREQUAL "Linux")  # 如果是远程 Linux（WSL/SSH）
    # 设置远程工作目录（例如 ~/projects/MyCompiler）
    set_target_properties(Compilerlab2 PROPERTIES
        VS_DEBUGGER_WORKING_DIRECTORY "$ENV{HOME}/.vs/${projectDirName}")
        # VS_DEBUGGER_COMMAND_ARGUMENTS "test/input.txt"  # 可选：默认输入文件
endif()
