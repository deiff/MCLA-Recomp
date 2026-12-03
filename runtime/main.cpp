#include <cstdio>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <vector>
#include <windows.h>
#include "../ppc/ppc_config.h"
#include "../ppc/ppc_context.h"
#include "../ppc/ppc_recomp_shared.h"
#include "xex.h"
#include "image.h"

struct KernelImportEntry { const char* name; PPCFunc* host; };
extern KernelImportEntry KernelImports[];
extern PPCFuncMapping PPCFuncMappings[];
uint8_t* g_base = nullptr;
PPCContext* g_ctx = nullptr;
thread_local PPCContext* tl_ctx = nullptr;

LONG WINAPI CrashHandler(EXCEPTION_POINTERS* ep) {
    uint64_t faultAddr = ep->ExceptionRecord->NumberParameters >= 2 
        ? ep->ExceptionRecord->ExceptionInformation[1] : 0ULL;
    uint64_t xboxAddr = (g_base && faultAddr >= (uint64_t)g_base) 
        ? (faultAddr - (uint64_t)g_base) : faultAddr;
    PPCContext* c = tl_ctx ? tl_ctx : g_ctx; uint32_t lr = c ? c->lr : 0; if(c) printf("[REGS] r3=%08X r4=%08X r30=%08X r31=%08X\n", c->r3.u32, c->r4.u32, c->r30.u32, c->r31.u32); if(c && c->r30.u32 > 0x10000) printf("[TASK] fn=0x%08X arg0=0x%08X arg1=0x%08X arg2=0x%08X\n", _byteswap_ulong(*(uint32_t*)(g_base + c->r30.u32 + 52)), _byteswap_ulong(*(uint32_t*)(g_base + c->r3.u32)), _byteswap_ulong(*(uint32_t*)(g_base + c->r3.u32 + 4)), _byteswap_ulong(*(uint32_t*)(g_base + c->r3.u32 + 8)));
    printf("\n[CRASH] Excepcion 0x%08lX | Dir. Xbox 360: 0x%08llX | Ultima llamada (LR): 0x%08X\n",
        ep->ExceptionRecord->ExceptionCode, xboxAddr, lr);
    fflush(stdout);
    return EXCEPTION_EXECUTE_HANDLER;
}

int main() {
    SetUnhandledExceptionFilter(CrashHandler);
    printf("=== Iniciando MCLA Recompiled (Cargador XEX nativo) ===\n");

    g_base = (uint8_t*)VirtualAlloc(nullptr, 0x110000000ULL, MEM_RESERVE, PAGE_READWRITE);
    if (!g_base) return 1;

    // Activar los 4 GB completos de espacio virtual de Xbox 360 sin ningun hueco
    VirtualAlloc(g_base + 0x00010000ULL, 0x1FFF0000ULL, MEM_COMMIT, PAGE_READWRITE); // 0x00010000 - 0x20000000
    VirtualAlloc(g_base + 0x20000000ULL, 0x20000000ULL, MEM_COMMIT, PAGE_READWRITE); // 0x20000000 - 0x40000000
    VirtualAlloc(g_base + 0x40000000ULL, 0x40000000ULL, MEM_COMMIT, PAGE_READWRITE); // 0x40000000 - 0x80000000
    VirtualAlloc(g_base + 0x80000000ULL, 0x40000000ULL, MEM_COMMIT, PAGE_READWRITE); // 0x80000000 - 0xC0000000
    VirtualAlloc(g_base + 0xC0000000ULL, 0x3FFF0000ULL, MEM_COMMIT, PAGE_READWRITE); // 0xC0000000 - 0xFFFF0000

    std::ifstream file("EXTRAIDO/midmets4/default.xex", std::ios::binary | std::ios::ate);
    if (!file) return 1;
    size_t fileSize = file.tellg();
    file.seekg(0, std::ios::beg);
    std::vector<uint8_t> xexData(fileSize);
    file.read(reinterpret_cast<char*>(xexData.data()), fileSize);

    Image img = Xex2LoadImage(xexData.data(), xexData.size());
    printf("[OK] XEX descomprimido: Base=0x%08zX | Size=0x%X | Entry=0x%08zX | Simbolos=%zu\n",
        img.base, img.size, img.entry_point, img.symbols.size());

    memcpy(g_base + img.base, img.data.get(), img.size);

    size_t count = 0;
    for (size_t i = 0; PPCFuncMappings[i].guest != 0; i++) {
        PPC_LOOKUP_FUNC(g_base, PPCFuncMappings[i].guest) = PPCFuncMappings[i].host;
        count++;
    }
    printf("[OK] %zu funciones del motor RAGE enlazadas.\n", count);

    size_t linkedImports = 0;
    for (const auto& sym : img.symbols) {
        for (size_t i = 0; KernelImports[i].name != nullptr; i++) {
            if (sym.name == KernelImports[i].name) {
                PPC_LOOKUP_FUNC(g_base, (uint32_t)sym.address) = KernelImports[i].host;
                linkedImports++;
                break;
            }
        }
    }
    printf("[OK] %zu/%zu imports del kernel Xbox 360 conectados.\n", linkedImports, img.symbols.size());

    *(uint32_t*)(g_base + 0x6F001000 + 0)   = _byteswap_ulong(0x6F002000);
    *(uint32_t*)(g_base + 0x6F001000 + 256) = _byteswap_ulong(0x6F003000);
    *(uint32_t*)(g_base + 0x6F003000 + 332) = _byteswap_ulong(1);

    PPCContext ctx{};
    g_ctx = &ctx;
    tl_ctx = &ctx;
    ctx.r1.u32 = 0x6FFF0000;
    ctx.r13.u32 = 0x6F001000;
    ctx.r27.u32 = 0x82010000;
    ctx.r16.u32 = 0x82010000;

    printf("[RUN] Saltando al Entry Point real del XEX (0x%08zX)...\n", img.entry_point);
    fflush(stdout);

    sub_821322B0(ctx, g_base);

    printf("[FIN] Ejecucion terminada.\n");
    return 0;
}
