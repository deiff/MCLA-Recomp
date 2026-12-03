cmake_minimum_required(VERSION 3.20)
set(CMAKE_C_COMPILER "clang-cl")
set(CMAKE_CXX_COMPILER "clang-cl")
project(MCLA_Recomp LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
add_compile_definitions(NOMINMAX)
add_compile_options(/O2 /arch:AVX2 -Wno-everything)

file(GLOB PPC_SOURCES "ppc/*.cpp")

add_executable(MCLA_Recomp 
    runtime/main.cpp 
    runtime/kernel_impl.cpp
    runtime/kernel_stubs.cpp 
    XenonRecomp/XenonUtils/xex.cpp
    XenonRecomp/XenonUtils/image.cpp
    XenonRecomp/XenonUtils/xex_patcher.cpp
    XenonRecomp/XenonUtils/memory_mapped_file.cpp
    XenonRecomp/thirdparty/libmspack/libmspack/mspack/lzxd.c
    XenonRecomp/thirdparty/tiny-AES-c/aes.c
    ${PPC_SOURCES}
)

target_include_directories(MCLA_Recomp PRIVATE 
    ppc 
    XenonRecomp/XenonUtils 
    XenonRecomp/thirdparty/simde
    XenonRecomp/thirdparty/libmspack/libmspack/mspack
    XenonRecomp/thirdparty/tiny-AES-c
    XenonRecomp/thirdparty/TinySHA1
)
