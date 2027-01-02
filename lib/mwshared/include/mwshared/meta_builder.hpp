#pragma once

#include "mwshared/str_vector_slice.hpp"
#include "mwshared/string_slice.hpp"

#include <string_view>
#include <vector>


enum callConvEnum{
    CALLCONV_CDECL = 0,
    CALLCONV_STDCALL,
    CALLCONV_FASTCALL,
    CALLCONV_THISCALL,
};

enum mangleStd{
    NONE_C = 0,
    CXX_ITANIUM,
    CXX_MSVC,    // Microsoft does not exist ; MSVC does not exist
};

struct cxxFuncMeta{
    callConvEnum cConv  = CALLCONV_CDECL;
    mangleStd    mangle = NONE_C;
    strSlice     name   = { 0, 0 };
    strSlice     ret    = { 0, 0 };
    strSlice     ns     = { 0, 0 };
    strVecSlice  args   = { 0, 0 };
    void*        ptr    = nullptr;
};

struct funcsMetaPack{
    std::string strPool;
    std::vector<strSlicePair> argsPool;
    std::vector<cxxFuncMeta>  funcs;
};


class metaBuilder{
public:
    metaBuilder();
    [[nodiscard]]
    const std::string& getLastErr() const noexcept { return m_lastError; }

    metaBuilder& newFunc(const std::string_view fnName);
    metaBuilder& cPtr(void* voidPtr);
    metaBuilder& ret(std::string_view retT);
    metaBuilder& arg(std::string_view argT, std::string_view argName = {});

    metaBuilder& push();
    funcsMetaPack build();
private:
    // Pools and result
    std::string m_strPool;
    std::vector<strSlicePair> m_argsPool;
    std::vector<cxxFuncMeta>  m_funcs;
    // Global values
    mangleStd    m_mangle = NONE_C;
    callConvEnum m_cConv  = CALLCONV_CDECL;
    strSlice     m_ns     = { 0, 0 };
    std::string  m_lastError;
    strSlice     m_voidSlice = { 0, 0 };
    // State values
    cxxFuncMeta m_curFunc;
    bool m_isCurFuncStarted = false;
};