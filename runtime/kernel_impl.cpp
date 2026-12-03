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
    ctx.r3.u64 = aligned;
}

PPC_FUNC(__imp__MmFreePhysicalMemory) { ctx.r3.u64 = 0; }
PPC_FUNC(__imp__MmQueryAllocationSize) { ctx.r3.u64 = 0x10000; }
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

PPC_FUNC(__imp__NtCreateEvent) {
    uint32_t id = RegisterHandle(CreateEventW(nullptr, ctx.r6.u32 == 0, ctx.r7.u32 != 0, nullptr));
    if (ctx.r3.u32) PPC_STORE_U32(ctx.r3.u32, id);
    ctx.r3.u64 = 0;
}
PPC_FUNC(__imp__NtSetEvent) {
    HANDLE h = LookupHandle(ctx.r3.u32);
    if (h) SetEvent(h);
    if (ctx.r4.u32) PPC_STORE_U32(ctx.r4.u32, 0);
    ctx.r3.u64 = 0;
}
PPC_FUNC(__imp__NtClearEvent) { HANDLE h = LookupHandle(ctx.r3.u32); if (h) ResetEvent(h); ctx.r3.u64 = 0; }
PPC_FUNC(__imp__NtPulseEvent) { HANDLE h = LookupHandle(ctx.r3.u32); if (h) PulseEvent(h); ctx.r3.u64 = 0; }
PPC_FUNC(__imp__NtCreateSemaphore) {
    int32_t maxC = ctx.r7.s32 > 0 ? ctx.r7.s32 : 1024;
    uint32_t id = RegisterHandle(CreateSemaphoreW(nullptr, ctx.r6.s32, maxC, nullptr));
    if (ctx.r3.u32) PPC_STORE_U32(ctx.r3.u32, id);
    ctx.r3.u64 = 0;
}
PPC_FUNC(__imp__NtReleaseSemaphore) {
    HANDLE h = LookupHandle(ctx.r3.u32);
    LONG prev = 0;
    if (h) ReleaseSemaphore(h, ctx.r4.s32 > 0 ? ctx.r4.s32 : 1, &prev);
    if (ctx.r5.u32) PPC_STORE_U32(ctx.r5.u32, prev);
    ctx.r3.u64 = 0;
}
PPC_FUNC(__imp__NtCreateMutant) {
    uint32_t id = RegisterHandle(CreateMutexW(nullptr, ctx.r6.u32 != 0, nullptr));
    if (ctx.r3.u32) PPC_STORE_U32(ctx.r3.u32, id);
    ctx.r3.u64 = 0;
}
PPC_FUNC(__imp__NtReleaseMutant) { HANDLE h = LookupHandle(ctx.r3.u32); if (h) ReleaseMutex(h); ctx.r3.u64 = 0; }
PPC_FUNC(__imp__NtWaitForSingleObjectEx) {
    HANDLE h = LookupHandle(ctx.r3.u32);
    if (!h) { ctx.r3.u64 = 0; return; }
    DWORD ms = INFINITE;
    if (ctx.r6.u32) {
        int64_t t = (int64_t)PPC_LOAD_U64(ctx.r6.u32);
        ms = (t == 0) ? 0 : (t < 0 ? (DWORD)(-t / 10000) : INFINITE);
    }
    ctx.r3.u64 = (WaitForSingleObject(h, ms) == WAIT_TIMEOUT) ? 0x00000102 : 0;
}
PPC_FUNC(__imp__NtWaitForMultipleObjectsEx) {
    uint32_t count = ctx.r3.u32;
    uint32_t handlesPtr = ctx.r4.u32;
    if (count == 0 || !handlesPtr) { ctx.r3.u64 = 0; return; }
    std::vector<HANDLE> wh;
    for (uint32_t i = 0; i < count; ++i) {
        HANDLE h = LookupHandle(PPC_LOAD_U32(handlesPtr + i * 4));
        if (h) wh.push_back(h);
    }
    if (wh.empty()) { ctx.r3.u64 = 0; return; }
    DWORD ms = INFINITE;
    if (ctx.r8.u32) {
        int64_t t = (int64_t)PPC_LOAD_U64(ctx.r8.u32);
        ms = (t == 0) ? 0 : (t < 0 ? (DWORD)(-t / 10000) : INFINITE);
    }
    DWORD res = WaitForMultipleObjects((DWORD)wh.size(), wh.data(), ctx.r5.u32 == 0, ms);
    ctx.r3.u64 = (res == WAIT_TIMEOUT) ? 0x00000102 : (res - WAIT_OBJECT_0);
}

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
PPC_FUNC(__imp__KeWaitForSingleObject) {
    HANDLE h = nullptr;
    {
        std::lock_guard<std::mutex> lock(g_keObjMutex);
        auto it = g_keObjects.find(ctx.r3.u32);
        if (it != g_keObjects.end()) h = it->second;
    }
    if (!h) h = GetOrCreateKeSemaphore(ctx.r3.u32);
    DWORD ms = INFINITE;
    if (ctx.r7.u32) {
        int64_t t = (int64_t)PPC_LOAD_U64(ctx.r7.u32);
        ms = (t == 0) ? 0 : (t < 0 ? (DWORD)(-t / 10000) : INFINITE);
    }
    ctx.r3.u64 = (WaitForSingleObject(h, ms) == WAIT_TIMEOUT) ? 0x00000102 : 0;
}
static std::atomic<uint32_t> g_nextTlsSlot{ 1 };
static thread_local std::unordered_map<uint32_t, uint32_t> t_tlsValues;
PPC_FUNC(__imp__KeTlsAlloc) { ctx.r3.u64 = g_nextTlsSlot.fetch_add(1); }
PPC_FUNC(__imp__KeTlsFree) { ctx.r3.u64 = 1; }
PPC_FUNC(__imp__KeTlsGetValue) { auto it = t_tlsValues.find(ctx.r3.u32); ctx.r3.u64 = (it != t_tlsValues.end()) ? it->second : 0; }
PPC_FUNC(__imp__KeTlsSetValue) { t_tlsValues[ctx.r3.u32] = ctx.r4.u32; ctx.r3.u64 = 1; }

PPC_FUNC(__imp__KeQueryPerformanceFrequency) { ctx.r3.u64 = 50000000ULL; }
PPC_FUNC(__imp__KeQuerySystemTime) {
    FILETIME ft; GetSystemTimeAsFileTime(&ft);
    if (ctx.r3.u32) PPC_STORE_U64(ctx.r3.u32, ((uint64_t)ft.dwHighDateTime << 32) | ft.dwLowDateTime);
    ctx.r3.u64 = 0;
}
PPC_FUNC(__imp__RtlInitializeCriticalSection) { if (ctx.r3.u32) memset(base + ctx.r3.u32, 0, 28); ctx.r3.u64 = 0; }
PPC_FUNC(__imp__RtlInitializeCriticalSectionAndSpinCount) { if (ctx.r3.u32) memset(base + ctx.r3.u32, 0, 28); ctx.r3.u64 = 0; }
PPC_FUNC(__imp__RtlEnterCriticalSection) { ctx.r3.u64 = 0; }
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
PPC_FUNC(__imp__NtCreateFile) {
    std::string ruta = TraducirRutaXbox(ctx.r5.u32, base);
    printf("[FS] NtCreateFile -> \"%s\"\n", ruta.c_str());
    fflush(stdout);
    HANDLE h = CreateFileA(ruta.c_str(), GENERIC_READ, FILE_SHARE_READ, nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (h == INVALID_HANDLE_VALUE) {
        if (ctx.r6.u32) PPC_STORE_U32(ctx.r6.u32, 0xC0000034);
        ctx.r3.u64 = 0xC0000034;
        return;
    }
    uint32_t id = RegisterHandle(h);
    if (ctx.r3.u32) PPC_STORE_U32(ctx.r3.u32, id);
    if (ctx.r6.u32) { PPC_STORE_U32(ctx.r6.u32, 0); PPC_STORE_U32(ctx.r6.u32 + 4, 1); }
    ctx.r3.u64 = 0;
}
PPC_FUNC(__imp__NtOpenFile) { __imp__NtCreateFile(ctx, base); }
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
PPC_FUNC(__imp__NtReadFile) {
    HANDLE h = LookupHandle(ctx.r3.u32);
    HANDLE hEv = ctx.r4.u32 ? LookupHandle(ctx.r4.u32) : nullptr;
    if (!h || !ctx.r8.u32) { ctx.r3.u64 = 0xC0000008; return; }
    if (ctx.r10.u32) {
        LARGE_INTEGER li; li.QuadPart = (LONGLONG)PPC_LOAD_U64(ctx.r10.u32);
        SetFilePointerEx(h, li, nullptr, FILE_BEGIN);
    }
    DWORD br = 0;
    BOOL ok = ReadFile(h, base + ctx.r8.u32, ctx.r9.u32, &br, nullptr);
    if (ctx.r7.u32) { PPC_STORE_U32(ctx.r7.u32, ok ? 0 : 0xC0000001); PPC_STORE_U32(ctx.r7.u32 + 4, br); }
    if (hEv) SetEvent(hEv);
    ctx.r3.u64 = ok ? 0 : 0xC0000001;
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
PPC_FUNC(__imp__KeDelayExecutionThread) {
    if (ctx.r5.u32) { int64_t v = (int64_t)PPC_LOAD_U64(ctx.r5.u32); if (v < 0) Sleep((DWORD)(-v / 10000)); }
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__ObDereferenceObject) { ctx.r3.u64 = 0; }

PPC_FUNC(__imp__VdInitializeEngines) { printf("[GPU] VdInitializeEngines -> OK!\n"); fflush(stdout); ctx.r3.u64 = 1; }
PPC_FUNC(__imp__VdSetGraphicsInterruptCallback) { ctx.r3.u64 = 0; }
PPC_FUNC(__imp__VdSetSystemCommandBufferGpuIdentifierAddress) { ctx.r3.u64 = 0; }
PPC_FUNC(__imp__VdInitializeRingBuffer) { ctx.r3.u64 = 0; }
PPC_FUNC(__imp__VdEnableRingBufferRPtrWriteBack) { ctx.r3.u64 = 0; }
PPC_FUNC(__imp__VdCallGraphicsNotificationRoutines) { ctx.r3.u64 = 0; }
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
PPC_FUNC(__imp__VdSetDisplayMode) { printf("[GPU] VdSetDisplayMode -> 1280x720\n"); fflush(stdout); ctx.r3.u64 = 0; }
PPC_FUNC(__imp__VdSetDisplayModeOverride) { ctx.r3.u64 = 0; }
PPC_FUNC(__imp__VdPersistDisplay) { ctx.r3.u64 = 0; }
PPC_FUNC(__imp__VdSwap) {
    static int f = 0;
    if (++f <= 5) { printf("[GPU] VdSwap -> Frame #%d!\n", f); fflush(stdout); }
    ctx.r3.u64 = 0;
}
PPC_FUNC(__imp__VdGetSystemCommandBuffer) {
    if (ctx.r3.u32) PPC_STORE_U32(ctx.r3.u32, 0xB8300000);
    if (ctx.r4.u32) PPC_STORE_U32(ctx.r4.u32, 0x10000);
    ctx.r3.u64 = 1;
}
PPC_FUNC(__imp__VdQuerySystemCommandBuffer) { ctx.r3.u64 = 0; }
PPC_FUNC(sub_821BD618) {
    uint32_t m = ctx.r3.u32;
    const char* s = (m > 0x10000 && m < 0xF0000000) ? (const char*)(base + m) : "(sin texto)";
    printf("\n[RAGE ERROR] sub_821BD618: \"%s\" (r4=0x%08X)\n", s, ctx.r4.u32);
    fflush(stdout);
    ExitProcess(1);
}

// --- Bloque actualizado por asistente ---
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

// --- Bloque actualizado por asistente ---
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

// --- Bloque actualizado por asistente ---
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
