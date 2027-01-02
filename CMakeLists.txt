cmake_minimum_required(VERSION 4.1)
project(MWLua LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 23)


# === LuaJIT ===
add_library(LuaJIT_lib INTERFACE)
target_include_directories(LuaJIT_lib INTERFACE "${CMAKE_CURRENT_SOURCE_DIR}/lib/luajit2/include")

if(WIN32)
    target_link_libraries(LuaJIT_lib INTERFACE "${CMAKE_CURRENT_SOURCE_DIR}/lib/luajit2/win64/lua51.lib")
else()
    target_link_libraries(LuaJIT_lib INTERFACE "${CMAKE_CURRENT_SOURCE_DIR}/lib/luajit2/lin64/lua51.so")
endif()


# === mwlua Wrapper ===
add_library(MWLUA_LIB STATIC
        # INCLUDE
        include/mwlua/common/defines.hpp
        include/mwlua/lua_extension/open_libs.hpp
        include/mwlua/lua_extension/path_funcs.hpp
        # SOURCE
        src/c_api/path_funcs/create_path.cpp
        src/lua_extension/open_libs.cpp
        src/c_api/path_funcs/push_by_path.cpp
        # UNSORTED
        include/mwlua/common/structs.hpp
        src/lua_extension/str_funcs.cpp
        include/mwlua/c_api/do_str.h
        include/mwlua/c_api/lua_stack_guard.hpp
        src/c_api/do_str.cpp
        include/mwlua/lua_extension/stack_info.hpp
        src/lua_extension/stack_info.cpp
        include/mwlua/ffi/func_builder.hpp
        include/mwlua/lua_extension/str_funcs.h
)
add_library(MWSHARED_LIB
        lib/mwshared/include/mwshared/defines.hpp
        lib/mwshared/include/mwshared/string_slice.hpp
        lib/mwshared/include/mwshared/meta_builder.hpp
        lib/mwshared/include/mwshared/container_cut.hpp
        lib/mwshared/include/mwshared/str_vector_slice.hpp
        lib/mwshared/src/meta_builder.cpp
)
set_target_properties(MWSHARED_LIB PROPERTIES LINKER_LANGUAGE CXX)

target_include_directories(MWSHARED_LIB
        PUBLIC
        lib/mwshared/include
)

target_include_directories(MWLUA_LIB
        PUBLIC
        include

        PRIVATE
        src
)

target_link_libraries(MWLUA_LIB
        PUBLIC
        LuaJIT_lib
        MWSHARED_LIB
)


# === Example with CXX ===
if(CMAKE_PROJECT_NAME STREQUAL PROJECT_NAME)
    add_executable(MWLua_example
            example/main.cpp
    )
    target_link_libraries(MWLua_example PRIVATE MWLUA_LIB)

    if(UNIX AND NOT APPLE)
        target_link_options(MWLua_example PRIVATE "-Wl,-rpath,$ORIGIN")
    endif()
endif()