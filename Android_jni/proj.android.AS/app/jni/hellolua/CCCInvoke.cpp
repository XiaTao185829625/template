#include <jni.h>
#include "org_cocos2dx_lua_SendLuaInvoke.h"
#include <android/log.h>
#include <string>
#include "CCCInvokeManual.h"

#define  LOG_TAG    "CCInvoke.cpp"
#define  LOGD(...)  __android_log_print(ANDROID_LOG_DEBUG,LOG_TAG,__VA_ARGS__)

JNIEXPORT jstring

JNICALL Java_org_cocos2dx_lua_SendLuaInvoke_Invoke
        (JNIEnv *env, jobject/* this */, jstring var1) {
    const char *params = env->GetStringUTFChars(var1, 0);
    LOGD("%s", params);
    std::string result = "CInvoke function return str ";
    return env->NewStringUTF(result.c_str());
}

JNIEXPORT void JNICALL Java_org_cocos2dx_lua_SendLuaInvoke_sendInvoke
        (JNIEnv *env, jobject, jint var1, jstring result) {
    CCCInvokeManual::getInstance()->sendInvoke((int) var1, env->GetStringUTFChars(result, 0));
}