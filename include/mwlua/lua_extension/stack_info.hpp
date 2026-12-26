#pragma once

#include "mwlua/common/defines.hpp"
#include <string>


struct lua_State;

MWLUA_API void luaW_logstack(lua_State* L);
MWLUA_API std::string luaW_slotinfo(lua_State* L, int idx);