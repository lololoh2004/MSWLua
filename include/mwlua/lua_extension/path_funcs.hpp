#pragma once

#include <string_view>
#include "mwlua/common/defines.hpp"


struct lua_State;

MWLUA_API void luaW_getpath(lua_State* L, std::string_view tablePath);
MWLUA_API bool luaW_trygetpath(lua_State* L, std::string_view tablePath, int luaTypeDefine);
MWLUA_API bool luaW_getpathtype(lua_State* L, std::string_view tablePath);
MWLUA_API void luaW_newpath(lua_State* L, std::string_view tablePath);

