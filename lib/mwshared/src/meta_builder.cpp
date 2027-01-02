#include "mwshared/meta_builder.hpp"

#include <utility>


metaBuilder::metaBuilder(){
    m_voidSlice.pushStr(m_strPool, "void");
}


metaBuilder& metaBuilder::newFunc(const std::string_view fnName){
    if (fnName.empty()) {
        m_lastError = "metaBuilder::newFunc(): function name cannot be empty";
        m_isCurFuncStarted = false;
        return *this;
    }
    if (m_isCurFuncStarted){
        m_lastError = "metaBuilder::newFunc() called before the active function completes ; "
                      "skipping and clearing argsPool";
        if (!m_curFunc.args.empty()) {
            m_argsPool.resize(m_curFunc.args.getOffset());
        }
    }
    m_curFunc = {
        .cConv  = m_cConv,
        .mangle = m_mangle,
        .ret    = m_voidSlice,
        .ns     = m_ns,
        .args   = { static_cast<int>(m_argsPool.size()),  0 },
    };

    m_curFunc.name.pushStr(m_strPool, fnName);
    m_isCurFuncStarted = true;
    return *this;
}
metaBuilder& metaBuilder::cPtr(void* voidPtr){
    if (!m_isCurFuncStarted) {
        m_lastError = "metaBuilder::cPtr() called without active function; skipping";
        return *this;
    }
    m_curFunc.ptr = voidPtr;
    return *this;
}
metaBuilder& metaBuilder::ret(std::string_view retT){
    if (!m_isCurFuncStarted){
        m_lastError = "metaBuilder::ret() called without active function ; "
                      "skipping";
        return *this;
    }
    if (retT.empty()){
        m_lastError = "metaBuilder::ret() retT cannot be an empty string ; skipping";
        if (!m_curFunc.args.empty()) {
            m_argsPool.resize(m_curFunc.args.getOffset());
        }
        m_isCurFuncStarted = false;
        return *this;
    }
    m_curFunc.ret.pushStr(m_strPool, retT);

    return *this;
}
metaBuilder& metaBuilder::arg(std::string_view argT, std::string_view argName){
    if (!m_isCurFuncStarted){
        m_lastError = "metaBuilder::arg() called without active function ; "
                      "skipping and clearing argsPool";
        return *this;
    }
    if (argT.empty()){
        m_lastError = "metaBuilder::arg() argT cannot be an empty string ; skipping and";
        if (!m_curFunc.args.empty()) {
            m_argsPool.resize(m_curFunc.args.getOffset());
        }
        m_isCurFuncStarted = false;
        return *this;
    }
    strSlicePair argSlice = {
        { 0, 0 },
        { 0, 0 }
    };
    argSlice.type.pushStr(m_strPool, argT);

    if (argName.empty()){
        // WARN : Direct management of strPool
        int startOffset = static_cast<int>(m_strPool.size());
        m_strPool.append("ARG_DUMMY");
        m_strPool.append(std::to_string(m_curFunc.args.getLen()));

        argSlice.name = { startOffset, static_cast<int>(m_strPool.size()) - startOffset };
    }else{
        argSlice.name.pushStr(m_strPool, argName);
    }

    m_curFunc.args.pushStrSlicePair(m_argsPool, argSlice);
    return *this;
}


metaBuilder& metaBuilder::push(){
    if (!m_isCurFuncStarted){
        m_lastError = "metaBuilder::push() called without active function ; skipping";
        return *this;
    }
    m_funcs.push_back(m_curFunc);
    m_isCurFuncStarted = false;
    return *this;
}
funcsMetaPack metaBuilder::build(){
    funcsMetaPack result = {
        .strPool  = std::move(m_strPool),
        .argsPool = std::move(m_argsPool),
        .funcs    = std::move(m_funcs),
    };
    m_isCurFuncStarted = false;
    m_curFunc = {};
    m_voidSlice.pushStr(m_strPool, "void");
    return result;
}