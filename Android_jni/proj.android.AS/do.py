import os, sys, time, shutil, subprocess, time
import getopt
import shutil
import commands
import re


def runCmd(cmd):
	print "cmd: " + cmd
	ret = os.system(cmd)
	if ret != 0:
		print "err cmd: " + cmd
		exit(0)

def createLocalFile():
	if not os.path.exists("./local.properties"):
		
		android = os.getenv("ANDROID_HOME_AS")

		if not android:
			android = os.getenv("ANDROID_SDK_ROOT")

		print "android  home",android
		f = open("./local.properties", 'wr+')
		ndkPath = os.path.join(android, 'ndk-bundle')
		print "android  ndk-bundle",ndkPath
		f.write('ndk.dir=' + ndkPath)
		f.write('\nsdk.dir=' + android)
		f.close

def build(root):
	# os.chdir('./LuNaWuYu.AS')

	runCmd('rm -rf ./*/build')

	createLocalFile()

	gradle = os.getenv("GRADLE_5_6_4")
	# runCmd("/home/moqikaka2/Tools/gradle-5.6.4/bin/gradle assembleRelease --info")
	runCmd(gradle + "/bin/gradle assembleRelease --info")
	#runCmd(gradle + "/bin/gradle assembleZsy1100Release --info")

def getGitSource():
	pro = subprocess.Popen(["git", "log", "-n", "1"], stdout = subprocess.PIPE)
	return pro.stdout.read().split("\n")[0].split(" ")[1]

def getAssets():
	debug = False
	size = "0"
	channel = "" 

	ndkRoot = os.getenv("NDK_ROOT_R11C")	
	# ndkRoot = os.getenv("NDK_ROOT_R21E")
	root = os.getcwd()

	os.chdir("../proj.android/")
	path = "./debug.make"
	if debug != os.path.exists(path):
		runCmd(ndkRoot + "/ndk-build clean NDK_MODULE_PATH=../../cocos2d-x:../../cocos2d-x/cocos/:../../cocos2d-x/external")
	if debug and not os.path.exists(path):
		file(path, "w").close()
	elif not debug and os.path.exists(path):
		os.remove(path)
	cmd = ndkRoot + "/ndk-build -j8 NDK_MODULE_PATH=../../cocos2d-x:../../cocos2d-x/cocos/:../../cocos2d-x/external NDK_DEBUG=1 " + (" COCOS2D_DEBUG=1 " if debug else " COCOS2D_DEBUG=0 ")
	runCmd(cmd)
	os.chdir(root)

	runCmd("rm -rf ./app/src/main/jniLibs")
	os.makedirs("./app/src/main/jniLibs/arm64-v8a")
	runCmd("cp -rf ../proj.android/libs/arm64-v8a/. ./app/src/main/jniLibs/arm64-v8a")
	# os.makedirs("./app/src/main/jniLibs/armeabi-v7a")
	# runCmd("cp -rf ../proj.android/libs/armeabi-v7a/. ./app/src/main/jniLibs/armeabi-v7a")
	# os.makedirs("./app/src/main/jniLibs/x86")
	# runCmd("cp -rf ../proj.android/libs/x86/. ./app/src/main/jniLibs/x86")
	#runCmd("rm -rf ./app/src/main/assets")

	# dst = os.path.join(root, "app/src/main/assets")
	# cmd = "python ../../../../Tools/bot_publish.py -d %s -t %s -s %s" % (dst, "debug" if debug else "release", size)
	# runCmd(cmd)
	# runCmd("cp -rf ./app/src/main/assets_ext/. ./app/src/main/assets")
	# runCmd("cp -rf ./../../../frameworks/IPlatform/Android/*.cfg ./app/src/main/assets")
	#getGitSource(root)

def getGitSource(root):
	os.chdir(root)
	path = os.path.abspath("../../../")
	os.chdir(path)
	#git log -n 1 | grep "commit" | awk '{print $2}'
	pro = subprocess.Popen(["git", "log", "-n", "1"], stdout = subprocess.PIPE)
	result = pro.stdout.read().split("\n")[0].split(" ")[1]
	os.chdir(root)

	path = os.path.join(root, "app/src/main/assets", "git.txt")
	fp = open(path, "w")
	fp.write(result)
	fp.close()

if __name__ == '__main__':
	root = os.getcwd()
	apksPath = os.path.join(root, "apks")
	# if not os.path.exists(apksPath):
	print "android apksPath ",apksPath
	if os.path.exists(apksPath):
		runCmd('rm -rf '+apksPath+"/*")
	getAssets()
	build(root)
