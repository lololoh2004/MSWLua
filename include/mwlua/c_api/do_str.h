#pragma once

#include "mwlua/common/defines.hpp"
#include <string_view>
#include <string>


struct lua_State;

enum luaCodeType : unsigned char {
    LUA_AUTO_CODE,
    LUA_TEXT_CODE,
    LUA_BYTE_CODE,
};

class luaScriptPrx{
public:
    ~luaScriptPrx() { clearStack(); }

    luaScriptPrx(lua_State* L, std::string_view code, int nargs,
                 std::string_view chunkName, luaCodeType type);
    [[nodiscard]]
    int getRetCount()        const noexcept { return m_retCount; }
    [[nodiscard]]
    const std::string& getLastErr() const noexcept { return m_lastErr; }
    void clearStack() const;

    operator bool()          const noexcept { return m_isValid; }
    luaScriptPrx(const luaScriptPrx&) = delete;
    luaScriptPrx& operator=(const luaScriptPrx&) = delete;
private:
    lua_State* m_L = nullptr;
    bool m_isValid = false;
    std::string m_lastErr;
    int m_retCount = 0;
};

MWLUA_API luaScriptPrx doLuaScript(lua_State* L, std::string_view code, int nargs = 0,
                         const char* chunkName = "CHUNK_NAME_PLACEHOLDER",
                         luaCodeType type = LUA_AUTO_CODE);