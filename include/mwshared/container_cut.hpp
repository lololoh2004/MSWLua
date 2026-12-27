#pragma once


struct containerCut{
    int offset = 0;
    int len    = 0;

    [[nodiscard]] constexpr
    int end()    const noexcept{ return offset + len; }
    [[nodiscard]] constexpr
    bool empty() const noexcept{ return len == 0; }

    explicit
    operator bool() const noexcept{ return !empty(); }
};