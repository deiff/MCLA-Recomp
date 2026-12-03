# MCLA Recompiled (Xbox 360 -> PC Windows x64)

Native static recompilation port of **Midnight Club: Los Angeles** (RAGE Engine) for Windows x64 using **XenonRecomp**, CMake, and `clang-cl`.

## Current Status
- [x] Native XEX loader & decompression (`Base=0x82000000`, 30,168 RAGE functions linked)
- [x] Xbox 360 Virtual & Physical memory manager (`0x41000000` / `0xA0000000`-`0xB8800000`)
- [x] RPF filesystem mounting (`xarchive_audlo.rpf`, `xarchive_cache.rpf`)
- [x] Multi-threaded RAGE worker & GPU threads initialization (`VdInitializeEngines`, EDRAM/HSIO)
- [ ] Kernel semaphore/task queue synchronization (`sub_821C90C0` - In Progress)
- [ ] Graphics backend (Xenos PM4 -> D3D11 / Vulkan)
- [ ] XInput & XAudio2 integration

## Legal Notice
This repository contains **no copyrighted game assets, XEX binaries, or RPF archives**. You must provide your own legally dumped copy of the game.

## Support the Project
If you want to support the development of this port:
[![Donate with PayPal](https://img.shields.io/badge/Donate-PayPal-blue.svg)](https://www.paypal.me/nachogutierrez850)
