#pragma once




struct luaJFuncMeta : cxxFuncMeta {
    FFIRegMethod regType;
    std::string_view m_luaName;
    std::string_view m_luaPath;
};