# MCLA Recompiled (Xbox 360 -> PC Windows x64)

Native static recompilation port of **Midnight Club: Los Angeles** (RAGE Engine) for Windows x64 using **XenonRecomp**, CMake, and `clang-cl`.

## Title Screen Preview (Direct3D 11 @ 60 FPS)
<img width="1919" height="1046" alt="Screenshot_1" src="https://github.com/user-attachments/assets/cd0692fa-11b5-437c-8168-23418a1b9d42" />


## Current Status
- [x] **XEX Loader & Decompression:** Native loading (`Base=0x82000000`) with 30,168 RAGE functions and 246 Xbox 360 kernel imports linked.
- [x] **Memory Manager & RSC5 Streaming:** Virtual (`0x41000000`) and Xenos physical memory (`0xA0000000`-`0xB9E00000`) allocation + native C++ streaming `DEFLATE/zlib` decompression.
- [x] **Filesystem:** RPF archive mounting (`xarchive_audlo.rpf`, `xarchive_cache.rpf`).
- [x] **Threading & Kernel Sync:** 16 RAGE worker threads spawned and synchronized stably without crashes.
- [x] **2D/UI Renderer (Direct3D 11):** Win32 + D3D11 SwapChain (`1280x720`), HLSL shaders, Xenos 2D texture untiling (`DXT1`/`DXT3`/`DXT5`/`RGBA`), reaching the **Title Screen (`PRESS START`)** at 60 FPS.
- [ ] **Input (`XamInputGetKeystroke` / `XNotifyGetNext`):** Accepting `START` input on the Title Screen to enter the main menu.
- [ ] **3D Scene & Audio:** Full 3D geometry draw calls (`TRIANGLELIST`) and `XAudio2` / `XMA` audio output.


## Building
1. Recompile the game executable using **XenonRecomp** into `ppc/`.
2. Configure and build with CMake + `clang-cl` (Visual Studio 2022 x64):
```bat
cmake -B out/build/x64-Release -G Ninja
cmake --build out/build/x64-Release
```
3. Place your legally extracted game files (`default.xex` and `.rpf` archives) inside `EXTRAIDO/midmets4/`.

## Legal Notice
This repository contains **no copyrighted game assets, XEX binaries, or RPF archives**. You must provide your own legally dumped copy of the game.

## Support the Project
If you want to support the development of this port:
[![Donate with PayPal](https://img.shields.io/badge/Donate-PayPal-blue.svg)](https://www.paypal.me/nachogutierrez850)
