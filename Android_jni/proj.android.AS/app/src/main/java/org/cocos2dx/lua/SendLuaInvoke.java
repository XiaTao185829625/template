package org.cocos2dx.lua;

public class SendLuaInvoke {
    /*
    * synchronized calls c++ function
    * params json: data
    * return
    * */
    public static native String Invoke(String Json);

    /*
    * send message to C++ calls  Lua function
    * params index：cache function index
    *        result：result params
    * */
    public static native void sendInvoke(int index,String result);
}
