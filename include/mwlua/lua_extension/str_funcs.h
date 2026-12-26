#pragma once

#include <string_view>
#include <string>
#include "mwlua/common/defines.hpp"


struct lua_State;

MWLUA_API void luaW_pushstrview(lua_State* L, std::string_view strv);
/*
A very dangerous function: if the original Lua string has been removed from the stack,
you will end up with an invalid string_view
DO NOT use it unless you have a maniacal drive for zero allocations
*/
MWLUA_API std::string_view luaW_tostrview(lua_State* L, int idx);

MWLUA_API void luaW_pushcxxstr(lua_State* L, const std::string& str);
MWLUA_API bool luaW_iscxxstr(lua_State* L, int idx);
MWLUA_API std::string luaW_tocxxstr(lua_State* L, int idx);