# Add project specific ProGuard rules here.
# You can control the set of applied configuration files using the
# proguardFiles setting in build.gradle.
#
# For more details, see
#   http://developer.android.com/guide/developing/tools/proguard.html

# If your project uses WebView with JS, uncomment the following
# and specify the fully qualified class name to the JavaScript interface
# class:
#-keepclassmembers class fqcn.of.javascript.interface.for.webview {
#   public *;
#}

# Uncomment this to preserve the line number information for
# debugging stack traces.
#-keepattributes SourceFile,LineNumberTable

# If you keep the line number information, uncomment this to
# hide the original source file name.
#-renamesourcefileattribute SourceFile
-keep public class * extends android.app.Activity
-keep public class * extends android.app.Application
-keep public class * extends android.app.Service
-keep public class * extends android.content.BroadcastReceiver
-keep public class * extends android.content.ContentProvider
-keep public class * extends android.app.backup.BackupAgentHelper
-keep public class * extends android.preference.Preference
-keep public class com.android.vending.licensing.ILicensingService
-keep public class com.qiqule.sdk.MQHttp2

-dontwarn android.support.v4.**
-dontwarn android.annotation

-keepclasseswithmembernames class * {
    native <methods>;
}

-keepclasseswithmembers class * {
    public <init>(android.content.Context, android.util.AttributeSet);
}

-keepclasseswithmembers class * {
    public <init>(android.content.Context, android.util.AttributeSet, int);
}

-keepclassmembers class * extends android.app.Activity {
   public void *(android.view.View);
}
-keepclassmembers enum * {
    public static **[] values();
    public static ** valueOf(java.lang.String);
}

-keep class * implements android.os.Parcelable {
  public static final android.os.Parcelable$Creator *;
}

-keepclassmembers class * {
   public <init>(org.json.JSONObject);
}

-keep class android.support.v4.**{*;}
-keepattributes *Annotation*, InnerClasses, Signature

-keep class org.cocos2dx.** {*;}
-keep class com.qiqule.sdk.RechargeInfo {
	public <fields>;
}

-keep class com.qiqule.sdk.IBase{*;}
-keep class com.qiqule.sdk.MQActivity{*;}
-keepnames class com.qiqule.sdk.MQHelper$* {*;}
-keep class com.qiqule.sdk.MQHelper {
	public static <fields>;
	public final <fields>;
	public <methods>;
}
-keep class com.qiqule.sdk.MQApplication {
}
-keep class com.qiqule.sdk.MQUtils {
	public <methods>;
	public static final <fields>;
}
-keep class com.qiqule.sdk.gson.** {*;}
-keep class com.qiqule.sdk.MQHandler {
	public <methods>;
}
-keep class com.qiqule.sdk.MQCrash {
	public <methods>;
}
-keep class com.qiqule.sdk.MQRecharge {
  <fields>;
}
-keep public abstract interface com.qiqule.sdk.MQHttpCallback {
	public <methods>;
}

-keep class com.testin.agent.** {*;}
-keep class com.qiqule.onekeyshare.** {*;}
-keep public class com.cocos.CCPush {*;}
-keep public class com.mjyun.push.analytics.Analytics4Push { *;}
-keep class com.yunva.** {*;}
-keep class de.greenrobot.** {*;}
-keep class com.chukong.** {*;}
-keep class com.ta.** {*;}
-keep class com.ut.** {*;}
-keep class cn.sharesdk.**{*;}
-keep class com.sina.**{*;}
-keep public class com.tencent.bugly.**{*;}
-keep class com.google.gson.** {*;}
-keep public class * extends android.app.Service
-keep public class * extends android.content.BroadcastReceiver
-keep class com.tendcloud.tenddata.**{*;}
-keepclassmembers class * extends java.io.Serializable {
    <fields>;
}
#-libraryjars libs/*.jar

# This is a configuration file for ProGuard.
# http://proguard.sourceforge.net/index.html#manual/usage.html

-dontusemixedcaseclassnames
-dontskipnonpubliclibraryclasses
-verbose

# Optimization is turned off by default. Dex does not like code run
# through the ProGuard optimize and preverify steps (and performs some
# of these optimizations on its own).
-dontoptimize
-dontpreverify
# Note that if you want to enable optimization, you cannot just
# include optimization flags in your own project configuration file;
# instead you will need to point to the
# "proguard-android-optimize.txt" file instead of this one from your
# project.properties file.
-printmapping proguard.map
-keepattributes SourceFile,LineNumberTable
-keepattributes *Annotation*
-keep public class com.google.vending.licensing.ILicensingService
-keep public class com.android.vending.licensing.ILicensingService

# For native methods, see http://proguard.sourceforge.net/manual/examples.html#native
-keepclasseswithmembernames class * {
    native <methods>;
}

# keep setters in Views so that animations can still work.
# see http://proguard.sourceforge.net/manual/examples.html#beans
-keepclassmembers public class * extends android.view.View {
   void set*(***);
   *** get*();
}

# We want to keep methods in Activity that could be used in the XML attribute onClick
-keepclassmembers class * extends android.app.Activity {
   public void *(android.view.View);
}

# For enumeration classes, see http://proguard.sourceforge.net/manual/examples.html#enumerations
-keepclassmembers enum * {
    public static **[] values();
    public static ** valueOf(java.lang.String);
}

-keep class * implements android.os.Parcelable {
  public static final android.os.Parcelable$Creator *;
}

-keepclassmembers class **.R$* {
    public static <fields>;
}

# The support library contains references to newer platform versions.
# Don't warn about those in case this app is linking against an older
# platform version.  We know about them, and they are safe.
-dontwarn android.support.**

-optimizationpasses 5
-dontusemixedcaseclassnames
-dontskipnonpubliclibraryclasses
-dontpreverify
-verbose
#-optimizations !code/simplification/arithmetic,!field/*,!class/merging/*

-keep public class * extends android.app.Activity
-keep public class * extends android.app.Application
-keep public class * extends android.app.Service
-keep public class * extends android.content.BroadcastReceiver
-keep public class * extends android.content.ContentProvider
-keep public class * extends android.app.backup.BackupAgentHelper
-keep public class * extends android.preference.Preference
-keep public class com.android.vending.licensing.ILicensingService
-keep class java.util.concurrent.ConcurrentHashMap

-dontwarn android.support.v4.**
-dontwarn android.annotation
-dontwarn java.util.concurrent.ConcurrentHashMap$KeySetView.*
-keepattributes *Annotation*, InnerClasses, Signature
-ignorewarnings

-keepclasseswithmembernames class * {
    native <methods>;
}

-keepclasseswithmembers class * {
    public <init>(android.content.Context, android.util.AttributeSet);
}

-keepclasseswithmembers class * {
    public <init>(android.content.Context, android.util.AttributeSet, int);
}

-keepclassmembers class * extends android.app.Activity {
   public void *(android.view.View);
}
-keepclassmembers enum * {
    public static **[] values();
    public static ** valueOf(java.lang.String);
}

-keep class * implements android.os.Parcelable {
  public static final android.os.Parcelable$Creator *;
}

-keepclassmembers class * {
   public <init>(org.json.JSONObject);
}

-keep class android.support.v4.**{*;}

-keep interface com.hy.mid { *; }
-keep class com.hy.mid.** {
	public *;
	protected *;
}
-keep class com.hy.sdk.HYHttp$LoginData {
	public *;
}
-keep class com.hy.sdk.* {
	public *;
}
-keep class com.hy.sdk.HYUser$UserItem {
	public *;
}
-keep class com.hy.sdk.HYUser$UserList {
	public *;
}
-keep class com.hy.sdk.ui.FloatView$JsInterface {
	public *;
}
-keep class com.hy.sdk.pay.WXSdkPayActivity {
  *;
}
-keep class com.hy.sdk.pay.WXSdkPayCallback$WxPayParams {
  public *;
}
-keep class com.hy.sdk.GoogleLoginActivity {
    public *;
}
-keep class com.hy.sdk.FacebookLoginActivity {
    public *;
}
-keep class com.hy.sdk.TwitterLoginActivity {
    public *;
}
-keep class twitter4j.** { *; }