#include "../ppc/ppc_config.h"
#include "../ppc/ppc_context.h"
#include <windows.h>
#include <cstdio>
#include <cstdint>
#include <cstring>
#include <string>
#include <vector>
#include <unordered_map>
#include <mutex>
#include <atomic>

static std::mutex g_handleMutex;
static std::unordered_map<uint32_t, HANDLE> g_handles;
static std::unordered_map<uint32_t, uint32_t> g_handleToGuestObj;
static std::atomic<uint32_t> g_nextHandleId{ 0x80001000 };

static uint32_t RegisterHandle(HANDLE h) {
    if (!h || h == INVALID_HANDLE_VALUE) return 0;
    uint32_t id = g_nextHandleId.fetch_add(4);
    std::lock_guard<std::mutex> lock(g_handleMutex);
    g_handles[id] = h;
    return id;
}

static HANDLE LookupHandle(uint32_t id) {
    std::lock_guard<std::mutex> lock(g_handleMutex);
    auto it = g_handles.find(id);
    return (it != g_handles.end()) ? it->second : nullptr;
}

static uint32_t AlignUp(uint32_t val, uint32_t align) {
    return (val + align - 1) & ~(align - 1);
}

static std::atomic<uint32_t> g_nextVirtualAddr{ 0x41000000 };
static std::atomic<uint32_t> g_nextPhysicalAddr{ 0xA0000000 };

PPC_FUNC(__imp__NtAllocateVirtualMemory) {
    uint32_t baseAddrPtr = ctx.r3.u32;
    uint32_t sizePtr = ctx.r5.u32;
    uint32_t reqBase = baseAddrPtr ? PPC_LOAD_U32(baseAddrPtr) : 0;
    uint32_t reqSize = sizePtr ? PPC_LOAD_U32(sizePtr) : 0x10000;
    uint32_t alignedSize = AlignUp(reqSize ? reqSize : 0x10000, 0x10000);
    uint32_t addr = reqBase ? (reqBase & ~0xFFFF) : g_nextVirtualAddr.fetch_add(alignedSize);
    if (baseAddrPtr) PPC_STORE_U32(baseAddrPtr, addr);
    if (sizePtr) PPC_STORE_U32(sizePtr, alignedSize);
    printf("[MEM] NtAllocateVirtualMemory -> Dir=0x%08X | Tam=%u KB\n", addr, alignedSize / 1024);
    fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__NtFreeVirtualMemory) { ctx.r3.u64 = 0; }



PPC_FUNC(__imp__MmFreePhysicalMemory) { ctx.r3.u64 = 0; }

PPC_FUNC(__imp__MmQueryStatistics) {
    if (ctx.r3.u32) {
        memset(base + ctx.r3.u32, 0, 108);
        PPC_STORE_U32(ctx.r3.u32 + 0, 108);
        PPC_STORE_U32(ctx.r3.u32 + 4, 131072);
        PPC_STORE_U32(ctx.r3.u32 + 8, 65536);
    }
    ctx.r3.u64 = 0;
}
PPC_FUNC(__imp__MmGetPhysicalAddress) { ctx.r3.u64 = ctx.r3.u32 & 0x1FFFFFFF; }


PPC_FUNC(__imp__NtSetEvent) {
    HANDLE h = LookupHandle(ctx.r3.u32);
    if (h) SetEvent(h);
    if (ctx.r4.u32) PPC_STORE_U32(ctx.r4.u32, 0);
    ctx.r3.u64 = 0;
}
PPC_FUNC(__imp__NtClearEvent) { HANDLE h = LookupHandle(ctx.r3.u32); if (h) ResetEvent(h); ctx.r3.u64 = 0; }
PPC_FUNC(__imp__NtPulseEvent) { HANDLE h = LookupHandle(ctx.r3.u32); if (h) PulseEvent(h); ctx.r3.u64 = 0; }

PPC_FUNC(__imp__NtReleaseSemaphore) {
    HANDLE h = LookupHandle(ctx.r3.u32);
    LONG prev = 0;
    if (h) ReleaseSemaphore(h, ctx.r4.s32 > 0 ? ctx.r4.s32 : 1, &prev);
    if (ctx.r5.u32) PPC_STORE_U32(ctx.r5.u32, prev);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__NtReleaseMutant) { HANDLE h = LookupHandle(ctx.r3.u32); if (h) ReleaseMutex(h); ctx.r3.u64 = 0; }



static std::mutex g_keObjMutex;
static std::unordered_map<uint32_t, HANDLE> g_keObjects;
static HANDLE GetOrCreateKeSemaphore(uint32_t ptr, int32_t initC = 0, int32_t maxC = 1024) {
    std::lock_guard<std::mutex> lock(g_keObjMutex);
    auto it = g_keObjects.find(ptr);
    if (it != g_keObjects.end()) return it->second;
    HANDLE h = CreateSemaphoreW(nullptr, initC, maxC > 0 ? maxC : 1024, nullptr);
    g_keObjects[ptr] = h;
    return h;
}
static HANDLE GetOrCreateKeEvent(uint32_t ptr, BOOL mr = TRUE, BOOL st = FALSE) {
    std::lock_guard<std::mutex> lock(g_keObjMutex);
    auto it = g_keObjects.find(ptr);
    if (it != g_keObjects.end()) return it->second;
    HANDLE h = CreateEventW(nullptr, mr, st, nullptr);
    g_keObjects[ptr] = h;
    return h;
}
PPC_FUNC(__imp__KeInitializeSemaphore) { GetOrCreateKeSemaphore(ctx.r3.u32, ctx.r4.s32, ctx.r5.s32); ctx.r3.u64 = 0; }
PPC_FUNC(__imp__KeReleaseSemaphore) {
    HANDLE h = GetOrCreateKeSemaphore(ctx.r3.u32);
    LONG prev = 0;
    if (h) ReleaseSemaphore(h, ctx.r5.s32 > 0 ? ctx.r5.s32 : 1, &prev);
    ctx.r3.u64 = prev;
}
PPC_FUNC(__imp__KeInitializeEvent) { GetOrCreateKeEvent(ctx.r3.u32, ctx.r4.u32 == 0, ctx.r5.u32 != 0); ctx.r3.u64 = 0; }
PPC_FUNC(__imp__KeSetEvent) { HANDLE h = GetOrCreateKeEvent(ctx.r3.u32); if (h) SetEvent(h); ctx.r3.u64 = 0; }
PPC_FUNC(__imp__KeResetEvent) { HANDLE h = GetOrCreateKeEvent(ctx.r3.u32); if (h) ResetEvent(h); ctx.r3.u64 = 0; }

static std::atomic<uint32_t> g_nextTlsSlot{ 1 };
static thread_local std::unordered_map<uint32_t, uint32_t> t_tlsValues;
PPC_FUNC(__imp__KeTlsAlloc) { ctx.r3.u64 = g_nextTlsSlot.fetch_add(1); }
PPC_FUNC(__imp__KeTlsFree) { ctx.r3.u64 = 1; }
PPC_FUNC(__imp__KeTlsGetValue) { auto it = t_tlsValues.find(ctx.r3.u32); ctx.r3.u64 = (it != t_tlsValues.end()) ? it->second : 0; }
PPC_FUNC(__imp__KeTlsSetValue) { t_tlsValues[ctx.r3.u32] = ctx.r4.u32; ctx.r3.u64 = 1; }


PPC_FUNC(__imp__KeQuerySystemTime) {
    FILETIME ft; GetSystemTimeAsFileTime(&ft);
    if (ctx.r3.u32) PPC_STORE_U64(ctx.r3.u32, ((uint64_t)ft.dwHighDateTime << 32) | ft.dwLowDateTime);
    ctx.r3.u64 = 0;
}
PPC_FUNC(__imp__RtlInitializeCriticalSection) { if (ctx.r3.u32) memset(base + ctx.r3.u32, 0, 28); ctx.r3.u64 = 0; }
PPC_FUNC(__imp__RtlInitializeCriticalSectionAndSpinCount) { if (ctx.r3.u32) memset(base + ctx.r3.u32, 0, 28); ctx.r3.u64 = 0; }

PPC_FUNC(__imp__RtlLeaveCriticalSection) { ctx.r3.u64 = 0; }
PPC_FUNC(__imp__RtlTryEnterCriticalSection) { ctx.r3.u64 = 1; }

PPC_FUNC(__imp__XexCheckExecutablePrivilege) { ctx.r3.u64 = 1; }
PPC_FUNC(__imp__XexGetModuleHandle) {
    const char* name = ctx.r3.u32 ? (const char*)(base + ctx.r3.u32) : "(null)";
    if (ctx.r4.u32) PPC_STORE_U32(ctx.r4.u32, (_stricmp(name, "xam.xex") == 0) ? 0x90000001 : 0x90000002);
    ctx.r3.u64 = 0;
}
PPC_FUNC(__imp__XexGetProcedureAddress) {
    if (ctx.r5.u32) PPC_STORE_U32(ctx.r5.u32, 0);
    ctx.r3.u64 = 0xC000007A;
}
PPC_FUNC(__imp__XGetLanguage) { ctx.r3.u64 = 3; }
PPC_FUNC(__imp__XGetLocale) { ctx.r3.u64 = 0; }
PPC_FUNC(__imp__XGetAVPack) { ctx.r3.u64 = 6; }
PPC_FUNC(__imp__XGetGameRegion) { ctx.r3.u64 = 0x00FF; }

PPC_FUNC(__imp__XamNotifyCreateListener) { ctx.r3.u64 = RegisterHandle(CreateEventW(nullptr, TRUE, FALSE, nullptr)); }
PPC_FUNC(__imp__XNotifyGetNext) { ctx.r3.u64 = 0; }
PPC_FUNC(__imp__XamUserGetSigninState) { ctx.r3.u64 = (ctx.r3.u32 == 0) ? 1 : 0; }
PPC_FUNC(__imp__XamUserGetSigninInfo) {
    if (ctx.r3.u32 == 0 && ctx.r5.u32) {
        memset(base + ctx.r5.u32, 0, 40);
        PPC_STORE_U64(ctx.r5.u32 + 0, 0xE000000000000001ULL);
        PPC_STORE_U32(ctx.r5.u32 + 12, 1);
        memcpy(base + ctx.r5.u32 + 20, "Player1", 8);
        ctx.r3.u64 = 0;
    } else ctx.r3.u64 = 0x80070490;
}
PPC_FUNC(__imp__XamLoaderGetLaunchDataSize) {
    if (ctx.r3.u32) PPC_STORE_U32(ctx.r3.u32, 0);
    ctx.r3.u64 = 0x80070490;
}

PPC_FUNC(__imp__NetDll_XNetStartup) { ctx.r3.u64 = 0; }
PPC_FUNC(__imp__NetDll_WSAStartup) {
    if (ctx.r5.u32) {
        memset(base + ctx.r5.u32, 0, 400);
        PPC_STORE_U16(ctx.r5.u32 + 0, 0x0002);
        PPC_STORE_U16(ctx.r5.u32 + 2, 0x0002);
    }
    ctx.r3.u64 = 0;
}
PPC_FUNC(__imp__NetDll_WSACleanup) { ctx.r3.u64 = 0; }
PPC_FUNC(__imp__NetDll_WSAGetLastError) { ctx.r3.u64 = 10051; }
PPC_FUNC(__imp__NetDll_XNetGetEthernetLinkStatus) { ctx.r3.u64 = 0; }
PPC_FUNC(__imp__NetDll_XNetGetTitleXnAddr) { ctx.r3.u64 = 0; }
PPC_FUNC(__imp__NetDll_socket) { ctx.r3.u64 = 0x100; }
PPC_FUNC(__imp__NetDll_closesocket) { ctx.r3.u64 = 0; }
PPC_FUNC(__imp__NetDll_setsockopt) { ctx.r3.u64 = 0; }
PPC_FUNC(__imp__NetDll_ioctlsocket) { ctx.r3.u64 = 0; }
PPC_FUNC(__imp__NetDll_bind) { ctx.r3.u64 = 0; }

static std::string TraducirRutaXbox(uint32_t objAttrPtr, uint8_t* base) {
    if (!objAttrPtr) return "";
    uint32_t strPtr = PPC_LOAD_U32(objAttrPtr + 4);
    if (!strPtr) return "";
    uint16_t len = PPC_LOAD_U16(strPtr + 0);
    uint32_t bufPtr = PPC_LOAD_U32(strPtr + 4);
    if (!bufPtr || len == 0) return "";
    std::string raw((const char*)(base + bufPtr), len);
    const char* prefixes[] = { "\\Device\\Cdrom0\\", "game:\\", "GAME:\\", "d:\\", "D:\\", "\\??\\game:\\", "\\??\\D:\\" };
    for (const char* p : prefixes) {
        size_t plen = strlen(p);
        if (_strnicmp(raw.c_str(), p, plen) == 0) { raw = raw.substr(plen); break; }
    }
    while (!raw.empty() && (raw[0] == '\\' || raw[0] == '/')) raw.erase(0, 1);
    return "EXTRAIDO\\midmets4\\" + raw;
}

PPC_FUNC(__imp__RtlInitAnsiString) {
    if (ctx.r3.u32) {
        uint16_t len = ctx.r4.u32 ? (uint16_t)strlen((const char*)(base + ctx.r4.u32)) : 0;
        PPC_STORE_U16(ctx.r3.u32 + 0, len);
        PPC_STORE_U16(ctx.r3.u32 + 2, ctx.r4.u32 ? (len + 1) : 0);
        PPC_STORE_U32(ctx.r3.u32 + 4, ctx.r4.u32);
    }
    ctx.r3.u64 = 0;
}
PPC_FUNC(__imp__RtlNtStatusToDosError) { ctx.r3.u64 = (ctx.r3.u32 == 0) ? 0 : ((ctx.r3.u32 == 0xC0000034) ? 2 : 5); }
PPC_FUNC(__imp__ObCreateSymbolicLink) { ctx.r3.u64 = 0; }
PPC_FUNC(__imp__ObDeleteSymbolicLink) { ctx.r3.u64 = 0; }
PPC_FUNC(__imp__NtQueryFullAttributesFile) {
    std::string ruta = TraducirRutaXbox(ctx.r3.u32, base);
    WIN32_FILE_ATTRIBUTE_DATA fad;
    if (!GetFileAttributesExA(ruta.c_str(), GetFileExInfoStandard, &fad)) { ctx.r3.u64 = 0xC0000034; return; }
    if (ctx.r4.u32) {
        memset(base + ctx.r4.u32, 0, 40);
        uint64_t sz = ((uint64_t)fad.nFileSizeHigh << 32) | fad.nFileSizeLow;
        PPC_STORE_U64(ctx.r4.u32 + 16, sz);
        PPC_STORE_U64(ctx.r4.u32 + 24, sz);
        PPC_STORE_U32(ctx.r4.u32 + 32, fad.dwFileAttributes);
    }
    ctx.r3.u64 = 0;
}


PPC_FUNC(__imp__NtQueryInformationFile) {
    HANDLE h = LookupHandle(ctx.r3.u32);
    if (!h) { ctx.r3.u64 = 0xC0000008; return; }
    LARGE_INTEGER fsz{}, zero{}, cur{};
    GetFileSizeEx(h, &fsz);
    SetFilePointerEx(h, zero, &cur, FILE_CURRENT);
    if (ctx.r5.u32 && ctx.r6.u32 > 0) memset(base + ctx.r5.u32, 0, ctx.r6.u32);
    if (ctx.r7.u32 == 5 && ctx.r5.u32 && ctx.r6.u32 >= 24) {
        PPC_STORE_U64(ctx.r5.u32, fsz.QuadPart); PPC_STORE_U64(ctx.r5.u32 + 8, fsz.QuadPart);
    } else if (ctx.r7.u32 == 14 && ctx.r5.u32 && ctx.r6.u32 >= 8) {
        PPC_STORE_U64(ctx.r5.u32, cur.QuadPart);
    } else if (ctx.r7.u32 == 34 && ctx.r5.u32 && ctx.r6.u32 >= 56) {
        PPC_STORE_U64(ctx.r5.u32 + 32, fsz.QuadPart); PPC_STORE_U64(ctx.r5.u32 + 40, fsz.QuadPart); PPC_STORE_U32(ctx.r5.u32 + 48, 0x80);
    }
    if (ctx.r4.u32) { PPC_STORE_U32(ctx.r4.u32, 0); PPC_STORE_U32(ctx.r4.u32 + 4, ctx.r6.u32); }
    ctx.r3.u64 = 0;
}
PPC_FUNC(__imp__NtSetInformationFile) {
    HANDLE h = LookupHandle(ctx.r3.u32);
    if (!h) { ctx.r3.u64 = 0xC0000008; return; }
    if (ctx.r7.u32 == 14 && ctx.r5.u32) {
        LARGE_INTEGER pos; pos.QuadPart = (LONGLONG)PPC_LOAD_U64(ctx.r5.u32);
        SetFilePointerEx(h, pos, nullptr, FILE_BEGIN);
    }
    if (ctx.r4.u32) { PPC_STORE_U32(ctx.r4.u32, 0); PPC_STORE_U32(ctx.r4.u32 + 4, 0); }
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__NtClose) { HANDLE h = LookupHandle(ctx.r3.u32); if (h) CloseHandle(h); ctx.r3.u64 = 0; }

static std::atomic<uint32_t> g_nextThreadId{ 2 };
static std::atomic<uint32_t> g_nextThreadStack{ 0x50000000 };
struct XboxThreadParams { uint8_t* mem; uint32_t entry; uint32_t ctxArg; uint32_t sp; uint32_t kpcr; };
extern thread_local PPCContext* tl_ctx;
static
DWORD WINAPI XboxThreadProc(LPVOID param) {
    XboxThreadParams* p = (XboxThreadParams*)param;
    uint8_t* mem = p->mem; uint32_t entry = p->entry;
    PPCContext tctx{};
    tl_ctx = &tctx; tctx.r1.u32 = p->sp; tctx.r3.u64 = p->ctxArg; tctx.r13.u32 = p->kpcr;
    tctx.r27.u32 = 0x82010000; tctx.r16.u32 = 0x82010000;
    delete p;
    if (entry == 0x8242FB88) Sleep(150);
    PPCFunc* fn = PPC_LOOKUP_FUNC(mem, entry);
    if (fn) fn(tctx, mem);
    return 0;
}

PPC_FUNC(__imp__NtResumeThread) { HANDLE h = LookupHandle(ctx.r3.u32); DWORD p = h ? ResumeThread(h) : 0; if (ctx.r4.u32) PPC_STORE_U32(ctx.r4.u32, p); ctx.r3.u64 = 0; }
PPC_FUNC(__imp__NtSuspendThread) { HANDLE h = LookupHandle(ctx.r3.u32); DWORD p = h ? SuspendThread(h) : 0; if (ctx.r4.u32) PPC_STORE_U32(ctx.r4.u32, p); ctx.r3.u64 = 0; }
PPC_FUNC(__imp__KeResumeThread) { HANDLE h = LookupHandle(ctx.r3.u32); ctx.r3.u64 = h ? ResumeThread(h) : 0; }
PPC_FUNC(__imp__KeSuspendThread) { HANDLE h = LookupHandle(ctx.r3.u32); ctx.r3.u64 = h ? SuspendThread(h) : 0; }
PPC_FUNC(__imp__KeSetAffinityThread) { ctx.r3.u64 = 1; }
PPC_FUNC(__imp__KeSetBasePriorityThread) { ctx.r3.u64 = 0; }
PPC_FUNC(__imp__KeQueryBasePriorityThread) { ctx.r3.u64 = 0; }
PPC_FUNC(__imp__KeSetDisableBoostThread) { ctx.r3.u64 = 0; }


PPC_FUNC(__imp__ObDereferenceObject) { ctx.r3.u64 = 0; }

PPC_FUNC(__imp__VdInitializeEngines) { printf("[GPU] VdInitializeEngines -> OK!\n"); fflush(stdout); ctx.r3.u64 = 1; }

PPC_FUNC(__imp__VdSetSystemCommandBufferGpuIdentifierAddress) { ctx.r3.u64 = 0; }



PPC_FUNC(__imp__ExRegisterTitleTerminateNotification) { ctx.r3.u64 = 0; }
PPC_FUNC(__imp__KiApcNormalRoutineNop) { ctx.r3.u64 = 0; }
PPC_FUNC(__imp__VdQueryVideoMode) {
    if (ctx.r3.u32) {
        memset(base + ctx.r3.u32, 0, 48);
        PPC_STORE_U32(ctx.r3.u32, 1280); PPC_STORE_U32(ctx.r3.u32 + 4, 720);
        PPC_STORE_U32(ctx.r3.u32 + 12, 1); PPC_STORE_U32(ctx.r3.u32 + 16, 1);
        PPC_STORE_U32(ctx.r3.u32 + 20, 0x42700000); PPC_STORE_U32(ctx.r3.u32 + 24, 1);
    }
    ctx.r3.u64 = 0;
}
PPC_FUNC(__imp__VdQueryVideoFlags) { ctx.r3.u64 = 0x00000007; }
PPC_FUNC(__imp__VdGetCurrentDisplayGamma) {
    if (ctx.r3.u32) PPC_STORE_U32(ctx.r3.u32, 2);
    if (ctx.r4.u32) PPC_STORE_U32(ctx.r4.u32, 0x400CCCCD);
    ctx.r3.u64 = 0;
}
PPC_FUNC(__imp__VdGetCurrentDisplayInformation) {
    if (ctx.r3.u32) { memset(base + ctx.r3.u32, 0, 88); PPC_STORE_U32(ctx.r3.u32, 1280); PPC_STORE_U32(ctx.r3.u32 + 4, 720); }
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__VdSetDisplayModeOverride) { ctx.r3.u64 = 0; }
PPC_FUNC(__imp__VdPersistDisplay) { ctx.r3.u64 = 0; }

PPC_FUNC(__imp__VdGetSystemCommandBuffer) {
    if (ctx.r3.u32) PPC_STORE_U32(ctx.r3.u32, 0xB8300000);
    if (ctx.r4.u32) PPC_STORE_U32(ctx.r4.u32, 0x10000);
    ctx.r3.u64 = 1;
}



PPC_FUNC(__imp__KeGetCurrentProcessType) { ctx.r3.u64 = 1; }

PPC_FUNC(__imp__XamGetSystemVersion) { ctx.r3.u64 = 0x20271800; }

PPC_FUNC(__imp__XGetVideoMode) {
    uint32_t modePtr = ctx.r3.u32;
    if (modePtr) {
        memset(base + modePtr, 0, 48);
        PPC_STORE_U32(modePtr + 0, 1280);
        PPC_STORE_U32(modePtr + 4, 720);
        PPC_STORE_U32(modePtr + 8, 0);
        PPC_STORE_U32(modePtr + 12, 1);
        PPC_STORE_U32(modePtr + 16, 1);
        PPC_STORE_U32(modePtr + 20, 0x42700000);
        PPC_STORE_U32(modePtr + 24, 1);
    }
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__ExGetXConfigSetting) {
    uint16_t category = ctx.r3.u16;
    uint16_t setting = ctx.r4.u16;
    uint32_t bufPtr = ctx.r5.u32;
    uint16_t bufSize = ctx.r6.u16;
    uint32_t reqSizePtr = ctx.r7.u32;
    if (reqSizePtr) PPC_STORE_U16(reqSizePtr, 4);
    if (bufPtr && bufSize >= 4) {
        uint32_t val = 0;
        if (category == 2 && setting == 1) val = 0x00010001; // 720p widescreen
        else if (category == 3 && setting == 1) val = 3;     // Espanol
        PPC_STORE_U32(bufPtr, val);
    }
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__ObReferenceObjectByHandle) {
    uint32_t h = ctx.r3.u32, gObj = 0;
    {
        std::lock_guard<std::mutex> lock(g_handleMutex);
        auto it = g_handleToGuestObj.find(h);
        if (it != g_handleToGuestObj.end()) gObj = it->second;
        else {
            static std::atomic<uint32_t> s_obj{ 0x6E000000 };
            gObj = s_obj.fetch_add(0x400);
            memset(base + gObj, 0, 0x400);
            PPC_STORE_U32(gObj, 0x00060000);
            PPC_STORE_U32(gObj + 332, 1);
            g_handleToGuestObj[h] = gObj;
        }
    }
    if (ctx.r5.u32) PPC_STORE_U32(ctx.r5.u32, gObj);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__ExCreateThread) {
    uint32_t stackSize = ctx.r4.u32 ? AlignUp(ctx.r4.u32, 0x10000) : 0x100000;
    uint32_t tid = g_nextThreadId.fetch_add(1);
    uint32_t sb = g_nextThreadStack.fetch_add(stackSize + 0x10000);
    uint32_t kpcr = sb + 0x1000, tls = sb + 0x2000, kth = sb + 0x3000;
    memcpy(base + tls, base + 0x6F002000, 0x1000);
    *(uint32_t*)(base + kpcr + 0) = _byteswap_ulong(tls);
    *(uint32_t*)(base + kpcr + 256) = _byteswap_ulong(kth);
    *(uint32_t*)(base + kth + 332) = _byteswap_ulong(tid);
    auto* params = new XboxThreadParams{ base, ctx.r7.u32, ctx.r8.u32, sb + stackSize - 0x100, kpcr };
    uint32_t hId = RegisterHandle(CreateThread(nullptr, 0, XboxThreadProc, params, (ctx.r9.u32 & 1) ? CREATE_SUSPENDED : 0, nullptr));
    {
        std::lock_guard<std::mutex> lock(g_handleMutex);
        g_handleToGuestObj[hId] = kth;
    }
    if (ctx.r3.u32) PPC_STORE_U32(ctx.r3.u32, hId);
    if (ctx.r5.u32) PPC_STORE_U32(ctx.r5.u32, tid);
    printf("[THREAD] ExCreateThread(id=%u, entry=0x%08X) -> Handle=0x%08X\n", tid, ctx.r7.u32, hId);
    fflush(stdout);
    if (!(ctx.r9.u32 & 1)) Sleep(5);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__NtCreateSemaphore) {
    // Xbox 360: r3=SemaphoreHandle*, r4=DesiredAccess, r5=InitialCount, r6=MaximumCount
    int32_t initC = ctx.r5.s32;
    int32_t maxC = ctx.r6.s32 > 0 ? ctx.r6.s32 : 32767;
    uint32_t id = RegisterHandle(CreateSemaphoreW(nullptr, initC, maxC, nullptr));
    if (ctx.r3.u32) PPC_STORE_U32(ctx.r3.u32, id);
    ctx.r3.u64 = 0;
}
PPC_FUNC(__imp__NtCreateMutant) {
    // Xbox 360: r3=MutantHandle*, r4=DesiredAccess, r5=InitialOwner
    uint32_t id = RegisterHandle(CreateMutexW(nullptr, ctx.r5.u32 != 0, nullptr));
    if (ctx.r3.u32) PPC_STORE_U32(ctx.r3.u32, id);
    ctx.r3.u64 = 0;
}


PPC_FUNC(__imp__VdInitializeRingBuffer) {
    printf("[GPU] VdInitializeRingBuffer(base=0x%08X, sizeLog2=0x%X)\n", ctx.r3.u32, ctx.r4.u32);
    fflush(stdout);
    PPC_STORE_U32(0x700F0100, ctx.r3.u32);
    PPC_STORE_U32(0x700F0104, ctx.r4.u32);
    ctx.r3.u64 = 0;
}



PPC_FUNC(__imp__VdSetGraphicsInterruptCallback) {
    PPC_STORE_U32(0x700F010C, ctx.r3.u32);
    PPC_STORE_U32(0x700F0110, ctx.r4.u32);
    printf("[GPU] VdSetGraphicsInterruptCallback(fn=0x%08X, ctx=0x%08X)\n", ctx.r3.u32, ctx.r4.u32);
    fflush(stdout);
    ctx.r3.u64 = 0;
}



PPC_FUNC(__imp__DbgPrint) {
    uint32_t fmt = ctx.r3.u32;
    if (fmt > 0x10000 && fmt < 0xF0000000) {
        const char* s = (const char*)(base + fmt);
        if ((unsigned char)s[0] >= 0x20 && (unsigned char)s[0] < 0x7F) {
            printf("[XBOX DBG] %s\n", s);
            fflush(stdout);
        }
    }
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__KeWaitForSingleObject) {
    uint32_t objPtr = ctx.r3.u32;
    HANDLE h = nullptr;
    {
        std::lock_guard<std::mutex> lock(g_keObjMutex);
        auto it = g_keObjects.find(objPtr);
        if (it != g_keObjects.end()) h = it->second;
    }
    if (!h && objPtr > 0x10000 && objPtr < 0xF0000000) {
        uint8_t type = *(base + objPtr);
        int32_t sig = (int32_t)PPC_LOAD_U32(objPtr + 4);
        if (type == 0 || type == 1) {
            h = GetOrCreateKeEvent(objPtr, type == 0, sig != 0);
        } else {
            h = GetOrCreateKeSemaphore(objPtr, sig > 0 ? sig : 0, 32767);
        }
    }
    DWORD ms = INFINITE;
    if (ctx.r7.u32) {
        int64_t t = (int64_t)PPC_LOAD_U64(ctx.r7.u32);
        ms = (t == 0) ? 0 : (t < 0 ? (DWORD)(-t / 10000) : INFINITE);
    }
    DWORD res = WaitForSingleObject(h, ms == INFINITE ? 2500 : ms);
    if (res == WAIT_TIMEOUT && ms == INFINITE) {
        printf("[WAIT-KE] Thread LR=0x%08X esperando obj=0x%08X (type=%u sig=%d)\n",
               (uint32_t)ctx.lr, objPtr, *(base + objPtr), (int32_t)PPC_LOAD_U32(objPtr + 4));
        fflush(stdout);
        res = WaitForSingleObject(h, INFINITE);
    }
    ctx.r3.u64 = (res == WAIT_TIMEOUT) ? 0x00000102ULL : 0ULL;
}





PPC_FUNC(__imp__KeQueryPerformanceFrequency) {
    if (PPC_LOAD_U32(0x700F0120)) {
        static std::atomic<int> c{0};
        if (c.fetch_add(1) < 10) { printf("[TRACE] KeQueryPerformanceFrequency LR=0x%08X\n", (uint32_t)ctx.lr); fflush(stdout); }
    }
    ctx.r3.u64 = 50000000ULL;
}



PPC_FUNC(__imp__VdQuerySystemCommandBuffer) {
    printf("[TRACE] VdQuerySystemCommandBuffer LR=0x%08X\n", (uint32_t)ctx.lr);
    fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__VdCallGraphicsNotificationRoutines) {
    printf("[TRACE] VdCallGraphicsNotificationRoutines LR=0x%08X\n", (uint32_t)ctx.lr);
    fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__RtlEnterCriticalSection) {
    ctx.r3.u64 = 0;
}



PPC_FUNC(__imp__KfAcquireSpinLock) {
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__KfReleaseSpinLock) {
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__KeAcquireSpinLockAtRaisedIrql) {
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__KeReleaseSpinLockFromRaisedIrql) {
    ctx.r3.u64 = 0;
}

PPC_FUNC(sub_821BD618) {
    uint32_t m = ctx.r3.u32;
    uint32_t a1 = ctx.r4.u32;
    const char* s = (m > 0x10000 && m < 0xF0000000) ? (const char*)(base + m) : "(sin texto)";
    const char* p1 = (a1 > 0x10000 && a1 < 0xF0000000) ? (const char*)(base + a1) : "(null)";
    printf("\n[RAGE ERROR] LR=0x%08X sub_821BD618: \"%s\" | arg1(r4=0x%08X)=\"%s\"\n",
           (uint32_t)ctx.lr, s, a1, p1);
    fflush(stdout);
    ExitProcess(1);
}

PPC_FUNC(__imp__NtCreateEvent) {
    uint32_t id = RegisterHandle(CreateEventW(nullptr, ctx.r5.u32 == 0, ctx.r6.u32 != 0, nullptr));
    if (ctx.r3.u32) PPC_STORE_U32(ctx.r3.u32, id);
    ctx.r3.u64 = 0;
}



PPC_FUNC(__imp__NtWaitForMultipleObjectsEx) {
    static int wmlog = 0;
    uint32_t count = ctx.r3.u32;
    uint32_t arr = ctx.r4.u32;
    uint32_t type = ctx.r5.u32;
    uint64_t to = ctx.r7.u32 ? PPC_LOAD_U64(ctx.r7.u32) : 0xFFFFFFFFFFFFFFFFULL;
    if (wmlog < 15 && to != 0) {
        wmlog++;
        printf("[WAIT-NTM] LR=0x%08X count=%u h0=0x%08X to=%lld\n",
               (uint32_t)ctx.lr, count, arr ? PPC_LOAD_U32(arr) : 0, (long long)to);
        fflush(stdout);
    }
    if (count == 0 || count > 64 || !arr) { ctx.r3.u64 = 0xC000000D; return; }
    HANDLE hs[64];
    for (uint32_t i = 0; i < count; i++) {
        hs[i] = LookupHandle(PPC_LOAD_U32(arr + i * 4));
        if (!hs[i]) { ctx.r3.u64 = 0xC0000008; return; }
    }
    DWORD ms = (!ctx.r7.u32) ? INFINITE : (to == 0 ? 0 : (DWORD)(-(int64_t)to / 10000));
    DWORD res = WaitForMultipleObjects(count, hs, type == 0 ? TRUE : FALSE, ms);
    if (res >= WAIT_OBJECT_0 && res < WAIT_OBJECT_0 + count) ctx.r3.u64 = res - WAIT_OBJECT_0;
    else if (res == WAIT_TIMEOUT) ctx.r3.u64 = 0x102;
    else ctx.r3.u64 = 0xC0000001;
}

PPC_FUNC(__imp__MmQueryAddressProtect) {
    uint32_t addr = ctx.r3.u32;
    if (addr >= 0x40000000 && addr < 0xC0000000) {
        ctx.r3.u64 = 0x04; // PAGE_READWRITE
    } else {
        ctx.r3.u64 = 0x01; // PAGE_NOACCESS
    }
}

PPC_FUNC(__imp__XamAlloc) {
    // r3 = flags, r4 = size, r5 = outPtr
    uint32_t size = (ctx.r4.u32 + 0xFFF) & ~0xFFFu;
    if (size == 0) size = 0x1000;
    static uint32_t nextXam = 0x42000000;
    uint32_t addr = nextXam;
    nextXam += size;
    memset(base + addr, 0, size);
    if (ctx.r5.u32) PPC_STORE_U32(ctx.r5.u32, addr);
    printf("[MEM] XamAlloc(size=0x%X) -> 0x%08X\n", ctx.r4.u32, addr);
    fflush(stdout);
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__XamFree) {
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__NtQueryVirtualMemory) {
    // r3 = BaseAddress, r4 = MemoryBasicInformation (28 bytes)
    uint32_t addr = ctx.r3.u32;
    printf("[MEM] NtQueryVirtualMemory(addr=0x%08X, out=0x%08X)\n", addr, ctx.r4.u32);
    fflush(stdout);
    if (ctx.r4.u32) {
        uint32_t basePage = addr & ~0xFFFu;
        uint32_t regionSize = (addr >= 0xA0000000 && addr < 0xC0000000) ? (0xC0000000 - basePage) : 0x100000;
        PPC_STORE_U32(ctx.r4.u32 + 0, basePage);      // BaseAddress
        PPC_STORE_U32(ctx.r4.u32 + 4, basePage);      // AllocationBase
        PPC_STORE_U32(ctx.r4.u32 + 8, 0x04);          // AllocationProtect (PAGE_READWRITE)
        PPC_STORE_U32(ctx.r4.u32 + 12, regionSize);   // RegionSize
        PPC_STORE_U32(ctx.r4.u32 + 16, 0x1000);       // State (MEM_COMMIT)
        PPC_STORE_U32(ctx.r4.u32 + 20, 0x04);         // Protect (PAGE_READWRITE)
        PPC_STORE_U32(ctx.r4.u32 + 24, 0x20000);      // Type (MEM_PRIVATE)
    }
    ctx.r3.u64 = 0;
}

PPC_FUNC(sub_821D2378) {
    const char* fmt = ctx.r4.u32 ? (const char*)(base + ctx.r4.u32) : "(null)";
    const char* a1  = ctx.r5.u32 ? (const char*)(base + ctx.r5.u32) : "(null)";
    const char* a2  = ctx.r6.u32 ? (const char*)(base + ctx.r6.u32) : "(null)";
    printf("\n[RAGE RES ERROR] LR=0x%08X fmt=\"%s\" | a1=\"%s\" | a2=\"%s\" | a3=0x%08X\n",
           (uint32_t)ctx.lr, fmt, a1, a2, ctx.r7.u32);
    uint32_t rsc = ctx.r3.u32;
    uint32_t map = (rsc >= 0x40000000 && rsc < 0xC0000000) ? PPC_LOAD_U32(rsc) : 0;
    if (map >= 0x40000000 && map < 0xC0000000) {
        uint16_t vCnt = PPC_LOAD_U16(map);
        uint16_t pCnt = PPC_LOAD_U16(map + 2);
        printf("  [RSCMAP rsc=0x%08X -> map=0x%08X] vCnt=%u pCnt=%u\n", rsc, map, vCnt, pCnt);
        int total = vCnt + pCnt;
        if (total > 8) total = 8;
        for (int i = 0; i < total; i++) {
            uint32_t off = map + 4 + i * 12;
            printf("    chunk[%d]: src=0x%08X dst=0x%08X size=0x%X\n",
                   i, PPC_LOAD_U32(off), PPC_LOAD_U32(off + 4), PPC_LOAD_U32(off + 8));
        }
    }
    fflush(stdout);
}

PPC_FUNC(__imp__MmAllocatePhysicalMemoryEx) {
    uint32_t reqSize = ctx.r4.u32;
    uint32_t align = ctx.r8.u32;
    if (align < 0x1000) align = 0x1000;
    uint32_t cur = g_nextPhysicalAddr.load();
    uint32_t aligned = AlignUp(cur, align);
    uint32_t allocSize = reqSize ? reqSize : 0x1000;
    g_nextPhysicalAddr.store(aligned + allocSize);
    printf("[MEM] MmAllocatePhysicalMemoryEx -> Dir=0x%08X | Tam=%u KB\n", aligned, allocSize / 1024);
    fflush(stdout);
    if (aligned >= 0xB8800000) {
        PPC_STORE_U32(0x700F0120, 1);
    }
    // Guardar tabla (addr, size) en memoria scratch 0x700F1000..0x700F1FFF
    uint32_t cnt = PPC_LOAD_U32(0x700F1000);
    if (cnt < 250) {
        PPC_STORE_U32(0x700F1004 + cnt * 8, aligned);
        PPC_STORE_U32(0x700F1008 + cnt * 8, allocSize);
        PPC_STORE_U32(0x700F1000, cnt + 1);
    }
    ctx.r3.u64 = aligned;
}

PPC_FUNC(__imp__MmQueryAllocationSize) {
    uint32_t addr = ctx.r3.u32;
    uint32_t cnt = PPC_LOAD_U32(0x700F1000);
    if (cnt <= 250) {
        for (uint32_t i = 0; i < cnt; i++) {
            uint32_t a = PPC_LOAD_U32(0x700F1004 + i * 8);
            uint32_t s = PPC_LOAD_U32(0x700F1008 + i * 8);
            if (addr >= a && addr < a + s) {
                ctx.r3.u64 = s;
                return;
            }
        }
    }
    ctx.r3.u64 = 0x10000;
}

PPC_FUNC(__imp__NtWaitForSingleObjectEx) {
    uint32_t hId = ctx.r3.u32;
    HANDLE h = LookupHandle(hId);
    if (!h) { ctx.r3.u64 = 0; return; }
    if (PPC_LOAD_U32(0x700F0124)) {
        static std::atomic<int> w{0};
        if (w.fetch_add(1) < 10) {
            printf("[POST-WAIT-NT] LR=0x%08X h=0x%08X\n", (uint32_t)ctx.lr, hId);
            fflush(stdout);
        }
    }
    DWORD ms = INFINITE;
    if (ctx.r6.u32) {
        int64_t t = (int64_t)PPC_LOAD_U64(ctx.r6.u32);
        ms = (t == 0) ? 0 : (t < 0 ? (DWORD)(-t / 10000) : INFINITE);
    }
    DWORD res = WaitForSingleObject(h, ms);
    ctx.r3.u64 = (res == WAIT_TIMEOUT) ? 0x00000102ULL : 0ULL;
}

PPC_FUNC(__imp__NtReadFile) {
    HANDLE h = LookupHandle(ctx.r3.u32);
    HANDLE hEv = ctx.r4.u32 ? LookupHandle(ctx.r4.u32) : nullptr;
    if (!h || !ctx.r8.u32) { ctx.r3.u64 = 0xC0000008; return; }
    if (ctx.r10.u32) {
        uint64_t off = PPC_LOAD_U64(ctx.r10.u32);
        if (off > 0xFFFFFFFFULL) off = 0;
        LARGE_INTEGER li; li.QuadPart = (LONGLONG)off;
        SetFilePointerEx(h, li, nullptr, FILE_BEGIN);
    }
    DWORD br = 0;
    BOOL ok = ReadFile(h, base + ctx.r8.u32, ctx.r9.u32, &br, nullptr);
    PPC_STORE_U32(0x700F0130, PPC_LOAD_U32(0x700F0130) + 1);
    if (ctx.r7.u32) { PPC_STORE_U32(ctx.r7.u32, ok ? 0 : 0xC0000001); PPC_STORE_U32(ctx.r7.u32 + 4, br); }
    if (hEv) SetEvent(hEv);
    ctx.r3.u64 = ok ? 0 : 0xC0000001;
}

PPC_FUNC(__imp__KeDelayExecutionThread) {
    DWORD ms = 1;
    if (ctx.r5.u32) {
        int64_t v = (int64_t)PPC_LOAD_U64(ctx.r5.u32);
        if (v < 0) ms = (DWORD)(-v / 10000);
    }
    if (ms == 10 && PPC_LOAD_U32(0x700F0120)) {
        static int cnt = 0;
        if (++cnt == 50) {
            uint32_t sp1 = PPC_LOAD_U32(ctx.r1.u32);
            uint32_t lr1 = (sp1 >= 0x40000000 && sp1 < 0x80000000) ? PPC_LOAD_U32(sp1 - 8) : 0;
            uint32_t sp2 = (sp1 >= 0x40000000 && sp1 < 0x80000000) ? PPC_LOAD_U32(sp1) : 0;
            uint32_t lr2 = (sp2 >= 0x40000000 && sp2 < 0x80000000) ? PPC_LOAD_U32(sp2 - 8) : 0;
            uint32_t sp3 = (sp2 >= 0x40000000 && sp2 < 0x80000000) ? PPC_LOAD_U32(sp2) : 0;
            uint32_t lr3 = (sp3 >= 0x40000000 && sp3 < 0x80000000) ? PPC_LOAD_U32(sp3 - 8) : 0;
            uint32_t savedR31 = (sp1 >= 0x40000000 && sp1 < 0x80000000) ? PPC_LOAD_U32(sp1 - 12) : 0;
            uint32_t val12 = (savedR31 > 0x10000 && savedR31 < 0xF0000000) ? PPC_LOAD_U32(savedR31 + 12) : 0;
            uint32_t devPtr = (savedR31 > 0x10000 && savedR31 < 0xF0000000) ? PPC_LOAD_U32(savedR31 + 8) : 0;
            printf("[SLEEP10 STACK] LR1=0x%08X -> LR2=0x%08X -> LR3=0x%08X | r31=0x%08X *(r31+12)=%u dev=0x%08X\n",
                   lr1, lr2, lr3, savedR31, val12, devPtr);
            fflush(stdout);
        }
    }
    Sleep(ms);
    ctx.r3.u64 = 0;
}

PPC_FUNC(sub_821E58F0) {
    uint32_t map = ctx.r4.u32;
    if (!map) { ctx.r3.u64 = 0; return; }
    ctx.r3.u64 = ctx.r5.u64;
    PPC_CALL_INDIRECT_FUNC(0x821E57B8);
    uint16_t vCnt = PPC_LOAD_U16(map);
    uint16_t pCnt = PPC_LOAD_U16(map + 2);
    uint32_t total = (uint32_t)vCnt + (uint32_t)pCnt;
    for (uint32_t i = 0; i < total; i++) {
        uint32_t entry = map + 4 + i * 12;
        uint32_t sz = PPC_LOAD_U32(entry + 8);
        uint32_t allocSz = sz ? AlignUp(sz, 0x1000) : 0x1000;
        uint32_t cur = g_nextPhysicalAddr.load();
        uint32_t aligned = AlignUp(cur, 0x1000);
        g_nextPhysicalAddr.store(aligned + allocSz);
        memset(base + aligned, 0, allocSz);
        PPC_STORE_U32(entry + 4, aligned);
    }
    ctx.r3.u64 = 1;
}

PPC_FUNC(sub_821DEE40) {
    uint32_t strm = ctx.r3.u32;
    if (!strm) { ctx.r3.u64 = (uint64_t)(int64_t)-2; return; }

    uint32_t nextIn   = PPC_LOAD_U32(strm + 0);
    uint32_t availIn  = PPC_LOAD_U32(strm + 4);
    uint32_t totalIn  = PPC_LOAD_U32(strm + 8);
    uint32_t nextOut  = PPC_LOAD_U32(strm + 12);
    uint32_t availOut = PPC_LOAD_U32(strm + 16);
    uint32_t totalOut = PPC_LOAD_U32(strm + 20);

    struct HuffTable {
        uint16_t count[16]{};
        uint16_t sym[288]{};
        void build(const uint8_t* lens, int n) {
            memset(count, 0, sizeof(count));
            for (int i = 0; i < n; i++) if (lens[i]) count[lens[i]]++;
            uint16_t offs[16]{};
            for (int i = 1; i < 15; i++) offs[i + 1] = offs[i] + count[i];
            for (int i = 0; i < n; i++) if (lens[i]) sym[offs[lens[i]]++] = (uint16_t)i;
        }
    };

    struct InflateState {
        bool started = false;
        bool done = false;
        uint32_t bitBuf = 0;
        int bitCnt = 0;
        int mode = 0; // 0=blockHdr, 1=storedLen, 2=storedCopy, 3=dynHdr, 4=dynCodeLens, 5=dynTrees, 6=decodeSym, 7=lenExtra, 8=distSym, 9=distExtra
        int bfinal = 0;
        uint16_t storedRem = 0;
        int hlit = 0, hdist = 0, hclen = 0, idx = 0;
        uint8_t clLens[19]{};
        uint8_t ldLens[320]{};
        HuffTable clTab{}, litTab{}, distTab{};
        int curSym = 0, curLen = 0, curDist = 0;
        uint8_t window[32768]{};
        uint32_t winPos = 0;
    };

    static std::mutex stMtx;
    static std::unordered_map<uint32_t, InflateState> states;
    std::lock_guard<std::mutex> lock(stMtx);

    if (totalIn == 0 && totalOut == 0) {
        states[strm] = InflateState{};
    }
    InflateState& st = states[strm];

    auto needBits = [&](int n) -> bool {
        while (st.bitCnt < n) {
            if (availIn == 0) return false;
            uint8_t b = PPC_LOAD_U8(nextIn++);
            availIn--;
            totalIn++;
            st.bitBuf |= ((uint32_t)b) << st.bitCnt;
            st.bitCnt += 8;
        }
        return true;
    };
    auto getBits = [&](int n) -> uint32_t {
        uint32_t v = st.bitBuf & ((1u << n) - 1u);
        st.bitBuf >>= n;
        st.bitCnt -= n;
        return v;
    };
    auto decodeHuff = [&](const HuffTable& t, int& outSym) -> bool {
        uint32_t saveBuf = st.bitBuf;
        int saveCnt = st.bitCnt;
        int code = 0, first = 0, index = 0;
        for (int len = 1; len <= 15; len++) {
            if (!needBits(1)) {
                st.bitBuf = saveBuf;
                st.bitCnt = saveCnt;
                return false;
            }
            code |= (int)getBits(1);
            int c = t.count[len];
            if (code - c < first) {
                outSym = t.sym[index + (code - first)];
                return true;
            }
            index += c;
            first = (first + c) << 1;
            code <<= 1;
        }
        outSym = -1;
        return true;
    };

    if (!st.started) {
        if (availIn >= 2) {
            uint8_t b0 = PPC_LOAD_U8(nextIn);
            uint8_t b1 = PPC_LOAD_U8(nextIn + 1);
            if ((b0 & 0x0F) == 8 && (((uint32_t)b0 * 256u + b1) % 31u) == 0) {
                nextIn += 2; availIn -= 2; totalIn += 2;
            }
        }
        st.started = true;
    }

    static const uint8_t clOrder[19] = { 16,17,18,0,8,7,9,6,10,5,11,4,12,3,13,2,14,1,15 };
    static const uint16_t lenBase[29] = { 3,4,5,6,7,8,9,10,11,13,15,17,19,23,27,31,35,43,51,59,67,83,99,115,131,163,195,227,258 };
    static const uint8_t lenExt[29]  = { 0,0,0,0,0,0,0,0,1,1,1,1,2,2,2,2,3,3,3,3,4,4,4,4,5,5,5,5,0 };
    static const uint16_t distBase[30]= { 1,2,3,4,5,7,9,13,17,25,33,49,65,97,129,193,257,385,513,769,1025,1537,2049,3073,4097,6145,8193,12289,16385,24577 };
    static const uint8_t distExt[30] = { 0,0,0,0,1,1,2,2,3,3,4,4,5,5,6,6,7,7,8,8,9,9,10,10,11,11,12,12,13,13 };

    int ret = 0; // Z_OK
    while (!st.done) {
        if (st.mode == 0) {
            if (!needBits(3)) break;
            st.bfinal = (int)getBits(1);
            uint32_t btype = getBits(2);
            if (btype == 0) {
                st.bitBuf = 0; st.bitCnt = 0;
                st.mode = 1;
            } else if (btype == 1) {
                uint8_t lens[288];
                for (int i = 0; i <= 143; i++) lens[i] = 8;
                for (int i = 144; i <= 255; i++) lens[i] = 9;
                for (int i = 256; i <= 279; i++) lens[i] = 7;
                for (int i = 280; i <= 287; i++) lens[i] = 8;
                st.litTab.build(lens, 288);
                uint8_t dlens[32];
                for (int i = 0; i < 32; i++) dlens[i] = 5;
                st.distTab.build(dlens, 32);
                st.mode = 6;
            } else if (btype == 2) {
                st.mode = 3;
            } else {
                ret = -3; break;
            }
        } else if (st.mode == 1) {
            if (availIn < 4) break;
            uint16_t len = (uint16_t)(PPC_LOAD_U8(nextIn) | (PPC_LOAD_U8(nextIn + 1) << 8));
            nextIn += 4; availIn -= 4; totalIn += 4;
            st.storedRem = len;
            st.mode = 2;
        } else if (st.mode == 2) {
            while (st.storedRem > 0 && availIn > 0 && availOut > 0) {
                uint8_t b = PPC_LOAD_U8(nextIn++); availIn--; totalIn++;
                PPC_STORE_U8(nextOut++, b); availOut--; totalOut++;
                st.window[st.winPos++ & 32767] = b;
                st.storedRem--;
            }
            if (st.storedRem == 0) {
                if (st.bfinal) { st.done = true; ret = 1; }
                else st.mode = 0;
            } else break;
        } else if (st.mode == 3) {
            if (!needBits(14)) break;
            st.hlit  = (int)getBits(5) + 257;
            st.hdist = (int)getBits(5) + 1;
            st.hclen = (int)getBits(4) + 4;
            memset(st.clLens, 0, sizeof(st.clLens));
            st.idx = 0;
            st.mode = 4;
        } else if (st.mode == 4) {
            while (st.idx < st.hclen) {
                if (!needBits(3)) goto finish_step;
                st.clLens[clOrder[st.idx++]] = (uint8_t)getBits(3);
            }
            st.clTab.build(st.clLens, 19);
            memset(st.ldLens, 0, sizeof(st.ldLens));
            st.idx = 0;
            st.mode = 5;
        } else if (st.mode == 5) {
            int totalCodes = st.hlit + st.hdist;
            while (st.idx < totalCodes) {
                int sym = 0;
                if (!decodeHuff(st.clTab, sym)) goto finish_step;
                if (sym < 0) { ret = -3; goto finish_step; }
                if (sym < 16) {
                    st.ldLens[st.idx++] = (uint8_t)sym;
                } else if (sym == 16) {
                    if (!needBits(2)) { st.bitBuf = (st.bitBuf << 0); goto finish_step; }
                    int rep = (int)getBits(2) + 3;
                    uint8_t prev = st.idx > 0 ? st.ldLens[st.idx - 1] : 0;
                    for (int r = 0; r < rep && st.idx < totalCodes; r++) st.ldLens[st.idx++] = prev;
                } else if (sym == 17) {
                    if (!needBits(3)) goto finish_step;
                    int rep = (int)getBits(3) + 3;
                    for (int r = 0; r < rep && st.idx < totalCodes; r++) st.ldLens[st.idx++] = 0;
                } else if (sym == 18) {
                    if (!needBits(7)) goto finish_step;
                    int rep = (int)getBits(7) + 11;
                    for (int r = 0; r < rep && st.idx < totalCodes; r++) st.ldLens[st.idx++] = 0;
                }
            }
            st.litTab.build(st.ldLens, st.hlit);
            st.distTab.build(st.ldLens + st.hlit, st.hdist);
            st.mode = 6;
        } else if (st.mode == 6) {
            if (availOut == 0) break;
            int sym = 0;
            if (!decodeHuff(st.litTab, sym)) break;
            if (sym < 0) { ret = -3; break; }
            if (sym < 256) {
                PPC_STORE_U8(nextOut++, (uint8_t)sym); availOut--; totalOut++;
                st.window[st.winPos++ & 32767] = (uint8_t)sym;
            } else if (sym == 256) {
                if (st.bfinal) { st.done = true; ret = 1; }
                else st.mode = 0;
            } else if (sym <= 285) {
                st.curSym = sym - 257;
                st.mode = 7;
            } else {
                ret = -3; break;
            }
        } else if (st.mode == 7) {
            int eb = lenExt[st.curSym];
            if (!needBits(eb)) break;
            st.curLen = lenBase[st.curSym] + (int)getBits(eb);
            st.mode = 8;
        } else if (st.mode == 8) {
            int dsym = 0;
            if (!decodeHuff(st.distTab, dsym)) break;
            if (dsym < 0 || dsym >= 30) { ret = -3; break; }
            st.curSym = dsym;
            st.mode = 9;
        } else if (st.mode == 9) {
            int eb = distExt[st.curSym];
            if (!needBits(eb)) break;
            st.curDist = distBase[st.curSym] + (int)getBits(eb);
            while (st.curLen > 0 && availOut > 0) {
                uint8_t b = st.window[(st.winPos - st.curDist) & 32767];
                PPC_STORE_U8(nextOut++, b); availOut--; totalOut++;
                st.window[st.winPos++ & 32767] = b;
                st.curLen--;
            }
            if (st.curLen == 0) st.mode = 6;
            else break;
        }
    }

finish_step:
    PPC_STORE_U32(strm + 0, nextIn);
    PPC_STORE_U32(strm + 4, availIn);
    PPC_STORE_U32(strm + 8, totalIn);
    PPC_STORE_U32(strm + 12, nextOut);
    PPC_STORE_U32(strm + 16, availOut);
    PPC_STORE_U32(strm + 20, totalOut);
    if (ret == 1 || ret < 0) states.erase(strm);
    ctx.r3.u64 = (uint64_t)(int64_t)ret;
}

PPC_FUNC(__imp__KeEnterCriticalRegion) {
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__KeLeaveCriticalRegion) {
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__VdRetrainEDRAM) {
    ctx.r3.u64 = 0;
}



PPC_FUNC(__imp__VdEnableRingBufferRPtrWriteBack) {
    uint32_t wbPtr = ctx.r3.u32;
    if (wbPtr < 0xA0000000) wbPtr += 0xA0000000;
    PPC_STORE_U32(0x700F0108, wbPtr);
    printf("[GPU] VdEnableRingBufferRPtrWriteBack(raw=0x%08X -> virt=0x%08X, block=0x%X)\n", ctx.r3.u32, wbPtr, ctx.r4.u32);
    fflush(stdout);
    static bool started = false;
    if (!started) {
        started = true;
        std::thread([base]() {
            PPCContext ctx{};
            tl_ctx = &ctx;
            memset(base + 0x700D0000, 0, 0x1000);
            PPC_STORE_U32(0x700D0000, 0x700D0100);

            int pm4Dump = 0;
            auto parsePM4 = [&](auto& self, uint32_t addr, uint32_t countDwords, int depth) -> void {
                if (addr < 0xA0000000) addr += 0xA0000000;
                uint32_t idx = 0;
                while (idx < countDwords) {
                    uint32_t hdr = PPC_LOAD_U32(addr + idx * 4);
                    uint32_t type = hdr >> 30;
                    if (type == 0) {
                        uint32_t cnt = ((hdr >> 16) & 0x3FFF) + 1;
                        uint32_t reg = hdr & 0x7FFF;
                        if (pm4Dump < 60 && addr >= 0xB8800000) {
                            pm4Dump++;
                            printf("  [PM4-T0 d=%d] reg=0x%04X cnt=%u val0=0x%08X\n",
                                   depth, reg, cnt, cnt >= 1 ? PPC_LOAD_U32(addr + (idx + 1) * 4) : 0);
                        }
                        idx += 1 + cnt;
                    } else if (type == 2) {
                        idx += 1;
                    } else if (type == 3) {
                        uint32_t cnt = ((hdr >> 16) & 0x3FFF) + 1;
                        uint32_t op = (hdr >> 8) & 0xFF;
                        if (pm4Dump < 60 && addr >= 0xB8800000) {
                            pm4Dump++;
                            printf("  [PM4-T3 d=%d] op=0x%02X cnt=%u p0=0x%08X p1=0x%08X\n",
                                   depth, op, cnt,
                                   cnt >= 1 ? PPC_LOAD_U32(addr + (idx + 1) * 4) : 0,
                                   cnt >= 2 ? PPC_LOAD_U32(addr + (idx + 2) * 4) : 0);
                        }
                        if (op == 0x3F && cnt >= 2) {
                            uint32_t ibAddr = PPC_LOAD_U32(addr + (idx + 1) * 4) & ~3u;
                            uint32_t ibSize = PPC_LOAD_U32(addr + (idx + 2) * 4) & 0xFFFFFu;
                            self(self, ibAddr, ibSize, depth + 1);
                        } else if (op == 0x3D && cnt >= 2) {
                            uint32_t dst = PPC_LOAD_U32(addr + (idx + 1) * 4) & ~3u;
                            if (dst < 0xA0000000) dst += 0xA0000000;
                            for (uint32_t k = 1; k < cnt; k++) {
                                uint32_t val = PPC_LOAD_U32(addr + (idx + 1 + k) * 4);
                                PPC_STORE_U32(dst + (k - 1) * 4, val);
                            }
                        } else if (op == 0x58 && cnt >= 3) {
                            uint32_t dst = PPC_LOAD_U32(addr + (idx + 2) * 4) & ~3u;
                            uint32_t val = PPC_LOAD_U32(addr + (idx + 3) * 4);
                            if (dst < 0xA0000000) dst += 0xA0000000;
                            PPC_STORE_U32(dst, val);
                        }
                        idx += 1 + cnt;
                    } else {
                        idx += 1;
                    }
                }
            };

            while (true) {
                Sleep(16);
                uint32_t ptr = PPC_LOAD_U32(0x700F0108);
                uint32_t rbBase = PPC_LOAD_U32(0x700F0100);
                if (rbBase < 0xA0000000) rbBase += 0xA0000000;
                uint32_t szLog2 = PPC_LOAD_U32(0x700F0104);
                if (ptr >= 0xA0000000 && ptr < 0xC0000000 && szLog2 > 0 && szLog2 < 24) {
                    uint32_t numDwords = 1u << (szLog2 + 1);
                    uint32_t cur = PPC_LOAD_U32(ptr);
                    uint32_t wptr = PPC_LOAD_U32(0x7FC80714) % numDwords;
                    if (wptr != cur) {
                        if (wptr > cur) {
                            parsePM4(parsePM4, rbBase + cur * 4, wptr - cur, 0);
                        } else {
                            parsePM4(parsePM4, rbBase + cur * 4, numDwords - cur, 0);
                            parsePM4(parsePM4, rbBase, wptr, 0);
                        }
                        fflush(stdout);
                        PPC_STORE_U32(ptr, wptr);
                        PPC_STORE_U32(0x7FC80710, wptr);
                    }
                }
                uint32_t cb = PPC_LOAD_U32(0x700F010C);
                uint32_t cbCtx = PPC_LOAD_U32(0x700F0110);
                if (cb >= 0x82000000 && cb < 0x83000000 && cbCtx >= 0x40000000 && cbCtx < 0x80000000 && PPC_LOAD_U32(cbCtx + 10900) != 0) {
                    PPC_STORE_U32(0x7FC86544, 1);
                    ctx.r1.u32 = 0x700E0000;
                    ctx.r13.u32 = 0x700D0000;
                    ctx.r3.u32 = 0;
                    ctx.r4.u32 = cbCtx;
                    PPC_CALL_INDIRECT_FUNC(cb);

                    if (PPC_LOAD_U32(cbCtx + 10900) != 0) {
                        ctx.r1.u32 = 0x700E0000;
                        ctx.r13.u32 = 0x700D0000;
                        ctx.r3.u32 = 1;
                        ctx.r4.u32 = cbCtx;
                        PPC_CALL_INDIRECT_FUNC(cb);
                    }
                }
            }
        }).detach();
    }
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__VdSetDisplayMode) {
    if (!PPC_LOAD_U32(0x700F0200)) {
        PPC_STORE_U32(0x700F0200, 1);
        std::thread([base]() {
            HMODULE hD3D = LoadLibraryA("d3d11.dll"), hComp = LoadLibraryA("d3dcompiler_47.dll");
            if (!hD3D || !hComp) return;
            WNDCLASSEXA wc{ sizeof(wc), CS_HREDRAW|CS_VREDRAW, [](HWND h, UINT m, WPARAM w, LPARAM l)->LRESULT {
                if (m == WM_DESTROY) { PostQuitMessage(0); ExitProcess(0); }
                return DefWindowProcA(h, m, w, l);
            }, 0, 0, GetModuleHandleA(nullptr), nullptr, LoadCursor(nullptr, IDC_ARROW), nullptr, nullptr, "MCLA_Win", nullptr };
            RegisterClassExA(&wc);
            RECT rc{ 0, 0, 1280, 720 }; AdjustWindowRect(&rc, WS_OVERLAPPEDWINDOW, FALSE);
            HWND hwnd = CreateWindowExA(0, "MCLA_Win", "Midnight Club: Los Angeles [PC D3D11]", WS_OVERLAPPEDWINDOW|WS_VISIBLE,
                CW_USEDEFAULT, CW_USEDEFAULT, rc.right-rc.left, rc.bottom-rc.top, nullptr, nullptr, wc.hInstance, nullptr);

            struct SCD { uint32_t W,H,RN,RD,Fmt,Scan,Scal,SC,SQ,BU,BC; HWND Out; BOOL Win; uint32_t SE,Fl; } scd{1280,720,60,1,87,0,0,1,0,0x20,2,hwnd,TRUE,0,0};
            auto pCreate = (HRESULT(WINAPI*)(void*,int,HMODULE,UINT,const uint32_t*,UINT,UINT,const SCD*,void**,void**,uint32_t*,void**))GetProcAddress(hD3D, "D3D11CreateDeviceAndSwapChain");
            uint32_t fl = 0xB000, outFl = 0;
            void *sc=nullptr, *dev=nullptr, *c3=nullptr, *bb=nullptr, *rtv=nullptr;
            if (FAILED(pCreate(nullptr, 1, nullptr, 0, &fl, 1, 7, &scd, &sc, &dev, &outFl, &c3))) return;

            GUID iidTex{ 0x6f15aaf2,0xd208,0x4e89,{0x9a,0xb4,0x48,0x95,0x35,0xd3,0x4f,0x9c} };
            ((HRESULT(WINAPI*)(void*,UINT,REFIID,void**))(*(void***)sc)[9])(sc, 0, iidTex, &bb);
            ((HRESULT(WINAPI*)(void*,void*,const void*,void**))(*(void***)dev)[9])(dev, bb, nullptr, &rtv);

            const char* hlsl =
                "Texture2D tx:register(t0);SamplerState sm:register(s0);"
                "struct V{float4 p:POSITION;float4 c:COLOR;float4 t:TEXCOORD;};"
                "struct P{float4 p:SV_POSITION;float4 c:COLOR;float4 t:TEXCOORD;};"
                "P VS(V i){P o;o.p=i.p;o.c=i.c;o.t=i.t;return o;}"
                "float4 PS(P i):SV_TARGET{"
                "  if(i.t.z<0.5)return i.c;"
                "  float4 s=tx.Sample(sm,i.t.xy);"
                "  int ch=(int)(i.t.w+0.5);"
                "  if(ch==0)return float4(i.c.rgb,i.c.a*s.r);"
                "  if(ch==1)return float4(i.c.rgb,i.c.a*s.g);"
                "  if(ch==2)return float4(i.c.rgb,i.c.a*s.b);"
                "  if(ch==3)return float4(i.c.rgb,i.c.a*s.a);"
                "  return s*i.c;"
                "}";
            auto pComp = (HRESULT(WINAPI*)(const void*,SIZE_T,const char*,const void*,void*,const char*,const char*,UINT,UINT,void**,void**))GetProcAddress(hComp, "D3DCompile");
            void *vsB=nullptr,*psB=nullptr,*err=nullptr,*vs=nullptr,*ps=nullptr,*lay=nullptr,*vb=nullptr,*bs=nullptr,*smp=nullptr;
            pComp(hlsl, strlen(hlsl), "s.hlsl", nullptr, nullptr, "VS", "vs_4_0", 0, 0, &vsB, &err);
            pComp(hlsl, strlen(hlsl), "s.hlsl", nullptr, nullptr, "PS", "ps_4_0", 0, 0, &psB, &err);
            void* vPtr = ((void*(WINAPI*)(void*))(*(void***)vsB)[3])(vsB); SIZE_T vSz = ((SIZE_T(WINAPI*)(void*))(*(void***)vsB)[4])(vsB);
            void* pPtr = ((void*(WINAPI*)(void*))(*(void***)psB)[3])(psB); SIZE_T pSz = ((SIZE_T(WINAPI*)(void*))(*(void***)psB)[4])(psB);
            ((HRESULT(WINAPI*)(void*,const void*,SIZE_T,void*,void**))(*(void***)dev)[12])(dev, vPtr, vSz, nullptr, &vs);
            ((HRESULT(WINAPI*)(void*,const void*,SIZE_T,void*,void**))(*(void***)dev)[15])(dev, pPtr, pSz, nullptr, &ps);

            struct IE { const char* N; UINT I,F,S,O,C,R; } el[3] = { {"POSITION",0,2,0,0,0,0}, {"COLOR",0,2,0,16,0,0}, {"TEXCOORD",0,2,0,32,0,0} };
            ((HRESULT(WINAPI*)(void*,const IE*,UINT,const void*,SIZE_T,void**))(*(void***)dev)[11])(dev, el, 3, vPtr, vSz, &lay);
            struct BD { UINT W,U,B,C,M,S; } bd{ 65536*48, 2, 1, 0x10000, 0, 0 };
            ((HRESULT(WINAPI*)(void*,const BD*,const void*,void**))(*(void***)dev)[3])(dev, &bd, nullptr, &vb);
            struct RTB { BOOL E; UINT SB,DB,BO,SBA,DBA,BOA; UINT8 M; }; struct BLD { BOOL A,I; RTB R[8]; } bld{};
            bld.R[0] = { TRUE, 5, 6, 1, 1, 6, 1, 0xF };
            ((HRESULT(WINAPI*)(void*,const BLD*,void**))(*(void***)dev)[20])(dev, &bld, &bs);
            struct SMPD { UINT F,U,V,W; float Mip; UINT Aniso,Cmp; float B[4],MinL,MaxL; } sd{ 0x15, 3, 3, 3, 0, 1, 1, {0,0,0,0}, 0, 3.4e38f };
            ((HRESULT(WINAPI*)(void*,const SMPD*,void**))(*(void***)dev)[23])(dev, &sd, &smp);

            void* ptrs[9] = { dev, c3, sc, rtv, vs, ps, lay, vb, bs };
            memcpy(base + 0x700F0210, ptrs, sizeof(ptrs));
            memcpy(base + 0x700F0258, &smp, sizeof(smp));
            PPC_STORE_U32(0x700F0204, 1);
            MSG msg{}; while (GetMessageA(&msg, nullptr, 0, 0) > 0) { TranslateMessage(&msg); DispatchMessageA(&msg); }
        }).detach();
    }
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__XamInputGetCapabilities) {
    uint32_t userIdx = ctx.r3.u32;
    uint32_t pCaps = ctx.r5.u32;
    if (userIdx != 0 || !pCaps) { ctx.r3.u64 = 1167; return; } // ERROR_DEVICE_NOT_CONNECTED
    memset(base + pCaps, 0, 20);
    PPC_STORE_U8(pCaps + 0, 1); // Type: XINPUT_DEVTYPE_GAMEPAD
    PPC_STORE_U8(pCaps + 1, 1); // SubType: XINPUT_DEVSUBTYPE_GAMEPAD
    PPC_STORE_U16(pCaps + 4, 0xFFFF); // Buttons
    PPC_STORE_U8(pCaps + 6, 0xFF); // LeftTrigger
    PPC_STORE_U8(pCaps + 7, 0xFF); // RightTrigger
    ctx.r3.u64 = 0; // ERROR_SUCCESS
}

PPC_FUNC(__imp__XamInputGetState) {
    uint32_t userIdx = ctx.r3.u32;
    uint32_t pState = ctx.r5.u32;
    if (userIdx != 0 || !pState) { ctx.r3.u64 = 1167; return; }
    static uint32_t pkt = 1;
    uint16_t btns = 0;
    if (GetAsyncKeyState(VK_RETURN) & 0x8000) btns |= 0x0010; // START
    if (GetAsyncKeyState(VK_SPACE)  & 0x8000) btns |= 0x1000; // A
    if (GetAsyncKeyState('Z')       & 0x8000) btns |= 0x1000; // A
    if (GetAsyncKeyState(VK_ESCAPE) & 0x8000) btns |= 0x2000; // B
    if (GetAsyncKeyState('X')       & 0x8000) btns |= 0x2000; // B
    if (GetAsyncKeyState(VK_UP)     & 0x8000) btns |= 0x0001; // DPAD_UP
    if (GetAsyncKeyState(VK_DOWN)   & 0x8000) btns |= 0x0002; // DPAD_DOWN
    if (GetAsyncKeyState(VK_LEFT)   & 0x8000) btns |= 0x0004; // DPAD_LEFT
    if (GetAsyncKeyState(VK_RIGHT)  & 0x8000) btns |= 0x0008; // DPAD_RIGHT
    uint8_t lt = (GetAsyncKeyState('S') & 0x8000) ? 255 : 0;
    uint8_t rt = (GetAsyncKeyState('W') & 0x8000) ? 255 : 0;
    memset(base + pState, 0, 16);
    PPC_STORE_U32(pState + 0, pkt++);
    PPC_STORE_U16(pState + 4, btns);
    PPC_STORE_U8(pState + 6, lt);
    PPC_STORE_U8(pState + 7, rt);
    ctx.r3.u64 = 0;
}

// HELPER
// HELPER



// HELPER
// HELPER
struct MCLA_CachedTex { void* tex; void* srv; uint64_t hash; };

static void* MCLA_GetTextureSRV(uint8_t* base, void* dev, std::unordered_map<uint64_t, MCLA_CachedTex>& texCache, uint32_t d0, uint32_t d1, uint32_t d2) {
    if (!dev || !base) return nullptr;
    uint32_t phys = (d1 & 0xFFFFF000u) + 0xA0000000u, fmt = d1 & 0x3Fu;
    uint32_t w = (d2 & 0x1FFFu) + 1u, h = ((d2 >> 13) & 0x1FFFu) + 1u;
    if (phys < 0xA0000000u || phys >= 0xC0000000u || !w || !h || w > 2048 || h > 2048) return nullptr;

    bool isBC = (fmt == 0x12 || fmt == 0x13 || fmt == 0x14);
    uint32_t rawBytes = isBC ? (((w + 3) / 4) * ((h + 3) / 4) * (fmt == 0x12 ? 8u : 16u)) : (w * h * 4u);
    if (phys + rawBytes >= 0xC0000000u) return nullptr;

    uint64_t hVal = 14695981039346656037ULL ^ fmt;
    uint32_t step = (rawBytes > 256) ? (rawBytes / 64) : 4;
    for (uint32_t off = 0; off + 4 <= rawBytes; off += step) {
        hVal ^= PPC_LOAD_U32(phys + off);
        hVal *= 1099511628211ULL;
    }

    uint64_t key = ((uint64_t)phys << 32) | ((uint64_t)w << 16) | h;
    auto it = texCache.find(key);
    if (it != texCache.end() && it->second.hash == hVal) return it->second.srv;

    if (it != texCache.end()) {
        if (it->second.srv) ((ULONG(WINAPI*)(void*))(*(void***)it->second.srv)[2])(it->second.srv);
        if (it->second.tex) ((ULONG(WINAPI*)(void*))(*(void***)it->second.tex)[2])(it->second.tex);
    }

    bool tiled = ((d0 >> 31) & 1u) != 0;
    auto tile2D = [](uint32_t x, uint32_t y, uint32_t width, uint32_t logBpp) -> uint32_t {
        uint32_t alignedWidth = (width + 31u) & ~31u;
        uint32_t macro = ((x >> 5) + (y >> 5) * (alignedWidth >> 5)) << (logBpp + 7);
        uint32_t micro = (((x & 7) + ((y & 6) << 2)) << logBpp);
        uint32_t offset = macro + ((micro & ~15u) << 1) + (micro & 15u) + ((y & 8) << (3 + logBpp)) + ((y & 1) << 4);
        uint32_t finalOff = (((offset & ~511u) << 3) + ((offset & 448u) << 2) + (offset & 63u) +
                            ((y & 16) << 7) + (((((y & 8) >> 2) + (x >> 3)) & 3) << 6));
        return finalOff >> logBpp;
    };

    uint32_t dxgiFmt = 87, pitch = w * 4;
    std::vector<uint8_t> buf;
    if (isBC) {
        dxgiFmt = (fmt == 0x12) ? 71 : (fmt == 0x14 ? 74 : 77);
        uint32_t bpb = (fmt == 0x12) ? 8 : 16, logBpp = (fmt == 0x12) ? 3 : 4;
        uint32_t bw = (w + 3) / 4, bh = (h + 3) / 4;
        pitch = bw * bpb; buf.resize(bw * bh * bpb);
        for (uint32_t by = 0; by < bh; by++) for (uint32_t bx = 0; bx < bw; bx++) {
            uint32_t sIdx = tiled ? tile2D(bx, by, bw, logBpp) : (by * bw + bx);
            uint32_t sOff = phys + sIdx * bpb; uint8_t* dst = &buf[(by * bw + bx) * bpb];
            if (sOff + bpb < 0xC0000000u) {
                for (uint32_t k = 0; k < bpb; k += 2) { dst[k] = PPC_LOAD_U8(sOff+k+1); dst[k+1] = PPC_LOAD_U8(sOff+k); }
                uint32_t cOff = (fmt == 0x12) ? 0 : 8;
                // Restaurar orden vertical de filas (0,1,2,3) tras el swap de 16 bits
                std::swap(dst[cOff + 4], dst[cOff + 5]);
                std::swap(dst[cOff + 6], dst[cOff + 7]);
                if (fmt == 0x14) {
                    // En DXT5, los 48 bits de alfa (bytes 2..7) vienen como 3 uint16 BE -> reconstruir 48 bits LE
                    uint16_t w0 = (uint16_t)dst[2] | ((uint16_t)dst[3] << 8);
                    uint16_t w1 = (uint16_t)dst[4] | ((uint16_t)dst[5] << 8);
                    uint16_t w2 = (uint16_t)dst[6] | ((uint16_t)dst[7] << 8);
                    uint64_t a48 = (uint64_t)w0 | ((uint64_t)w1 << 16) | ((uint64_t)w2 << 32);
                    for (int b = 0; b < 6; b++) dst[2 + b] = (uint8_t)((a48 >> (b * 8)) & 0xFF);
                }
            }
        }
    } else {
        buf.resize(w * h * 4);
        for (uint32_t y = 0; y < h; y++) for (uint32_t x = 0; x < w; x++) {
            uint32_t sIdx = tiled ? tile2D(x, y, w, 2) : (y * w + x);
            uint32_t sOff = phys + sIdx * 4; uint8_t* p = &buf[(y * w + x) * 4];
            if (sOff + 4 < 0xC0000000u) {
                uint32_t c = PPC_LOAD_U32(sOff);
                if (fmt == 0x02 || fmt == 0x00) { uint8_t lum = (c >> 24) & 0xFF; p[0]=lum; p[1]=lum; p[2]=lum; p[3]=255; }
                else { p[0]=c&0xFF; p[1]=(c>>8)&0xFF; p[2]=(c>>16)&0xFF; p[3]=(c>>24)&0xFF; }
            }
        }
    }
    struct T2D { UINT W,H,M,A,F,SC,SQ,U,B,C,Misc; } td{ w, h, 1, 1, dxgiFmt, 1, 0, 1, 8, 0, 0 };
    struct SubD { const void* p; UINT P, SP; } sd{ buf.data(), pitch, 0 };
    void *tex = nullptr, *srv = nullptr;
    if (SUCCEEDED(((HRESULT(WINAPI*)(void*,const T2D*,const SubD*,void**))(*(void***)dev)[5])(dev, &td, &sd, &tex)) && tex)
        ((HRESULT(WINAPI*)(void*,void*,const void*,void**))(*(void***)dev)[7])(dev, tex, nullptr, &srv);
    texCache[key] = { tex, srv, hVal };
    return srv;
}



PPC_FUNC(__imp__VdSwap) {
    struct PCVertex { float x, y, z, w, r, g, b, a, u, v, useTex, chan; };
    struct DrawBatch { void* srv; uint32_t startVert, vertCount; };
    static std::atomic<uint32_t> swapCount{0};
    static uint32_t lastCmd = 0xB880A000;
    static std::unordered_map<uint64_t, MCLA_CachedTex> texCache;
    static std::vector<PCVertex> verts;
    static std::vector<DrawBatch> batches;
    static void* rsNoCull = nullptr;
    uint32_t n = ++swapCount, cmdEnd = ctx.r3.u32;

    bool ready = PPC_LOAD_U32(0x700F0204) != 0;
    void* ptrs[9]{}; void* smp = nullptr;
    if (ready) { memcpy(ptrs, base + 0x700F0210, sizeof(ptrs)); memcpy(&smp, base + 0x700F0258, sizeof(smp)); }
    void *dev=ptrs[0], *c3=ptrs[1], *sc=ptrs[2], *rtv=ptrs[3], *vs=ptrs[4], *ps=ptrs[5], *lay=ptrs[6], *vb=ptrs[7], *bs=ptrs[8];

    if (ready && dev && !rsNoCull) {
        struct RSD { UINT Fill, Cull; BOOL FrontCCW; INT DepthBias; float DepthBiasClamp, SlopeScaledDepthBias; BOOL DepthClip, Scissor, Multisample, AntialiasedLine; } rsd{ 3, 1, FALSE, 0, 0.f, 0.f, TRUE, FALSE, FALSE, FALSE };
        ((HRESULT(WINAPI*)(void*,const RSD*,void**))(*(void***)dev)[22])(dev, &rsd, &rsNoCull);
    }

    verts.clear(); batches.clear();
    uint32_t curVB = 0, curD3 = 0, curStride = 36;
    void* curSRV = nullptr;

    auto pushBatch = [&](const PCVertex* triVerts, uint32_t count) {
        if (verts.size() + count >= 65536) return;
        uint32_t sV = (uint32_t)verts.size();
        for (uint32_t i = 0; i < count; i++) verts.push_back(triVerts[i]);
        if (!batches.empty() && batches.back().srv == curSRV) batches.back().vertCount += count;
        else batches.push_back({ curSRV, sV, count });
    };

    auto execPM4 = [&](auto& self, uint32_t startA, uint32_t endA, int depth) -> void {
        if (depth > 3 || startA < 0xA0000000u || endA <= startA || endA >= 0xC0000000u) return;
        for (uint32_t cur = startA; cur < endA; ) {
            uint32_t hdr = PPC_LOAD_U32(cur);
            if (!hdr) { cur += 4; continue; }
            uint32_t type = hdr >> 30;
            if (type == 0) {
                uint32_t cnt = ((hdr >> 16) & 0x3FFF) + 1, reg = hdr & 0x7FFF;
                if (reg == 0x4800 && cnt == 6 && PPC_LOAD_U32(cur+4)) {
                    uint32_t d0 = PPC_LOAD_U32(cur+4), d1 = PPC_LOAD_U32(cur+8), d2 = PPC_LOAD_U32(cur+12);
                    curSRV = ready ? MCLA_GetTextureSRV(base, dev, texCache, d0, d1, d2) : nullptr;
                    curD3 = PPC_LOAD_U32(cur+16);
                } else if (reg == 0x48BA && cnt == 6) {
                    uint32_t r = PPC_LOAD_U32(cur+20)&~3u;
                    curVB = r<0x20000000u?r+0xA0000000u:r;
                    uint32_t st = (PPC_LOAD_U32(cur+24) >> 16) & 0xFF;
                    curStride = (st >= 16 && st <= 64) ? st : 36;
                }
                cur += (cnt > 256) ? 4 : (1 + cnt) * 4;
            } else if (type == 3) {
                uint32_t cnt = ((hdr >> 16) & 0x3FFF) + 1, op = (hdr >> 8) & 0xFF;
                if (op == 0x3F && cnt >= 2) {
                    uint32_t r = PPC_LOAD_U32(cur+4)&~3u, a = r<0x20000000u?r+0xA0000000u:r, dw = PPC_LOAD_U32(cur+8)&0xFFFFFu;
                    self(self, a, a + dw * 4, depth + 1);
                } else if (op == 0x22 && cnt >= 2 && curVB >= 0xA0000000u && curVB < 0xC0000000u) {
                    uint32_t di = PPC_LOAD_U32(cur+8), nv = (di>>16)&0xFFFF, pt = di&0x3F;
                    uint32_t swA = (curD3>>12)&7u, swR = (curD3>>3)&7u;
                    float ch = (swA <= 3 && swR >= 4) ? (float)swA : 9.0f;

                    auto readV = [&](uint32_t idx, PCVertex& out) -> bool {
                        uint32_t bV = curVB + idx * curStride;
                        if (bV + curStride >= 0xC0000000u) return false;
                        uint32_t ux = PPC_LOAD_U32(bV), uy = PPC_LOAD_U32(bV + 4);
                        float fx = *(float*)&ux, fy = *(float*)&uy;
                        if (!(fx >= -512.f && fx <= 1920.f && fy >= -512.f && fy <= 1280.f)) return false;

                        uint32_t col = 0xFFFFFFFFu; float fu = 0.f, fv = 0.f;
                        if (curStride >= 36) { col = PPC_LOAD_U32(bV+24); uint32_t uu=PPC_LOAD_U32(bV+28), uv=PPC_LOAD_U32(bV+32); fu=*(float*)&uu; fv=*(float*)&uv; }
                        else if (curStride >= 24) { col = PPC_LOAD_U32(bV+12); uint32_t uu=PPC_LOAD_U32(bV+16), uv=PPC_LOAD_U32(bV+20); fu=*(float*)&uu; fv=*(float*)&uv; }
                        else if (curStride >= 16) { uint32_t uu=PPC_LOAD_U32(bV+8), uv=PPC_LOAD_U32(bV+12); fu=*(float*)&uu; fv=*(float*)&uv; }
                        float ht = (curSRV && fu >= -0.05f && fu <= 1.05f && fv >= -0.05f && fv <= 1.05f) ? 1.0f : 0.0f;
                        out = { (fx/640.f)-1.f, 1.f-(fy/360.f), 0, 1, ((col>>16)&0xFF)/255.f, ((col>>8)&0xFF)/255.f, (col&0xFF)/255.f, ((col>>24)&0xFF)/255.f, fu, fv, ht, ch };
                        return true;
                    };

                    if (nv == 4 && pt == 6) {
                        PCVertex q[4]{};
                        if (readV(0,q[0]) && readV(1,q[1]) && readV(2,q[2]) && readV(3,q[3])) {
                            PCVertex t[6] = { q[0], q[1], q[2], q[2], q[1], q[3] };
                            pushBatch(t, 6);
                        }
                    } else if (nv == 3 && pt == 8) {
                        PCVertex q[3]{};
                        if (readV(0,q[0]) && readV(1,q[1]) && readV(2,q[2])) {
                            PCVertex q3 = q[1];
                            q3.x = q[1].x + q[2].x - q[0].x; q3.y = q[1].y + q[2].y - q[0].y;
                            q3.u = q[1].u + q[2].u - q[0].u; q3.v = q[1].v + q[2].v - q[0].v;
                            PCVertex t[6] = { q[0], q[1], q[2], q[2], q[1], q3 };
                            pushBatch(t, 6);
                        }
                    } else if (pt == 13 && nv >= 4 && (nv % 2) == 0 && nv <= 256) {
                        for (uint32_t k = 0; k + 3 < nv; k += 2) {
                            PCVertex q[4]{};
                            if (readV(k,q[0]) && readV(k+1,q[1]) && readV(k+2,q[2]) && readV(k+3,q[3])) {
                                PCVertex t[6] = { q[0], q[1], q[2], q[2], q[1], q[3] };
                                pushBatch(t, 6);
                            }
                        }
                    } else if (pt == 4 && nv >= 3 && (nv % 3) == 0 && nv <= 1024) {
                        for (uint32_t k = 0; k + 2 < nv; k += 3) {
                            PCVertex t[3]{};
                            if (readV(k,t[0]) && readV(k+1,t[1]) && readV(k+2,t[2])) pushBatch(t, 3);
                        }
                    }
                } else if (op == 0x3D && cnt >= 2) {
                    uint32_t d = PPC_LOAD_U32(cur+4)&~3u; if (d<0x20000000u) d+=0xA0000000u;
                    for (uint32_t k = 1; k < cnt; k++) PPC_STORE_U32(d+(k-1)*4, PPC_LOAD_U32(cur+(1+k)*4));
                } else if (op == 0x58 && cnt >= 3) {
                    uint32_t d = PPC_LOAD_U32(cur+8)&~3u; if (d<0x20000000u) d+=0xA0000000u;
                    PPC_STORE_U32(d, PPC_LOAD_U32(cur+12));
                }
                cur += (cnt > 256) ? 4 : (1 + cnt) * 4;
            } else cur += 4;
        }
    };

    if (cmdEnd >= 0xB880A000 && cmdEnd < 0xB900A000) {
        if (lastCmd >= cmdEnd) lastCmd = (cmdEnd > 0xB880A400u) ? (cmdEnd - 0x400u) : 0xB880A000u;
        execPM4(execPM4, lastCmd, cmdEnd, 0);
        lastCmd = cmdEnd;
    }

    if (ready && sc && c3) {
        void** vt = *(void***)c3;
        float bg[4] = { 0,0,0,1 }, bf[4] = { 0,0,0,0 };
        ((void(WINAPI*)(void*,void*,const float[4]))vt[50])(c3, rtv, bg);
        ((void(WINAPI*)(void*,UINT,void*const*,void*))vt[33])(c3, 1, &rtv, nullptr);
        if (rsNoCull) ((void(WINAPI*)(void*,void*))vt[43])(c3, rsNoCull);
        struct VP { float X,Y,W,H,MinD,MaxD; } vp{ 0,0,1280,720,0,1 };
        ((void(WINAPI*)(void*,UINT,const VP*))vt[44])(c3, 1, &vp);
        if (!verts.empty()) {
            struct MS { void* p; uint32_t r, d; } m{};
            if (SUCCEEDED(((HRESULT(WINAPI*)(void*,void*,UINT,UINT,UINT,MS*))vt[14])(c3, vb, 0, 4, 0, &m)) && m.p) {
                memcpy(m.p, verts.data(), verts.size()*sizeof(PCVertex));
                ((void(WINAPI*)(void*,void*,UINT))vt[15])(c3, vb, 0);
                ((void(WINAPI*)(void*,void*))vt[17])(c3, lay);
                ((void(WINAPI*)(void*,UINT))vt[24])(c3, 4);
                UINT st = sizeof(PCVertex), off = 0;
                ((void(WINAPI*)(void*,UINT,UINT,void*const*,const UINT*,const UINT*))vt[18])(c3, 0, 1, &vb, &st, &off);
                ((void(WINAPI*)(void*,void*,void*const*,UINT))vt[11])(c3, vs, nullptr, 0);
                ((void(WINAPI*)(void*,void*,void*const*,UINT))vt[9])(c3, ps, nullptr, 0);
                ((void(WINAPI*)(void*,UINT,UINT,void*const*))vt[10])(c3, 0, 1, &smp);
                ((void(WINAPI*)(void*,void*,const float[4],UINT))vt[35])(c3, bs, bf, 0xFFFFFFFF);
                for (const auto& b : batches) {
                    if (b.srv) ((void(WINAPI*)(void*,UINT,UINT,void*const*))vt[8])(c3, 0, 1, &b.srv);
                    ((void(WINAPI*)(void*,UINT,UINT))vt[13])(c3, b.vertCount, b.startVert);
                }
            }
        }
        ((HRESULT(WINAPI*)(void*,UINT,UINT))(*(void***)sc)[8])(sc, 1, 0);
    } else Sleep(16);

    if (n == 1 || (n % 240) == 0) { printf("[GPU] VdSwap #%u | Quads: %zu | Texturas: %zu\n", n, verts.size()/6, texCache.size()); fflush(stdout); }
    ctx.r3.u64 = 0;
}

// HELPER

// HELPER
static void MCLA_CompleteOverlapped(uint8_t* base, uint32_t pOverlapped, uint32_t result, uint32_t extendedErr = 0) {
    if (!pOverlapped) return;
    PPC_STORE_U32(pOverlapped + 0, result);       // InternalLow (status)
    PPC_STORE_U32(pOverlapped + 4, extendedErr);  // InternalHigh (extended / bytes)
    uint32_t hEvent = PPC_LOAD_U32(pOverlapped + 16);
    if (hEvent) {
        // Se�alar evento Win32 asociado al handle Xbox si existe
        PPC_STORE_U32(pOverlapped + 8, 0);
    }
}

PPC_FUNC(__imp___vsnprintf) {
    uint32_t dstAddr = ctx.r3.u32;
    uint32_t count   = ctx.r4.u32;
    uint32_t fmtAddr = ctx.r5.u32;
    uint32_t vaAddr  = ctx.r6.u32;
    if (!dstAddr || !count || !fmtAddr) { ctx.r3.u64 = (uint64_t)-1; return; }

    const char* fmt = (const char*)(base + fmtAddr);
    char* dst = (char*)(base + dstAddr);
    uint32_t pos = 0, argIdx = 0;

    auto nextU32 = [&]() -> uint32_t {
        if (!vaAddr) return 0;
        uint32_t v = PPC_LOAD_U32(vaAddr + argIdx * 4);
        argIdx++;
        return v;
    };

    for (const char* p = fmt; *p && pos + 1 < count; ++p) {
        if (*p != '%') { dst[pos++] = *p; continue; }
        ++p;
        if (*p == '%') { dst[pos++] = '%'; continue; }
        char spec[16]{}; int sp = 0; spec[sp++] = '%';
        while (*p && strchr("-+ #0123456789.*", *p) && sp < 12) spec[sp++] = *p++;
        if (*p == 'l' || *p == 'h') ++p;
        char type = *p;
        spec[sp++] = type; spec[sp] = 0;

        char tmp[256]{};
        if (type == 's') {
            uint32_t sAddr = nextU32();
            const char* s = sAddr ? (const char*)(base + sAddr) : "(null)";
            snprintf(tmp, sizeof(tmp), "%s", s);
        } else if (type == 'd' || type == 'i') {
            snprintf(tmp, sizeof(tmp), spec, (int32_t)nextU32());
        } else if (type == 'u' || type == 'x' || type == 'X' || type == 'p') {
            snprintf(tmp, sizeof(tmp), spec, nextU32());
        } else if (type == 'c') {
            snprintf(tmp, sizeof(tmp), "%c", (char)nextU32());
        } else if (type == 'f' || type == 'g' || type == 'e') {
            uint32_t hi = nextU32(), lo = nextU32();
            uint64_t bits = ((uint64_t)hi << 32) | lo;
            double d = 0.0; memcpy(&d, &bits, sizeof(d));
            snprintf(tmp, sizeof(tmp), spec, d);
        } else {
            tmp[0] = type; tmp[1] = 0;
        }
        for (int k = 0; tmp[k] && pos + 1 < count; ++k) dst[pos++] = tmp[k];
    }
    dst[pos] = 0;
    ctx.r3.u64 = pos;
}

PPC_FUNC(__imp__XamContentGetDeviceState) {
    uint32_t deviceID = ctx.r3.u32;
    uint32_t pOverlapped = ctx.r4.u32;
    printf("[XAM] XamContentGetDeviceState(dev=%u, ov=0x%08X)\n", deviceID, pOverlapped); fflush(stdout);
    if (pOverlapped) { MCLA_CompleteOverlapped(base, pOverlapped, 0); ctx.r3.u64 = 0x3E5; } // ERROR_IO_PENDING
    else ctx.r3.u64 = 0; // ERROR_SUCCESS (conectado)
}

PPC_FUNC(__imp__XamContentGetDeviceData) {
    uint32_t deviceID = ctx.r3.u32;
    uint32_t pData = ctx.r4.u32;
    printf("[XAM] XamContentGetDeviceData(dev=%u, pData=0x%08X)\n", deviceID, pData); fflush(stdout);
    if (pData) {
        memset(base + pData, 0, 68);
        PPC_STORE_U32(pData + 0, 1); // DeviceID = 1 (HDD)
        PPC_STORE_U32(pData + 4, 1); // DeviceType = HDD
        PPC_STORE_U64(pData + 8, 1024ULL * 1024 * 1024);  // TotalBytes = 1 GB
        PPC_STORE_U64(pData + 16, 512ULL * 1024 * 1024);  // FreeBytes = 512 MB
        const wchar_t* name = L"Xbox 360 Hard Drive";
        for (int i = 0; name[i]; ++i) PPC_STORE_U16(pData + 24 + i * 2, (uint16_t)name[i]);
    }
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__XamContentCreateEnumerator) {
    uint32_t userIdx = ctx.r3.u32;
    uint32_t deviceID = ctx.r4.u32;
    uint32_t contentType = ctx.r5.u32;
    uint32_t flags = ctx.r6.u32;
    uint32_t itemsPerEnum = ctx.r7.u32;
    uint32_t pBufferSize = ctx.r8.u32;
    uint32_t phEnum = ctx.r9.u32;
    printf("[XAM] XamContentCreateEnumerator(user=%u, dev=%u, type=0x%X)\n", userIdx, deviceID, contentType); fflush(stdout);
    if (pBufferSize) PPC_STORE_U32(pBufferSize, 1024);
    if (phEnum) PPC_STORE_U32(phEnum, 0x80005501);
    ctx.r3.u64 = 0; // ERROR_SUCCESS
}

PPC_FUNC(__imp__XamContentCreateEx) {
    uint32_t userIdx = ctx.r3.u32;
    uint32_t szRootName = ctx.r4.u32;
    uint32_t pContentData = ctx.r5.u32;
    uint32_t flags = ctx.r6.u32;
    uint32_t pdwDisposition = ctx.r7.u32;
    uint32_t pdwLicenseMask = ctx.r8.u32;
    uint32_t qwFileSize = ctx.r9.u32;
    uint32_t pOverlapped = PPC_LOAD_U32(ctx.r1.u32 + 0x54);

    const char* root = szRootName ? (const char*)(base + szRootName) : "save";
    printf("[XAM] XamContentCreateEx(user=%u, root='%s', flags=0x%X, ov=0x%08X)\n", userIdx, root, flags, pOverlapped); fflush(stdout);

    CreateDirectoryA("EXTRAIDO\\midmets4\\save", nullptr);
    if (pdwDisposition) PPC_STORE_U32(pdwDisposition, 1); // XCONTENTFLAG_CREATEDNEW
    if (pdwLicenseMask) PPC_STORE_U32(pdwLicenseMask, 0xFFFFFFFF);
    if (pOverlapped) { MCLA_CompleteOverlapped(base, pOverlapped, 0); ctx.r3.u64 = 0x3E5; }
    else ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__XamContentClose) {
    uint32_t szRootName = ctx.r3.u32;
    uint32_t pOverlapped = ctx.r4.u32;
    if (pOverlapped) { MCLA_CompleteOverlapped(base, pOverlapped, 0); ctx.r3.u64 = 0x3E5; }
    else ctx.r3.u64 = 0;
}



PPC_FUNC(__imp__VdRetrainEDRAMWorker) {
    ctx.r3.u64 = 0;
}





PPC_FUNC(__imp__NtCreateFile) {
    std::string ruta = TraducirRutaXbox(ctx.r5.u32, base);
    HANDLE h = CreateFileA(ruta.c_str(), GENERIC_READ, FILE_SHARE_READ, nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (h == INVALID_HANDLE_VALUE) {
        printf("[FS-FAIL] No encontrado: \"%s\"\n", ruta.c_str()); fflush(stdout);
        if (ctx.r6.u32) PPC_STORE_U32(ctx.r6.u32, 0xC0000034);
        ctx.r3.u64 = 0xC0000034;
        return;
    }
    printf("[FS] NtCreateFile -> \"%s\"\n", ruta.c_str()); fflush(stdout);
    uint32_t id = RegisterHandle(h);
    if (ctx.r3.u32) PPC_STORE_U32(ctx.r3.u32, id);
    if (ctx.r6.u32) { PPC_STORE_U32(ctx.r6.u32, 0); PPC_STORE_U32(ctx.r6.u32 + 4, 1); }
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__NtOpenFile) { __imp__NtCreateFile(ctx, base); }

// --- Bloque actualizado por asistente ---
PPC_FUNC(__imp__VdIsHSIOTrainingSucceeded) {
    ctx.r3.u64 = 0;
}
