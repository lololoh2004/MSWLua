#pragma once

#include <string>
#include <string_view>
#include <vector>


struct strSizeView{
public:
    strSizeView();

    strSizeView(size_t offset, size_t len)
     : m_offset(offset), m_len(len) {}
    void set(size_t offset, size_t len){
        m_offset = offset; m_len = len;
    }

    [[nodiscard]] std::string_view toStrView(const std::string& strPool) const{
        if (m_len == 0) return {};
        return { strPool.data() + m_offset, m_len };
    }
private:
    size_t m_offset, m_len;
};

enum funcMangleStd{
    MANGLE_STD_C = 0,
    MANGLE_GNU_CXX,
};
enum funcRegMethod{
    REG_BY_FFI_CDEF = 0,
    REG_BY_FFI_CAST,
    REG_BY_LUA_PUSH,
};
struct funcArg{
    strSizeView type;
    strSizeView name;
};

struct cFuncMeta{
    strSizeView cName;
    strSizeView callConv;
    strSizeView ret;
    std::vector<funcArg> args;
};
struct cxxFuncMeta{
    strSizeView   cxxNamespace;
    funcMangleStd mangleType = MANGLE_STD_C;
};
struct luaFuncMeta{
    strSizeView luaPath;
};

struct funcMeta{
    cFuncMeta   cMeta;
    cxxFuncMeta cxxMeta;
    luaFuncMeta luaMeta;

    funcRegMethod regMethod = REG_BY_FFI_CDEF;
};