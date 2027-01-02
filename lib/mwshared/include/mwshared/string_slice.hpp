#pragma once

#include <string>
#include <string_view>
#include "container_cut.hpp"


struct strSlice {
    strSlice() noexcept = default;
    strSlice(int inOffset, int inLen) noexcept{
        cut.offset = inOffset;
        cut.len    = inLen;
    }

    [[nodiscard]]
    std::string getStr(const std::string& strPool) const{
        return cut.empty()
            ? std::string{}
            : strPool.substr(cut.offset, cut.len);
    }
    [[nodiscard]] constexpr
    std::string_view getStrView(std::string_view strPool) const noexcept{
        return cut.empty()
            ? std::string_view{}
            : strPool.substr(cut.offset, cut.len);
    }
    void pushStr(std::string& strPool, std::string_view str){
        if (str.empty()) {
            cut = { 0, 0 };
            return;
        }
        cut.offset = static_cast<int>(strPool.size());
        cut.len    = static_cast<int>(str.size());
        strPool.append(str);
    }

    [[nodiscard]] constexpr
    std::string_view operator()(std::string_view strPool) const noexcept {
        return getStrView(strPool);
    }
private:
    containerCut cut;
};


struct strSlicePair{
    strSlice type;
    strSlice name;
};