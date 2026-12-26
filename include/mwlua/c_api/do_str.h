#pragma once

#include <string_view>


struct lua_State;

enum luaCodeType : bool{
    LUA_SOURCE_CODE,
    LUA_BYTE_CODE,
};

class luaScriptPrx{
public:
    luaScriptPrx();
    ~luaScriptPrx();

    void init(lua_State* L, std::string_view code, luaCodeType type);
    luaScriptPrx& run(bool* successOut = nullptr);

    int getRetCount();
    std::string getLastErr();

    operator bool() const noexcept { return m_isValid; }
private:
    void clean();

    lua_State* m_L = nullptr;
    bool m_isValid = false;
};
