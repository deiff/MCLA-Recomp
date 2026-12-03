import subprocess
import os
import re

VS_VARS = r"C:\Program Files\Microsoft Visual Studio\2022\Community\Common7\Tools\VsDevCmd.bat"
if not os.path.exists(VS_VARS):
    VS_VARS = r"C:\Program Files\Microsoft Visual Studio\18\Community\Common7\Tools\VsDevCmd.bat"

def copiar_al_portapapeles(texto):
    p = subprocess.Popen(['clip'], stdin=subprocess.PIPE)
    p.communicate(texto.encode('utf-8', errors='replace'))

def leer_del_portapapeles():
    out = subprocess.check_output(['powershell', '-command', 'Get-Clipboard'], text=True, encoding='utf-8', errors='replace')
    return out.strip()

def eliminar_funcion_cpp(texto, nombre_fn):
    patron = f"PPC_FUNC({nombre_fn})"
    while patron in texto:
        idx = texto.find(patron)
        llave_abre = texto.find("{", idx)
        if llave_abre == -1:
            break
        nivel = 0
        pos = llave_abre
        while pos < len(texto):
            if texto[pos] == "{":
                nivel += 1
            elif texto[pos] == "}":
                nivel -= 1
                if nivel == 0:
                    pos += 1
                    break
            pos += 1
        texto = texto[:idx] + texto[pos:]
    return texto

def compilar_y_ejecutar():
    print("\n[1/3] Actualizando tabla de funciones (generar_runtime.py)...")
    subprocess.run(["python", "generar_runtime.py"], check=True)

    print("[2/3] Compilando MCLA_Recomp.exe en segundo plano...")
    cmd_build = f'call "{VS_VARS}" -arch=x64 >nul && cmake --build out\\build\\x64-Release --target MCLA_Recomp'
    res_build = subprocess.run(cmd_build, shell=True, capture_output=True, text=True, encoding='utf-8', errors='replace')

    if res_build.returncode != 0:
        print("\n[ERROR DE COMPILACION]")
        print(res_build.stdout[-1500:])
        print(res_build.stderr[-1500:])
        informe = "ERROR DE COMPILACION:\n" + res_build.stdout[-1500:] + "\n" + res_build.stderr[-1500:]
        copiar_al_portapapeles(informe)
        print("\n>>> El error se ha COPIADO AL PORTAPAPELES. Ve al chat y pulsa Ctrl+V.")
        return

    print("[3/3] Ejecutando MCLA_Recomp.exe (max 8 seg)...\n" + "="*50)
    try:
        res_run = subprocess.run([r"out\build\x64-Release\MCLA_Recomp.exe"], capture_output=True, text=True, encoding='utf-8', errors='replace', timeout=8)
        salida = res_run.stdout + "\n" + res_run.stderr
    except subprocess.TimeoutExpired as e:
        out = e.stdout.decode('utf-8', errors='replace') if isinstance(e.stdout, bytes) else (e.stdout or "")
        err = e.stderr.decode('utf-8', errors='replace') if isinstance(e.stderr, bytes) else (e.stderr or "")
        salida = out + "\n" + err + "\n[INFO] El juego sigue corriendo tras 8 segundos (sin crash)."

    print(salida)
    print("="*50)

    copiar_al_portapapeles("RESULTADO EJECUCION:\n" + salida.strip())
    print("\n>>> Resultado COPIADO AL PORTAPAPELES. Ve al chat y pulsa Ctrl+V.")

def aplicar_codigo_y_probar():
    codigo = leer_del_portapapeles()
    if "PPC_FUNC(" not in codigo:
        print("\n[AVISO] No detecto ninguna funcion 'PPC_FUNC(...)' en tu portapapeles.")
        return

    with open(r"runtime\kernel_impl.cpp", "r", encoding="utf-8", errors="ignore") as f:
        actual = f.read()

    nuevas_funcs = re.findall(r"PPC_FUNC\(([^\)]+)\)", codigo)
    for fn in nuevas_funcs:
        if f"PPC_FUNC({fn})" in actual:
            print(f"[INFO] Actualizando funcion existente: {fn}")
            actual = eliminar_funcion_cpp(actual, fn)

    with open(r"runtime\kernel_impl.cpp", "w", encoding="utf-8") as f:
        f.write(actual.rstrip() + "\n\n// --- Bloque actualizado por asistente ---\n" + codigo.strip() + "\n")

    print(f"\n[OK] Aplicadas {len(nuevas_funcs)} funciones en kernel_impl.cpp.")
    compilar_y_ejecutar()

while True:
    print("\n" + "*"*55)
    print("   ASISTENTE AUTOMATICO - MIDNIGHT CLUB LA PORT")
    print("*"*55)
    print("  1 -> Compilar, ejecutar y copiar resultado para el chat")
    print("  2 -> Aplicar/Actualizar codigo del chat en kernel_impl.cpp")
    print("  0 -> Salir")
    opcion = input("\nElige una opcion (1, 2 o 0) y pulsa Enter: ").strip()

    if opcion == "1":
        compilar_y_ejecutar()
    elif opcion == "2":
        aplicar_codigo_y_probar()
    elif opcion == "0":
        break
