
local MyApp = class("MyApp", cc.load("mvc").AppBase)

function MyApp:onCreate()
    math.randomseed(os.time())
    addLuaFunction("luaDump3",function(str)
                dump("这个方法是lua3文件注册的打印方法"..str)
        end)

    invoke("11111","222222",function(str)
        dump("invoke callback dump"..str)
    end)
end

return MyApp
