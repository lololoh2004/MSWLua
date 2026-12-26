#include "mwlua/c_api/do_str.h"

extern "C"{
#include <lua.h>
#include <lauxlib.h>
}


luaScriptPrx::luaScriptPrx(lua_State* L, std::string_view code, int nargs, std::string_view chunkName, luaCodeType type) : m_L(L) {
    if (!m_L) return;
    const char* mode = nullptr;
    switch (type){
        case LUA_TEXT_CODE: mode = "t"; break;
        case LUA_BYTE_CODE: mode = "b"; break;
        case LUA_AUTO_CODE:
        default: break;
    }

    int oldTop = lua_gettop(m_L) - nargs;

    if (luaL_loadbufferx(m_L, code.data(), code.size(), chunkName.data(), mode) != LUA_OK){
        m_lastErr = lua_tostring(m_L, -1);
        lua_settop(m_L, oldTop);
        return;
    }
    if (nargs > 0){
        lua_insert(m_L, -(nargs + 1));
    }
    if (lua_pcall(m_L, nargs, LUA_MULTRET , 0) != LUA_OK){
        m_lastErr = lua_tostring(m_L, -1);
        lua_settop(m_L, oldTop);
        return;
    }
    m_retCount = lua_gettop(m_L) - oldTop;
    m_isValid = true;
}

void luaScriptPrx::clearStack() const{
    if (!m_L || m_retCount <= 0) return;
    lua_pop(m_L, m_retCount);
}

MWLUA_API luaScriptPrx doLuaScript(lua_State* L, std::string_view code, int nargs, const char* chunkName, luaCodeType type){
    return {L, code, nargs, chunkName, type};
}
