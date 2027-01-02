#pragma once

#include <mwshared/meta_builder.hpp>


enum FFIRegMethod{
    LUA_REG_FFICAST = 0,
    LUA_REG_FFICDEF,
};

struct luaJMetaMod{
    FFIRegMethod regType;
    std::string_view m_luaName;
    std::string_view m_luaPath;
};

struct funcsMetaPack_LuaJ{
    funcsMetaPack cxxMetaPack;
    luaJMetaMod   modData;
};

// funcsMetaPack