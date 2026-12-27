# SFG2 Mod Menu (buildable)

Android mod-menu skeleton with a native C++/JNI core. The UI exposes feature
switches; the native core stores feature state and is ready for game-specific
logic to be added in `apply_features()` (`modmenu/app/src/main/cpp/sfg2_core.cpp`).

## Build (local)
Android Studio -> open `modmenu/` -> SDK 34 + NDK 26.x + CMake 3.18+ -> Build.
APK: `modmenu/app/build/outputs/apk/debug/app-debug.apk`

## Build (CI)
The root `.github/workflows` builds this. Push to `main` (or run manually) ->
GitHub Actions builds the debug APK and uploads it as an artifact.

## Layout
- `modmenu/app/src/main/java/com/mod/menu` - menu UI + JNI bridge
- `modmenu/app/src/main/cpp` - native core (`sfg2_core.cpp`, `mm_jni.c`, `mm_core.h`, `CMakeLists.txt`)
