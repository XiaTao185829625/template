
cc.FileUtils:getInstance():setPopupNotify(false)

require "config"
require "cocos.init"

local function main()

    addLuaFunction("luaDump",function(str)
        dump("这个方法是lua文件注册的打印方法"..str)
    end)

    addLuaFunction("luaDump2",function(str)
        dump("这个方法是lua2文件注册的打印方法"..str)
    end)
    require("app.MyApp"):create():run()
end

local status, msg = xpcall(main, __G__TRACKBACK__)
if not status then
    print(msg)
end
