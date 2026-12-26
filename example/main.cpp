#include "mwlua/c_api/do_str.h"
#include "mwlua/lua_extension/open_libs.hpp"
#include "mwlua/lua_extension/str_funcs.h"

extern "C"{
#include <lauxlib.h>
}
#include <string>
#include <cstdio>


// Main
int scriptTest(lua_State* L){
    lua_pushstring(L, "hello,world");

    std::string script = "local inArgs = {...}"
                         "print('String argument from CXX : ' .. inArgs[1])"
                         "print('apple7');; "
                         "return 200, 100, 400, 'debug_str'";
    auto prx = doLuaScript(L, script, 1);
    if (!prx) { printf("Lua runtime ERROR : %s\n", prx.getLastErr().c_str()); }

    printf("Current stack top : %i\n", lua_gettop(L));

    if (prx.getRetCount() > 0 && lua_isstring(L, -1)) {
        printf("Lua script output : %s\n", luaW_tocxxstr(L, -1).c_str());
    }
    printf("Current stack top : %i\n", lua_gettop(L));

    prx.clearStack();
    printf("Current stack top : %i\n", lua_gettop(L));

    return 0;
}


int main(){
    lua_State *L = luaL_newstate();
    luaW_openLibs(L);

    scriptTest(L);
    // dumpTest(L);

    return 0;
}

