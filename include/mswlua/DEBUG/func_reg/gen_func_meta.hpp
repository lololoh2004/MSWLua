#pragma once

#include "mswlua/DEBUG/func_reg/common.hpp"

#include <string_view>
#include <vector>


class funcMetaGen;

class singleFuncMetaGenCtx{
public:
    singleFuncMetaGenCtx& ret(std::string_view type);
    singleFuncMetaGenCtx& arg(std::string_view type);
    singleFuncMetaGenCtx& luaPath(std::string_view path);
    singleFuncMetaGenCtx& regType(funcRegMethod type);
    singleFuncMetaGenCtx& ptr(void* ptr);
private:
    funcMeta m_meta;
};


class funcMetaGenCtx{
public:
    // funcMetaGenCtx& nspace(std::string_view ns);

    singleFuncMetaGenCtx& newFunc(std::string_view name);
private:
    funcMetaGen* m_gen = nullptr;
    size_t       m_fincIdx = -1;
};


class funcMetaGen{
public:
    funcMetaGen()  = default;
    ~funcMetaGen() = default;

    funcMetaGenCtx& newCtx();

private:
    std::vector<funcMetaGenCtx> m_ctxs;
    std::string m_strPool;
};