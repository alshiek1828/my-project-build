package com.mod.menu;

public final class NativeBridge {
    static { System.loadLibrary("modmenu"); }
    public static native int nativeInit();
    public static native void nativeSetFeature(String key, boolean on);
    public static native void nativeSetFloat(String key, float v);
    public static native int nativeSnapshot(float[] out);
    public static native String nativeStatus();
    public static native void nativeAction(String key);
    public static native void nativeMaintenance(boolean on);
}
