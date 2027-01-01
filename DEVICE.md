# moko — single-device build: Amlogic p291

This fork is adjusted to **one machine only**. Everything else was removed
so the tree no longer carries support for other devices/platforms/languages.

## Target device (from Device Info HW report)

| | |
|---|---|
| Device | Amlogic `p291` (Android TV box, fingerprint `Amlogic/u211/...`) |
| SoC | Amlogic S905 series, Cortex-A53 x4, 100–1000 MHz |
| ABI | 32-bit `armeabi-v7a` (`armv7l`), NEON |
| GPU | Mali-450 MP2, OpenGL ES 2.0 only |
| Android | 9 (API 28, codename Pie), kernel 4.9.113 |
| RAM / flash | 1 GB / 8 GB |
| Display | 1280x720 @ 60 Hz (panel reports 720x1280, mdpi) |
| Codecs | Amlogic OMX `avc`, `hevc`, `vp9`, `mpeg4`, `vc1`, ... (hardware via MediaCodec) |
| Input | IR remote (`aml_keypad`), HDMI-CEC, Bluetooth remote |
| Audio | AudioTrack sink (`AESinkAUDIOTRACK`) |

Build consequences, enforced in CMake so a wrong-target build fails fast:

* `CMakeLists.txt` refuses to configure unless `CORE_SYSTEM_NAME=android`
  and an Android NDK toolchain file is used.
* `cmake/scripts/android/ArchSetup.cmake` refuses any CPU other than
  `armeabi-v7a` (no arm64-v8a / x86 / x86_64).
* `cmake/platform/android/android.cmake` sets `TARGET_MINSDK 28`.
* Render system stays OpenGL ES (`gles`); there is no desktop GL path.

## Build (armeabi-v7a)

See `docs/README.Android.md`, using the 32-bit host triplet
`arm-linux-androideabi` (`tools/buildsteps/android/` is the remaining
buildstep; the arm64/x86 buildsteps were deleted). In short: build the
depends for `arm-linux-androideabi` with an NDK whose API level is 28+,
then configure Kodi with that toolchain and `-DWITH_CPU=armeabi-v7a`.

## What was removed

### Platforms other than this machine

Deleted, among others:

* `project/` (Windows installer / MSYS2 build dependencies)
* `.github/` (CI for all platforms)
* `cmake/platform/{windows,windowsstore,linux,osx,darwin_embedded,ios/tvos,wasm,freebsd}`
  — only `cmake/platform/android/` remains
* `cmake/scripts/{windows,linux,osx,darwin*,wasm,webos,freebsd}` — only
  `android/` + `common/` remain (the former `linux/Macros.cmake` content,
  used by Android, was moved into `cmake/scripts/android/Macros.cmake`)
* `cmake/treedata/{windows,linux,osx,darwin_embedded,wasm,freebsd,windowsstore}`,
  `cmake/installdata/{windows,linux,osx,darwin_embedded,wasm,windowsstore}`,
  `cmake/cpack/` (Debian packaging), `cmake/addons/depends/windows`
* `xbmc/platform/{win32,win10,darwin,freebsd,wasm}` and everything in
  `xbmc/platform/linux/` except `peripherals/` + `threads/`, which the
  Android build still compiles (`cmake/treedata/android/subdirs.txt`).
  `xbmc/platform/posix/` also remains: it is the shared POSIX layer the
  Android target is built on (`PLATFORMDEFS_DIR`), not a runnable platform.
* `xbmc/windowing/{X11,wayland,gbm,windows,win10,osx,ios,tvos,wasm,linux}`
  — only `android/` remains; `xbmc/rendering/dx` (DirectX) removed
* Non-Android audio sinks (ALSA, PulseAudio, PipeWire, CoreAudio,
  WASAPI/XAudio/DirectSound, OSS, Sndio, Wasm) — only AudioTrack + NULL
* `xbmc/cores/VideoPlayer/Process/{X11,gbm,ios,osx,wasm,wayland,windows}`
  — only `android/` (MediaCodec) remains
* `tools/{windows,darwin,wasm,webOS,Linux,EventClients}` and the
  non-Android `tools/buildsteps/*` (incl. `android-arm64-v8a`,
  `android-x86_64`, `androidx86`)
* `system/settings/{windows,win32,win10,linux,darwin*,osx,freebsd,wasm,webos}.xml`
  — only `android.xml` + `settings.xml` remain
* Build docs for other OSes (`docs/README.{Windows,macOS,iOS,tvOS,Linux,
  Fedora,Ubuntu,openSUSE,FreeBSD,RaspberryPi,Tizen,WASM,webOS}.md`)

### Languages other than English

* All `resource.language.*` packs except `en_gb` were deleted from every
  addon and from the Estuary skin (1042 packs).
* The UI language is locked: `CLanguageLoader::Load()` always loads
  `resource.language.en_gb`, and the language setting in
  `system/settings/settings.xml` is hidden (`<visible>false</visible>`),
  so migrated userdata with another locale still ends up in English.
  (Audio/subtitle stream-language preferences are playback metadata,
  not UI language, and are unaffected.)

### Media / Games / PVR & Live TV features

Removed as far as they are separable without rewriting the player core:

* Settings sections `media`, `games`, `pvr` deleted from
  `system/settings/settings.xml` (the Settings screen now only has
  Player, Services, System, Interface) and the corresponding tiles
  (Media / PVR & Live TV / Games) removed from the skin's Settings window.
* Home menu: Games, TV (Live TV) and Radio items and their widgets
  removed from Estuary `Home.xml`; the games widget under Add-ons and
  every PVR widget removed; `WidgetListPVR` definition and the
  TV/Radio widget settings in `Includes_SettingsDialog.xml` removed;
  main-menu toggles for TV/Radio/Games removed from `SkinSettings.xml`.
* Skin windows deleted: `MyGames.xml`, `MyPVR*.xml`, `DialogPVR*.xml`,
  `DialogGameControllers.xml`, `GameOSD.xml`, `Includes_Games.xml`
  (and the PVR sidebar definitions in `Includes_MediaMenu.xml`).
* Addons deleted: `game.controller.*` (4), `kodi.binary.instance.game`,
  `kodi.binary.instance.pvr`, and their entries in
  `system/addon-manifest.xml` / `cmake/installdata/common/addons.txt`.
* Game keymaps (`system/keymaps/joystick.xml`, `gamepad.xml`) deleted.
* With the `games` settings section gone, `gamesgeneral.enable` has no
  definition and evaluates to false, so Games stay disabled; with no PVR
  client addons shipped and the `pvr` section gone, PVR & Live TV cannot
  be configured or enabled from the UI.

Known residual (deliberate): the C++ subsystems `xbmc/pvr/`,
`xbmc/games/`, `xbmc/cores/RetroPlayer/` and the video/music libraries
(`xbmc/video/`, `xbmc/music/`) are still compiled in but unreachable from
the UI. Deleting them outright cascades into ~50 core files
(26 files reference `PVRManager` alone, plus `PlayerCoreFactory`,
`GUIWindowManager`, `ServiceManager`, JSON-RPC `PVROperations`, ...)
and into the Movies/TV Shows/Music windows that share the media
database code, i.e. it would leave a player that cannot play library
media. Removing those subsystems is a separate refactor, not done here.

### Tuning for this hardware (1 GB RAM, 720p, Mali-450)

* `filecache.memorysize` default 64 MB → **20 MB** (`system/settings/settings.xml`)
* New `system/advancedsettings.xml` (installed via
  `cmake/installdata/common/common.txt`): `fanartres 720` (was 1080),
  `imageres 512` (was 720), `shoutcastart false`. A userdata
  `advancedsettings.xml` on the device still overrides these.

## Updates (apup `update.json` pattern)

Moko uses the same app-update pattern as `patrickbuhagiar24/apup`/`youtv`
(see `.github/workflows/CI.yml`):

1. **Rolling `nightly` release** on this repo, rewritten by CI on every push
   to `master` (and manual runs). It holds one APK, `Moko-armeabi-v7a.apk`,
   plus an `update.json` manifest with only `versionCode` and `sha256`,
   exactly like apup's own nightly manifest. Everything else is fixed
   by the Apup `UpdateTarget` (`applicationId` `org.xbmc.kodi`, APK
   file name `Moko-armeabi-v7a.apk`) or read from the downloaded APK
   itself (package, minSdk 28, ABI `armeabi-v7a`).
2. **Monotonic versionCode.** Android base from `VERSION_CODE` in
   `version.txt` (22.90.701 -> 2290701) plus the GitHub Actions run_number,
   via `MOKO_NIGHTLY_RUN_NUMBER` in `cmake/scripts/android/Install.cmake`;
   the version name gets a `-nightly-<run_number>` suffix
   (e.g. `23.0-ALPHA1-nightly-42`).
3. **Check/download/verify/install** is Apup's job, unchanged: it fetches
   the manifest below, compares `versionCode` with the installed app,
   then downloads and verifies the APK against the fixed target
   (applicationId/ABI/APK file name, size floor, SHA-256, package,
   minSdk — the APK's own
   `versionCode` must equal the manifest's exactly), and hands the APK to
   the system installer. CI mirrors those checks in a
   "Verify APK against Apup checks" step (aapt2 badging + ABI listing), so
   a nightly Apup would reject is never published.

   Constants for a Moko card in Apup (`UpdateTarget`):

   | | |
   |---|---|
   | id | `moko` |
   | applicationId | `org.xbmc.kodi` |
   | manifest URL | `https://github.com/patrickbuhagiar24/moko/releases/download/nightly/update.json` |
   | APK base URL | `https://github.com/patrickbuhagiar24/moko/releases/download/nightly/` |
   | apk file name | `Moko-armeabi-v7a.apk` |

Signing: Android only installs an update over an existing install when the
signing key is the same, so every nightly must keep one key. Prefer the
same repo secrets as apup/youtv (`SIGNING_KEY`, `KEY_STORE_PASSWORD`,
`ALIAS`, `KEY_PASSWORD`). Without them CI signs with a debug keystore that
is cached between runs, which keeps that key stable enough for
update-over-update installs. Either way, the first switch from an official
Kodi build (different signing key, possibly higher versionCode) is a fresh
install: uninstall the official build once, then take the nightly from
Apup.

## Settings, Profiles and main-menu cleanup

Settings pages removed from `system/settings/settings.xml` (the skin's
SettingsCategory pages are generated from it, so they disappear too):

* **System:** Input, Internet access, Power saving
* **Services:** General, Control, UPnP / DLNA, AirPlay, SMB Client,
  NFS Client, Weather. Only **Caching** remains (it holds the
  `filecache.memorysize` p291 tuning above).
* **Interface:** Screensaver
* **Player:** Music, Discs, Pictures. Videos, Language, Subtitles and
  Advanced remain.

**Profiles:** the Settings tile, `SettingsProfile.xml` window and its
icon are gone. The login screen window itself remains in the skin for
devices that already have multiple profiles.

**Main (home) menu:** the Music, Disc, Pictures and Weather items and
their widget groups are removed, along with their skin toggles
(main-menu switches, music widget toggles, the weather-info switch and
image-pack selectors, top-bar weather info). The Weather window
(`MyWeather.xml`), its widget includes and weather icons were deleted
with the last item that opened them. Remaining home items: Movies,
TV Shows, Music Videos (a video-library node, so the Videos player
settings apply), Add-ons, Videos, Favorites.

Residuals, same as before: these are UI-level removals. The C++
engines behind the deleted settings (screensaver, input devices,
power management, network services, music/picture libraries) are
still compiled with their defaults and reachable only in code; the
Music/Pictures skin windows remain but are no longer opened from the
home menu.
