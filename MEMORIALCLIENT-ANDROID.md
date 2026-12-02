# MemorialClient Android integration (experimental)

This source tree is based on the supplied DDNet source archive and integrates the supplied `fluffytw-16.2.2` module. The Android launcher label is changed to MemorialClient.

## Included changes
- Added `src/game/client/fluffytw/` from the supplied module.
- Added the module to the client source list through CMake.
- Initialized `FHelper` and `FConfig` from `CGameClient::OnConsoleInit`.
- Connected the module bot/aim routine to `CControls::SnapInput`. Its aimbot remains disabled by default because `FConfig::AimbotCfg::enabled` defaults to `false`.
- Connected the FOV visual renderer to the local-player render path. ESP/FOV remain disabled by default.
- Changed Android launcher label to MemorialClient; the internal Java namespace and native library name are deliberately unchanged to avoid breaking JNI loading.

## Important limitations
- This is a source integration attempt, **not a compiled or tested APK**. No Android SDK/NDK, Gradle build environment, or Android `ddnet-libs` submodule was supplied in this workspace.
- The supplied `fluffytw` code targets an older DDNet API. A few direct collision-field accesses were updated to current getters, but additional compiler errors may remain and need fixing in an Android build environment.
- The supplied AegisClient APK contains a prebuilt `libDDNet.so`; its proprietary/compiled features cannot be cleanly transplanted as source from the APK. This project integrates the source module you supplied, not a decompilation of AegisClient.
- Feature settings are currently defaults in `FConfig`; a proper in-game settings UI/console commands still need to be added.

## Build prerequisites
Follow `docs/BUILDING-android.md`. The upstream instructions require Android SDK/NDK, OpenJDK 21, Rust stable (the document currently specifies 1.92.0), `cargo-ndk`, Android Rust targets, Ninja, CMake 3.22.1, and the `ddnet-libs` Android submodule. Build for `arm64-v8a` / `aarch64-linux-android` for the HONOR 200.

## Source module license
The original module license is included as `src/game/client/fluffytw/LICENSE`. Check its terms before redistributing binaries.

## Added in the next integration pass

The client registers these local console settings (all feature toggles default to off):

- `memorial_aim 0|1` — toggle aim assist.
- `memorial_silent 0|1` — toggle silent aim mode.
- `memorial_hook_visible 0|1` — toggle visible hook assist.
- `memorial_edge_scan 0|1` — toggle edge scanning.
- `memorial_fov 1..180` — set the field-of-view value (clamped).
- `memorial_accuracy 1..20` — set scan accuracy (clamped to avoid a zero divisor).
- `memorial_scan_type 0..2` — choose scan type.
- `memorial_esp 0|1` — toggle the visuals module.
- `memorial_draw_fov 0|1` — toggle the FOV overlay.

These are console commands, not yet a graphical settings page. The Android package was not built in this environment.

## Android build command for MemorialClient

After installing the prerequisites from `docs/BUILDING-android.md`, initializing the `ddnet-libs` submodule and its Android libraries, run from the repository root:

```bash
scripts/android/cmake_android.sh arm64 MemorialClient org.memorialclient.client Release build-memorial-arm64
```

The upstream Android script uses the second argument as the APK/library basename and the third as the Android application ID. This targets 64-bit ARM devices such as the HONOR 200. The launcher icon is still the upstream DDNet icon; only the app name/package are set by the build arguments.
