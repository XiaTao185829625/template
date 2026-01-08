//
// Created by xiatao on 2025/12/12.
//
#ifndef __IPLATFORM_H
#define __IPLATFORM_H


#include <string>
#include "base/CCValue.h"
#include "tolua++.h"
#include "scripting/lua-bindings/manual/CCLuaValue.h"


class CCCInvokeManual {
public:
    static CCCInvokeManual *getInstance();

    CCCInvokeManual();

    virtual int invoke(const std::string &jstr);

    void sendInvoke(const int index,const std::string &jstr);
};

int register_all_cl_cccinvoke_manual(lua_State *tolua_S);


#endif // __IPLATFORM_H

