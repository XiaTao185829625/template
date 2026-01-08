package org.cocos2dx.lua;

import android.util.Log;

import java.util.HashMap;

public class AndroidHandler {

    static HashMap<String, Integer> cacheLuaFunctionName = new HashMap();

    /*
    * synchronized c++ calls function
    * */
    public static String AndroidInvoke(String params) {

        Log.d("invoke_tag", "AndroidInvoke JAVA return string function, received Params:" + params);

        if (cacheLuaFunctionName.containsKey("luaDump3")) {
            SendLuaInvoke.sendInvoke(cacheLuaFunctionName.get("luaDump3"), "result code  1");
        }

        return "return String code";
    }


    /*
    * cache lua function MethodName and index
    * */
    public static int AndroidInvoke(String key, int index) {
        Log.d("invoke_tag", " cache object index function");

        if (!cacheLuaFunctionName.containsKey(key)) {
            cacheLuaFunctionName.put(key, index);
        } else {
            Log.e("invoke_tag", "cache fail ，already exists");
            return 0;
        }
        Log.e("invoke_tag", "AndroidInvoke cacheLuaFunctionName: " + cacheLuaFunctionName);
        return 1;
    }

}
