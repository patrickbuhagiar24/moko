![Kodi Logo](docs/resources/banner.png)

<p align="center">
  <a href="https://github.com/patrickbuhagiar24/moko/actions/workflows/CI.yml"><img alt="Build Moko APK" src="https://github.com/patrickbuhagiar24/moko/actions/workflows/CI.yml/badge.svg?style=flat-square"></a>
  <a href="LICENSE.md"><img alt="License" src="https://img.shields.io/badge/license-GPLv2-blue.svg?style=flat-square"></a>
  <a href="https://github.com/patrickbuhagiar24/moko/releases/tag/nightly"><img alt="Nightly release" src="https://img.shields.io/badge/release-nightly-brightgreen.svg?style=flat-square"></a>
</p>

<h1 align="center">
  Moko — Kodi, tuned for one TV box
</h1>

**Moko** is a fork of [Kodi](https://kodi.tv) (based on Kodi 23) stripped
down and tuned for exactly one machine: the **Amlogic p291** Android TV
box (see [`DEVICE.md`](DEVICE.md)). Everything the box does not need —
other platforms, other CPU architectures, other languages, PVR, games,
music and picture libraries — has been removed, so the tree carries only
what this single device uses: a video player.

## Target device

| | |
|---|---|
| Device | Amlogic `p291` (Android TV box) |
| SoC | Amlogic S905 series, Cortex-A53 ×4 @ 100–1000 MHz |
| ABI | 32-bit `armeabi-v7a` (NEON) — the only ABI built |
| GPU | Mali-450 MP2, OpenGL ES 2.0 |
| Android | 9 (API 28), kernel 4.9.113 |
| RAM / flash | 1 GB / 8 GB |
| Display | 1280×720 @ 60 Hz |
| Codecs | Hardware decode via MediaCodec (H.264 / HEVC / VP9 / MPEG-4 / VC-1) |
| Input | IR remote, HDMI-CEC, Bluetooth remote |
| Audio output | Android AudioTrack (`AESinkAUDIOTRACK`) |

The build enforces this target: CMake refuses to configure for anything
other than Android with an NDK toolchain, refuses any CPU other than
`armeabi-v7a`, and `TARGET_MINSDK` is 28. A wrong-target build fails fast
instead of producing an APK the box cannot run.

## What Moko is — and is not

* **A video player.** The Estuary home menu keeps only Movies, TV Shows,
  Music Videos, Videos, Add-ons and Favorites; the video library and
  file playback are the whole point of the fork.
* **Android-only, English-only.** Windows/Linux/macOS/iOS/webOS targets
  and every `resource.language.*` pack except `en_gb` were deleted, and
  the UI language is locked to English (en_GB).
* **Removed upstream features:** PVR & Live TV, games / RetroPlayer,
  the music library, the picture library, weather, and the settings
  pages behind them (the Settings screen now has only Player, Services,
  System and Interface). See `DEVICE.md` for the full removal list.

### Tuning for this hardware

With 1 GB RAM and a 720p Mali-450 GPU, defaults are adjusted in-tree:

* file-cache memory default lowered from 64 MB to **20 MB**
* shipped `advancedsettings.xml`: fanart resolution 720 (was 1080),
  image resolution 512 (was 720)
* the Estuary skin is pruned to the windows the video-only UI opens

## Install & updates

Download **`Moko-armeabi-v7a.apk`** from the rolling
[nightly release](https://github.com/patrickbuhagiar24/moko/releases/tag/nightly).
The release is rewritten by CI on every push to `master` and holds exactly
one APK plus an `update.json` manifest with only `versionCode` and
`sha256` — exactly like apup's own nightly manifest (everything else is
fixed by the Apup target or read from the APK itself) — following the
same update pattern as
[`patrickbuhagiar24/apup`](https://github.com/patrickbuhagiar24/apup):

* **versionCode is monotonic** — the `VERSION_CODE` base from
  `version.txt` plus the CI run number — and the version name carries a
  `-nightly-<run_number>` suffix.
* **Updating via Apup is recommended.** Apup fetches the manifest,
  verifies the APK (SHA-256, size, package, ABI, minSdk) and installs it
  over the previous nightly. CI mirrors those checks before publishing,
  so a nightly Apup would reject is never released.

Constants for a Moko card in Apup (`UpdateTarget`):

| | |
|---|---|
| id | `moko` |
| applicationId | `org.xbmc.kodi` |
| manifest URL | `https://github.com/patrickbuhagiar24/moko/releases/download/nightly/update.json` |
| APK base URL | `https://github.com/patrickbuhagiar24/moko/releases/download/nightly/` |
| apk file name | `Moko-armeabi-v7a.apk` |

Moko keeps the upstream `org.xbmc.kodi` application id but is signed with
the project key, not the official Kodi key. So the **first** switch from
an official Kodi build is a fresh install (uninstall the official build
once); after that, nightlies update in place.

## Building

The supported build is the GitHub Actions workflow in
[`.github/workflows/CI.yml`](.github/workflows/CI.yml): it builds on every
pull request, and publishes the nightly on every push to `master`. It
pins JDK 21, Android SDK platform 37 / build-tools 37.0.0 and NDK
28.2.13676358, and builds the depends for `--with-ndk-api=28` with
`-DWITH_CPU=armeabi-v7a`.

For a manual local build, follow [`docs/README.Android.md`](docs/README.Android.md)
(32-bit `arm-linux-androideabi` depends, then configure with the NDK
toolchain) and read the "Build consequences" section of
[`DEVICE.md`](DEVICE.md) first — the CMake guards described there are
intentional.

**Signing (CI):** nightlies are signed with one stable key so updates
install over the previous nightly. CI uses only these repository secrets —
`BASE64_PKCS12_KEYSTORE`, `PASSWORD_KEYSTORE`, `ALIAS_KEYSTORE` — and
fails if they are not set. Set the same three secrets on your own fork;
never commit a keystore.

## Contributing

Pull requests are welcome against this repository, within the
single-device scope above: Android / `armeabi-v7a` / API 28+, en_GB,
video-only. Changes meant for upstream Kodi itself belong in
[xbmc/xbmc](https://github.com/xbmc/xbmc/issues) instead — Moko
carries deep removals, so upstream code does not always apply cleanly
here. Kodi's own [`docs/CONTRIBUTING.md`](docs/CONTRIBUTING.md) covers the
general coding guidelines this fork started from.

## Acknowledgements

Moko is based on **Kodi**, created by the XBMC Foundation and its
volunteers: the developers who wrote Kodi and the libraries it builds on,
the translators behind the original international builds, and the wider
Kodi community and add-on authors. Their work is what makes this fork
possible; Moko just aims it at one TV box.

## License

Moko is **[GPLv2 licensed](LICENSE.md)**, like Kodi upstream. You may use,
distribute and copy it under the license terms.
