#pragma once

extern "C"{
#include <lua.h>
}

class luaStackGuard{
public:
    explicit luaStackGuard(lua_State* L) : m_L(L) {
        saveTop();
    }
    ~luaStackGuard(){
        rollbackStack();
    }

    void saveTop() noexcept {
        if (!m_L) return;
        m_oldTop = lua_gettop(m_L);
    }
    void rollbackStack() noexcept {
        if (!m_L || m_oldTop < 0) return;
        lua_settop(m_L, m_oldTop);
    }
    void release() noexcept{
        m_oldTop = -1;
    }

    luaStackGuard(const luaStackGuard&) = delete;
    luaStackGuard& operator=(const luaStackGuard&) = delete;
private:
    lua_State* m_L = nullptr;
    int m_oldTop   = -1;
};