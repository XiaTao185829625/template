//
// Created by xiatao on 2025/12/12.
//

#include "CCCInvokeManual.h"
#include "scripting/lua-bindings/manual/tolua_fix.h"
#include "scripting/lua-bindings/manual/LuaBasicConversions.h"
#include "scripting/lua-bindings/manual/CCLuaValue.h"
#include "scripting/lua-bindings/manual/CCLuaEngine.h"
#include <android/log.h>
#include "AndroidInvoke.h"


#define  LOG_TAG    "Manual.cpp"
#define  LOGD(...)  __android_log_print(ANDROID_LOG_DEBUG,LOG_TAG,__VA_ARGS__)

#define  LUA_FUNCTION_OFFSET (-1010)

#define PARAM_CHECK(needNum) \
    do { \
        int curNum = lua_gettop(tolua_S); \
        if (curNum != needNum) { \
            cocos2d::log("params deficiency: %d/%d", curNum, needNum); \
            return 0; \
        } \
    } while (false)


static CCCInvokeManual *ccinvoke = nullptr;

int lua_cb_arg = LUA_REFNIL;

lua_State *curr_tolua_S = nullptr;

/*
 * Synchronize Lua calls to Android methods，
 * and return the result as a parameter to lua callback
 * */
int CCCInvokeManual::invoke(const std::string &jstr) {
    std::string result = AnInvoke::getInstance()->onInvoke(jstr);
    lua_rawgeti(curr_tolua_S, LUA_REGISTRYINDEX, lua_cb_arg);
    lua_pushstring(curr_tolua_S, result.c_str()); //set the first Value
    lua_call(curr_tolua_S, 1, 0);// call function，one param ，zero result
    return 0;
}


/*
 * processing information  sent from Android to lua
 * */
void CCCInvokeManual::sendInvoke(const int index, const std::string &jstr) {
    lua_rawgeti(curr_tolua_S, LUA_REGISTRYINDEX, index);
    lua_pushstring(curr_tolua_S, jstr.c_str()); //set the first Value
    lua_call(curr_tolua_S, 1, 0);// call function，one param ，zero result
    //cocos2d::LuaStack *lua = cocos2d::LuaEngine::getInstance()->getLuaStack();
}

CCCInvokeManual *CCCInvokeManual::getInstance() {

    if (ccinvoke == nullptr) {
        ccinvoke = new CCCInvokeManual();
    }
    return ccinvoke;
}

CCCInvokeManual::CCCInvokeManual() {

}

/*
 * handling received Lua events
 * */

int lua_cc_ccinvoke(lua_State *tolua_S) {
    PARAM_CHECK(3);
    curr_tolua_S = tolua_S;
    const std::string method = ((const std::string) tolua_tocppstring(tolua_S, 1, 0));
    LOGD("method %s", method.c_str());
    const std::string info = ((const std::string) tolua_tocppstring(tolua_S, 2, 0));
    LOGD("info %s", info.c_str());
//    LUA_FUNCTION callback = toluafix_ref_function(tolua_S, 3, 0);
//    lua_pushvalue(tolua_S, -2);
//    luaL_ref(tolua_S, LUA_REGISTRYINDEX);
//    lua_pushvalue(tolua_S, -1);
    lua_cb_arg = luaL_ref(tolua_S, LUA_REGISTRYINDEX);
    CCCInvokeManual::getInstance()->invoke(info);
    return 0;
}


/*
 * Android log function dump log
 * */
int ccdump(lua_State *tolua_S) {
    const std::string str = ((const std::string) tolua_tocppstring(tolua_S, 1, 0));
    LOGD("这里写lua调用cpp的ccdump（） %s", str.c_str());
    return 0;
}

/*
 * c++ cache lua function，and send the index to Android
 * */
int luaRegoster2Android(lua_State *tolua_S) {
    PARAM_CHECK(2);
    curr_tolua_S = tolua_S;
    const std::string methodName = ((const std::string) tolua_tocppstring(tolua_S, 1, 0));
//    LUA_FUNCTION callback = toluafix_ref_function(tolua_S, 2, 0);
    int lua_code = luaL_ref(tolua_S, LUA_REGISTRYINDEX);
    return AnInvoke::getInstance()->onInvoke(lua_code, methodName);
}

/*
 * register c++ function
 * lua direct call
 * */
int register_all_cl_cccinvoke_manual(lua_State *tolua_S) {
    if (nullptr == tolua_S) {
        return 0;
    }
    tolua_open(tolua_S);
    tolua_usertype(tolua_S, "CCCInvokeClass");
    tolua_module(tolua_S, NULL, 0);
    tolua_beginmodule(tolua_S, NULL);
    if (lua_istable(tolua_S, -1)) {
        tolua_function(tolua_S, "invoke", lua_cc_ccinvoke);
        tolua_function(tolua_S, "ccdump", ccdump);
        tolua_function(tolua_S, "addLuaFunction", luaRegoster2Android);
    }
    tolua_endmodule(tolua_S);

//    //cocos2dx - 4.0注册
//    lua_getglobal(tolua_S, "_G"); // 获取全局表
//    lua_pushcfunction(tolua_S, lua_cc_ccinvoke); // 将 C++ 函数推入栈顶
//    lua_setfield(tolua_S, -2, "lua_cc_ccinvoke"); // 在全局表中设置字段名称为 "lua_cc_ccinvoke"
//    lua_pushcfunction(tolua_S, ccdump); // 将 C++ 函数推入栈顶
//    lua_setfield(tolua_S, -2, "ccdump"); // 在全局表中设置字段名称为 "ccdump"
//    lua_pop(tolua_S, 1); // 弹出全局表，清理栈顶
//
//    LOGD("执行222222");
    return 1;
}
