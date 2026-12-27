#pragma once

#include "string_slice.hpp"


enum callConvEnum{
    CALLCONV_CDECL = 0,
    CALLCONV_STDCALL,
    CALLCONV_FASTCALL,
    CALLCONV_THISCALL,
};

enum mangleStd{
    NONE_C = 0,
    CXX_ITANIUM,
    CXX_MSVC,    // MSVC does not exist
};

struct cxxFuncMeta{
    callConvEnum m_cConv  = CALLCONV_CDECL;
    mangleStd    m_mangle = NONE_C;
    strSlice     m_name;
    strSlice     m_ret;
    containerCut m_argTypes;
    void*    m_ptr = nullptr;
};