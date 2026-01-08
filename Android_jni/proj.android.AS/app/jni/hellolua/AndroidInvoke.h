//
// Created by xiatao on 2025/12/15.
//
#include <stdlib.h>
#include <jni.h>
#include <string>
#include "jni/JniHelper.h"

#ifndef PROJ_ANDROID_AS_ANDROIDINVOKE_H
#define PROJ_ANDROID_AS_ANDROIDINVOKE_H

class AnInvoke {
public:
    static AnInvoke* getInstance();

    AnInvoke();

    std::string onInvoke(const std::string &str);

    int onInvoke(int index,const std::string &str);
};

#endif //PROJ_ANDROID_AS_ANDROIDINVOKE_H


