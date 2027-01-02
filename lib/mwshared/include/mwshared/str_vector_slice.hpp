#pragma once

#include <vector>
#include <span>

#include "container_cut.hpp"
#include "mwshared/string_slice.hpp"


struct strVecSlice{
    strVecSlice() noexcept = default;
    strVecSlice(int inOffset, int inLen) noexcept{
        cut.offset = inOffset;
        cut.len    = inLen;
    }

    [[nodiscard]]
    std::span<const strSlicePair> getSpan(const std::vector<strSlicePair>& elemPool) const noexcept{
        return cut.len == 0
            ? std::span<const strSlicePair>{}
            : std::span{ elemPool.data() + cut.offset, static_cast<size_t>(cut.len) };
    }
    void pushStrSlicePair(std::vector<strSlicePair>& elemPool, strSlicePair slicePair){
        if (cut.len == 0) {
            cut.offset = static_cast<int>(elemPool.size());
        }
        cut.len++;
        elemPool.push_back(slicePair);
    }
    [[nodiscard]]
    int getOffset() const{
        return cut.offset;
    }
    [[nodiscard]]
    int getLen() const{
        return cut.len;
    }
    [[nodiscard]]
    bool empty() const noexcept{
        return cut.empty();
    }

    [[nodiscard]] constexpr
    std::span<const strSlicePair> operator()(const std::vector<strSlicePair>& elemPool) const noexcept {
        return getSpan(elemPool);
    }

private:
    containerCut cut;
};
