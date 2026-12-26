#include "mwlua/lua_extension/str_funcs.h"

extern "C"{
#include <lua.h>
}


void luaW_pushstrview(lua_State* L, std::string_view strv){
    if (strv.empty()){
        lua_pushliteral(L, ""); return;
    }
    lua_pushlstring(L, strv.data(), strv.size());
}
std::string_view luaW_tostrview(lua_State* L, int idx) {
    size_t len = 0;
    const char* luaStr = lua_tolstring(L, idx, &len);
    if (!luaStr) return {};
    return {luaStr, len}; // NOLINT
}

void luaW_pushcxxstr(lua_State* L, const std::string& str){
    lua_pushlstring(L, str.c_str(), str.size());
}
MWLUA_API std::string luaW_tocxxstr(lua_State* L, int idx){
    size_t len = 0;
    const char* luaStr = lua_tolstring(L, idx, &len);
    if (!luaStr) return {};
    return {luaStr, len};
}