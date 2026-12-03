import re, os

os.makedirs("runtime", exist_ok=True)

implemented = set()
if os.path.exists("runtime/kernel_impl.cpp"):
    with open("runtime/kernel_impl.cpp", "r", encoding="utf-8", errors="ignore") as f:
        implemented = set(re.findall(r"PPC_FUNC\((__imp__[^\)]+)\)", f.read()))

with open("imports_mcla.txt", "r", encoding="utf-8", errors="ignore") as f:
    lines = f.readlines()

funcs = []
for line in lines:
    m = re.search(r"PPC_EXTERN_FUNC\((__imp__[^\)]+)\)", line)
    if m:
        funcs.append(m.group(1).strip())

with open("runtime/kernel_stubs.cpp", "w", encoding="utf-8") as out:
    out.write('#include <cstdio>\n')
    out.write('#include <cstdint>\n')
    out.write('#include "../ppc/ppc_config.h"\n')
    out.write('#include "../ppc/ppc_context.h"\n')
    out.write('#include "../ppc/ppc_recomp_shared.h"\n\n')
    out.write('struct KernelImportEntry { const char* name; PPCFunc* host; };\n\n')
    for fn in funcs:
        if fn not in implemented:
            out.write(f'PPC_FUNC({fn}) {{\n')
            out.write(f'    static bool logged = false;\n')
            out.write(f'    printf("[STUB] {fn}\\n"); fflush(stdout);\n')
            out.write(f'    ctx.r3.u64 = 0;\n')
            out.write('}\n\n')
    out.write('KernelImportEntry KernelImports[] = {\n')
    for fn in funcs:
        out.write(f'    {{ "{fn}", {fn} }},\n')
    out.write('    { nullptr, nullptr }\n')
    out.write('};\n')

print(f"Listo: {len(implemented)} reales en kernel_impl.cpp | {len(funcs) - len(implemented)} stubs pendientes.")
