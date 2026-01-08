//
// Created by xiatao on 2025/12/15.
//
#include <stdlib.h>
#include <jni.h>
#include <string>
#include "jni/JniHelper.h"
#include "AndroidInvoke.h"
#include "cocos2d.h"

using namespace cocos2d;

#define  CLASS_NAME "org/cocos2dx/lua/AndroidHandler"

static const std::string className = "org.cocos2dx.lua.AndroidHandler";

#define  LOG_TAG    "CPPJNI"
#define  LOGD(...)  __android_log_print(ANDROID_LOG_DEBUG,LOG_TAG,__VA_ARGS__)


static AnInvoke *androidInvoke = nullptr;

AnInvoke *AnInvoke::getInstance() {
    if (androidInvoke == nullptr) {
        androidInvoke = new AnInvoke();
    }
    return androidInvoke;
}

AnInvoke::AnInvoke() {

}

/*
 *‌类型签名规则‌：
 *基本类型：Z（boolean）、B（byte）、C（char）、S（short）、I（int）、J（long）、F（float）、D（double）、V（void）。
 *类类型：L全限定类名;，例如 Ljava/lang/String;（String 类）。
 *数组类型：[元素类型签名，例如 [I（int[]）、[Ljava/lang/String;（String[]）。
 *示例：方法 public static int add(String s, int x, int[] arr) 的签名是 (Ljava/lang/String;II[I)I。‌
 * */
std::string AnInvoke::onInvoke(const std::string &str) {
    JniMethodInfo minfo;
    if (JniHelper::getStaticMethodInfo(minfo, CLASS_NAME, "AndroidInvoke",
                                       "(Ljava/lang/String;)Ljava/lang/String;")) {
        jstring params = minfo.env->NewStringUTF(str.c_str());
        //call return String function
        std::string jstr = JniHelper::callStaticStringMethod(className, "AndroidInvoke",
                                                             str.c_str());
        //call return Int function
//        jint result_code = minfo.env->CallStaticIntMethod(minfo.classID, minfo.methodID, params);
        //call return Void function
//        minfo.env->CallStaticVoidMethod(minfo.classID, minfo.methodID, params);
        minfo.env->DeleteLocalRef(minfo.classID);
        minfo.env->DeleteLocalRef(params);

        LOGD("oninvoke end %s", jstr.c_str());
        return jstr;
    } else {
        LOGD("AnInvoke：：onInvoke not found method function type");
    }

    return "fail";
}

/**
 *Notice  Android cache LuaFunction
 *
 *params：index ：invoke luaL_ref get luaFunction code
 *       str： LuaFunction methodName
 *
 *return:Int
 */

int AnInvoke::onInvoke(int index, const std::string &str) {
    JniMethodInfo minfo;
    if (JniHelper::getStaticMethodInfo(minfo, CLASS_NAME, "AndroidInvoke",
                                       "(Ljava/lang/String;I)I")) {
        jstring params = minfo.env->NewStringUTF(str.c_str());
        jint result_code = minfo.env->CallStaticIntMethod(minfo.classID, minfo.methodID, params,
                                                          index);
        minfo.env->DeleteLocalRef(minfo.classID);
        minfo.env->DeleteLocalRef(params);
        return result_code;
    } else{
        LOGD("AnInvoke：：onInvoke not found method function type. %s",str.c_str());
    }
    return 0;
}







