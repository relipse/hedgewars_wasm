# Hedgewars for the browser without threads: WebWars' generated C (GPL-2.0), DaveLearn's no-thread glue (GPL-2.0), step.c.
cmake_minimum_required(VERSION 3.24)
project(hedgewars-web C)
set(CMAKE_C_STANDARD 17)
set(CMAKE_C_EXTENSIONS ON)
add_compile_options(-ffile-prefix-map=${CMAKE_SOURCE_DIR}=.)  # no folder names of the building computer in the result
set(E ${CMAKE_SOURCE_DIR}/webwars/hedgewars)
file(GLOB GEN ${CMAKE_SOURCE_DIR}/webwars/generated/pas2c/*.c)
file(GLOB RTL ${E}/project_files/hwc/rtl/*.c)
file(GLOB LUA ${E}/misc/liblua/*.c)
list(FILTER LUA EXCLUDE REGEX "/(print|lua|luac)\\.c$")
set(PORTS --use-port=sdl2 --use-port=sdl2_image:formats=png --use-port=sdl2_mixer:formats=ogg --use-port=sdl2_ttf)
add_library(support OBJECT ${LUA} port/physfs.c port/web.c port/gl1.c ${E}/misc/libphyslayer/hwpacksmounter.c ${E}/misc/libphyslayer/physfslualoader.c ${E}/misc/libphyslayer/physfsrwops.c)
target_include_directories(support PRIVATE port ${E}/misc/liblua ${E}/misc/libphyslayer)
target_compile_options(support PRIVATE ${PORTS} -O3 -w -sSUPPORT_LONGJMP=wasm)
add_executable(hwengine ${GEN} ${RTL} port/step.c)
target_link_libraries(hwengine PRIVATE support ${CMAKE_SOURCE_DIR}/build-rust/wasm32-unknown-emscripten/release/libhwengine_future.a)
target_include_directories(hwengine PRIVATE ${E}/project_files/hwc/rtl ${CMAKE_SOURCE_DIR}/webwars/generated/pas2c port ${E}/misc/liblua ${E}/misc/libphyslayer)
target_compile_definitions(hwengine PRIVATE PAS2C GL2 EMSCRIPTEN GL_GLEXT_PROTOTYPES HWLIBRARY USE_TOUCH_INTERFACE EMSCRIPTEN_MOBILE)
target_compile_options(hwengine PRIVATE ${PORTS} -O3 -w -fno-strict-aliasing -fwrapv -sSUPPORT_LONGJMP=wasm -Werror=incompatible-pointer-types -include ${CMAKE_SOURCE_DIR}/port/hooks.h)
target_link_options(hwengine PRIVATE ${PORTS} -O3 -sSUPPORT_LONGJMP=wasm -fwasm-exceptions -sSTACK_SIZE=8MB -Wl,--wrap=hwengine_MainLoop
  -sMODULARIZE -sEXPORT_NAME=createHedgewars -sENVIRONMENT=web,worker,node -sALLOW_MEMORY_GROWTH -sINITIAL_MEMORY=128MB
  -sGROWABLE_ARRAYBUFFERS=0 -sFORCE_FILESYSTEM -sINVOKE_RUN=0 -sEXIT_RUNTIME=0 -sMIN_WEBGL_VERSION=2 -sMAX_WEBGL_VERSION=2 -sGL_UNSAFE_OPTS=1
  --profiling-funcs -sASYNCIFY "-sASYNCIFY_ONLY=@${CMAKE_SOURCE_DIR}/port/thinking.txt"
  -sEXPORTED_FUNCTIONS=_main -sEXPORTED_RUNTIME_METHODS=FS,callMain,HEAPU8)
