#pragma once

#include <string>
#include <string_view>
#include <vector>

#if defined(__GNUC__) || defined(__clang__)
    #define FN_TO_PTR(fn) (__extension__ reinterpret_cast<void*>(fn))
#else
    #define FN_TO_PTR(fn) reinterpret_cast<void*>(fn)
#endif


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
    NO_MANGLE_STD_C = 0,
    MANGLE_GNU_CXX,
    MANGLE_MSVC_CXX,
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

struct funcCtxMeta{
    strSizeView   cxxNamespace;
    funcMangleStd cxxMangleType = NO_MANGLE_STD_C;
    strSizeView   luaPath;
    strSizeView   callConv;
    funcRegMethod regMethod = REG_BY_FFI_CDEF;
};

struct funcBaseMeta{
    // uintptr_t   cPtr;
    void*       cPtr = nullptr;
    strSizeView cName;
    strSizeView luaName;
    strSizeView ret;
    std::vector<funcArg> args;
};