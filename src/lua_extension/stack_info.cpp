#include "mwlua/lua_extension/stack_info.hpp"

#include "mwlua/c_api/lua_stack_guard.hpp"

extern "C"{
#include <lua.h>
}

#include <string>
#include <format>

#define LOG_OFFSET "  "


std::string luaW_slotinfo(lua_State* L, int idx){
    luaStackGuard guard(L);
    constexpr int LUA_TCDATA_JIT = 10;

    int type = lua_type(L, idx);
    int curTop = lua_gettop(L);
    int relIdx = idx - lua_gettop(L) - 1;
    const void* ptr = lua_topointer(L, idx);
    std::string mtName;

    if (lua_getmetatable(L, idx)) {
        int mtAbsIdx = lua_gettop(L);
        lua_getfield(L, -1, "__name");
        if (lua_isstring(L, -1)) {
            mtName = lua_tostring(L, -1);
        } else {
            std::string methods;
            lua_pushnil(L);
            while (lua_next(L, mtAbsIdx) != 0) {
                if (lua_type(L, -2) == LUA_TSTRING) {
                    if (!methods.empty()) methods += ", ";
                    methods += lua_tostring(L, -2);
                }
                lua_pop(L, 1);
            }
            mtName = std::format("unnamed [{}]", methods);
        }
    }

    std::string valueStr;
    const char* typeStr = "INFO_ERR_CANT_RECOGNIZE_TYPE";
    switch(type){
    case LUA_TNONE:
        typeStr = "none";
        valueStr = "";
        break;
    case LUA_TNIL:
        typeStr = "nil";
        valueStr = "nil ( null )";
        break;
    case LUA_TBOOLEAN:
        typeStr = "boolean";
        valueStr = lua_toboolean(L, idx) ? "true" : "false";
        break;
    case LUA_TLIGHTUSERDATA:
        typeStr = "light-userdata";
        valueStr = std::format(
            "\n"
            LOG_OFFSET " - Pointer : {}", lua_touserdata(L, idx)
        );
        break;
    case LUA_TUSERDATA:
        typeStr = "userdata";
        valueStr = std::format(
            "\n"
            LOG_OFFSET " - Pointer : {}\n"
            LOG_OFFSET " - Bytes   : {}",
            lua_touserdata(L, idx), lua_objlen(L, idx)
        );
        break;
    case LUA_TNUMBER:
        typeStr = "number";
        valueStr = std::format("{}", lua_tonumber(L, idx));
        break;
    case LUA_TSTRING:{
        size_t len = 0;
        const char* str = lua_tolstring(L, idx, &len);
        typeStr = "string";
        valueStr = std::format(
            "\n"
            LOG_OFFSET " - Length : {}\n"
            LOG_OFFSET " - Text   : \"{}\"",
            len, std::string_view(str, len)
        );
        break;
    }
    case LUA_TTABLE:{
        typeStr = "table";
        size_t totalKeys = 0;
        std::string preview;

        lua_pushnil(L);
        while (lua_next(L, idx) != 0) {
            if (totalKeys < 5) {
                if (!preview.empty()) preview += ", ";
                if (lua_type(L, -2) == LUA_TSTRING) {
                    preview += lua_tostring(L, -2);
                } else if (lua_type(L, -2) == LUA_TNUMBER) {
                    preview += std::format("[{}]", lua_tonumber(L, -2));
                } else {
                    preview += lua_typename(L, lua_type(L, -2));
                }
            }
            totalKeys++;
            lua_pop(L, 1);
        }
        if (totalKeys > 5) preview += ", ...";
        valueStr = std::format(
            "\n"
            LOG_OFFSET " - Pointer     : {}\n"
            LOG_OFFSET " - Array size  : {}\n"
            LOG_OFFSET " - Total keys  : {} {{ {} }}",
            ptr, lua_objlen(L, idx), totalKeys, preview
        );
        break;
    }
    case LUA_TFUNCTION:
        typeStr = "function";
        if (lua_iscfunction(L, idx)) {
            int nups = 0;
            while (lua_getupvalue(L, idx, nups + 1) != nullptr) {
                nups++;
                lua_pop(L, 1);
            }
            valueStr = std::format(
                "\n"
                LOG_OFFSET " - Pointer : {}\n"
                LOG_OFFSET " - Func lang : C / C++\n"
                LOG_OFFSET " - Number of upvalues : {}",
                reinterpret_cast<void*>(lua_tocfunction(L, idx)), nups
            );
        } else {
            lua_Debug ar{};
            lua_pushvalue(L, idx);
            lua_getinfo(L, ">Su", &ar);
            valueStr = std::format(
                "\n"
                LOG_OFFSET " - Pointer   : {}\n"
                LOG_OFFSET " - Func lang : Lua / LuaJIT\n"
                LOG_OFFSET " - Source    : {}:{}\n"
                LOG_OFFSET " - Number of upvalues : {}",
                ptr, ar.source ? ar.source : "?", ar.linedefined, ar.nups
            );
        }
        break;
    case LUA_TTHREAD:{
        typeStr = "thread";
        lua_State* co = lua_tothread(L, idx);
        valueStr = std::format(
            "\n"
            LOG_OFFSET " - Pointer : {}\n"
            LOG_OFFSET " - Status  : {}\n"
            LOG_OFFSET " - Top     : {}",
            ptr, lua_status(co), lua_gettop(co)
        );
        break;
    }
    case LUA_TCDATA_JIT:{
        typeStr  = "cdata ( FFI )";
        lua_getglobal(L, "tostring");
        lua_pushvalue(L, idx);
        std::string ctypeDesc = "unknown";
        if (lua_pcall(L, 1, 1, 0) == LUA_OK && lua_isstring(L, -1)) {
            ctypeDesc = lua_tostring(L, -1);
        }
        lua_pop(L, 1);
        valueStr = std::format(
            "\n"
            LOG_OFFSET " - Pointer : {}\n"
            LOG_OFFSET " - CType   : {}",
            ptr, ctypeDesc
        );
        break;
    }
    default:
        valueStr = std::format("INFO_ERR_CANT_CONVERT_VALUE_TO_STR ( Raw lua type id : {} )", type);
        break;
    }


    std::string result = std::format(
        " - Index     : {}/{} (abs) ; {} (rel)\n"
        " - Slot type : {}\n"
        " - Value     : {}\n"
        " - Metatable : {}\n"
        ,
        idx, curTop, relIdx,
        typeStr,
        valueStr,
        mtName
    );

    return result;
}

void luaW_logstack(lua_State* L){
    printf("=== STACK INFO ===\n");
    for (int i = lua_gettop(L); i > 0; i--){
        printf(
            "=== Element %i info ===\n"
            "%s",
            i, luaW_slotinfo(L, i).c_str()
        );
    }
}
