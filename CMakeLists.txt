cmake_minimum_required(VERSION 3.20)
project(btdd_port C)
if(WIN32)
    enable_language(RC) # program icon, version info, and manifest (res/win/)
endif()

# Single source of truth for app version (launcher, PE VERSIONINFO, installer)
file(STRINGS "${CMAKE_SOURCE_DIR}/VERSION" BTDD_APP_VERSION LIMIT_COUNT 1)
set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${CMAKE_SOURCE_DIR}/VERSION")
string(REGEX MATCH "^([0-9]+)\\.([0-9]+)\\.([0-9]+)" _btdd_ver_match "${BTDD_APP_VERSION}")
if(_btdd_ver_match)
    set(BTDD_VER_MAJOR "${CMAKE_MATCH_1}")
    set(BTDD_VER_MINOR "${CMAKE_MATCH_2}")
    set(BTDD_VER_PATCH "${CMAKE_MATCH_3}")
else()
    set(BTDD_VER_MAJOR 0)
    set(BTDD_VER_MINOR 0)
    set(BTDD_VER_PATCH 0)
endif()

# Embed icon, VS_VERSION_INFO, and asInvoker/UTF-8 manifest + standard Windows PE hardening flags.
# On MSVC, CMake natively merges app.manifest via mt.exe. On Windows Clang (lld-link), embedding
# RT_MANIFEST (1 24) via RC and passing -Wl,/MANIFEST:NO in LINK_LIBRARIES (after CMake's default
# /MANIFEST:EMBED) avoids lld-link 20's malformed /MANIFESTINPUT merge bug on GitHub windows-latest.
function(btdd_win_metadata target file_desc internal_name orig_name)
    if(WIN32)
        set(BTDD_WIN_ICON "${CMAKE_SOURCE_DIR}/res/win/pondtopavement.ico")
        set(BTDD_WIN_MANIFEST "${CMAKE_SOURCE_DIR}/res/win/app.manifest")
        set(BTDD_WIN_FILE_DESC "${file_desc}")
        set(BTDD_WIN_INTERNAL_NAME "${internal_name}")
        set(BTDD_WIN_ORIG_NAME "${orig_name}")
        if(CMAKE_C_COMPILER_ID MATCHES "Clang")
            set(BTDD_WIN_RC_MANIFEST "1 24 \"${BTDD_WIN_MANIFEST}\"")
        else()
            set(BTDD_WIN_RC_MANIFEST "")
        endif()
        set(_rc "${CMAKE_CURRENT_BINARY_DIR}/${target}_meta.rc")
        configure_file("${CMAKE_SOURCE_DIR}/res/win/version.rc.in" "${_rc}" @ONLY)
        if(MSVC)
            target_sources(${target} PRIVATE "${_rc}" "${BTDD_WIN_MANIFEST}")
            target_link_options(${target} PRIVATE /DYNAMICBASE /HIGHENTROPYVA /NXCOMPAT /BREPRO)
        elseif(CMAKE_C_COMPILER_ID MATCHES "Clang")
            target_sources(${target} PRIVATE "${_rc}")
            target_link_options(${target} PRIVATE -Wl,/DYNAMICBASE -Wl,/HIGHENTROPYVA -Wl,/NXCOMPAT)
            target_link_libraries(${target} PRIVATE -Wl,/MANIFEST:NO)
        else()
            target_sources(${target} PRIVATE "${_rc}")
        endif()
    endif()
endfunction()

# Embed UTF-8 activeCodePage manifest on Windows CLI & test executables for non-ASCII path parity
function(btdd_win_utf8_manifest target)
    if(WIN32)
        set(BTDD_WIN_MANIFEST "${CMAKE_SOURCE_DIR}/res/win/app.manifest")
        if(MSVC)
            target_sources(${target} PRIVATE "${BTDD_WIN_MANIFEST}")
        elseif(CMAKE_C_COMPILER_ID MATCHES "Clang")
            set(_mrc "${CMAKE_CURRENT_BINARY_DIR}/${target}_manifest.rc")
            configure_file("${CMAKE_SOURCE_DIR}/res/win/manifest.rc.in" "${_mrc}" @ONLY)
            target_sources(${target} PRIVATE "${_mrc}")
            target_link_libraries(${target} PRIVATE -Wl,/MANIFEST:NO)
        endif()
    endif()
endfunction()

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

option(BTDD_SDL "Fetch SDL3 and define the btdd_sdl_probe target (M2 groundwork)" ON)
option(BTDD_WERROR "Warnings in our code are errors (CI)" OFF)

# Warnings for every target of ours (not for fetched libraries)
function(btdd_warnings target)
    if(MSVC)
        target_compile_options(${target} PRIVATE /W4)
        target_compile_definitions(${target} PRIVATE _CRT_SECURE_NO_WARNINGS)
    else()
        target_compile_options(${target} PRIVATE -Wall -Wextra)
    endif()
    if(BTDD_WERROR)
        target_compile_options(${target} PRIVATE $<IF:$<C_COMPILER_ID:MSVC>,/WX,-Werror>)
    endif()
    if(WIN32 AND CMAKE_C_COMPILER_ID MATCHES "Clang|GNU")
        target_compile_definitions(${target} PRIVATE _CRT_SECURE_NO_WARNINGS)
    endif()
endfunction()

# Reference interpreter and hardware layer (no platform code)
add_library(btdd_core STATIC
    src/rom/rom.c
    src/rom/sha1.c
    src/rom/sha256.c
    src/runtime/cpu.c
    src/runtime/fm2.c
    src/nes/ppu.c
    src/nes/ppu_new.c
    src/nes/apu.c
    src/nes/nes.c
    src/nes/state.c
)
target_include_directories(btdd_core PUBLIC src)
if(NOT WIN32 OR NOT MSVC)
    find_library(BTDD_LIBM m)
    if(BTDD_LIBM)
        target_link_libraries(btdd_core PUBLIC ${BTDD_LIBM})
    endif()
endif()
btdd_warnings(btdd_core)

# M15: standalone native C game engine (8 PRG banks, zero ROM data; graphics/music/tables read from ROM at runtime)
add_library(btdd_game STATIC
    src/game/m15_runtime.c
    src/game/m15_exact.c
    src/game/m15_dispatch.c
    src/game/bank0.c
    src/game/bank1.c
    src/game/bank2.c
    src/game/bank3.c
    src/game/bank4.c
    src/game/bank5.c
    src/game/bank6.c
    src/game/bank7.c
)
target_link_libraries(btdd_game PUBLIC btdd_core)
btdd_warnings(btdd_game)

add_executable(m15_test tests/m15/m15_test.c)
target_link_libraries(m15_test PRIVATE btdd_game)
btdd_warnings(m15_test)
btdd_win_utf8_manifest(m15_test)
add_executable(m15_lockstep tests/m15/lockstep.c)
target_link_libraries(m15_lockstep PRIVATE btdd_game)
btdd_warnings(m15_lockstep)
btdd_win_utf8_manifest(m15_lockstep)
add_executable(m15_contracts tests/m15/contracts.c)
target_link_libraries(m15_contracts PRIVATE btdd_game)
btdd_warnings(m15_contracts)
btdd_win_utf8_manifest(m15_contracts)

# Launcher Check & Upgrade unit test (no SDL, no ROM: SHA-256, host allowlist, JSON release parser, Zip-Slip guard)
add_executable(update_test tests/update/update_test.c src/launcher/update.c src/launcher/unzip.c src/platform/http_get.c)
target_include_directories(update_test PRIVATE src src/launcher)
target_compile_definitions(update_test PRIVATE BTDD_UPDATE_NO_SDL)
target_link_libraries(update_test PRIVATE btdd_core)
if(WIN32)
    target_link_libraries(update_test PRIVATE winhttp)
endif()
btdd_warnings(update_test)
btdd_win_utf8_manifest(update_test)
if(CMAKE_C_COMPILER_ID STREQUAL "GNU")
    target_compile_options(update_test PRIVATE -Wno-format-truncation)
endif()

# Display layer without SDL: picture from the PPU, palette, PNG, M10 HD packs (M2/M10)
add_library(btdd_screen STATIC
    src/platform/screen.c
    src/platform/lagspr.c
    src/platform/png.c
    src/platform/rewind.c
    src/platform/wide.c
    src/platform/jukebox.c
    src/platform/hdpack.c
)
target_link_libraries(btdd_screen PUBLIC btdd_core)
btdd_warnings(btdd_screen)

# M12 sound test: every song through the game's own driver in a sandboxed machine
add_executable(jukebox_test tests/jukebox/jukebox_test.c)
target_link_libraries(jukebox_test PRIVATE btdd_screen)
btdd_warnings(jukebox_test)
btdd_win_utf8_manifest(jukebox_test)
add_executable(mods_test tests/mods/mods_test.c)
target_link_libraries(mods_test PRIVATE btdd_screen btdd_mods)
btdd_warnings(mods_test)
btdd_win_utf8_manifest(mods_test)

# M13 netplay core (no SDL, no sockets) and its two-peer test over a simulated link
add_library(btdd_net STATIC src/net/netplay.c src/net/joincode.c)
target_link_libraries(btdd_net PUBLIC btdd_core)
btdd_warnings(btdd_net)
# join-code path on one PC: two real UDP sockets on 127.0.0.1 (src/platform/udp.c is plain sockets, no SDL)
add_executable(joincode_test tests/net/joincode_test.c src/platform/udp.c)
target_include_directories(joincode_test PRIVATE src/platform)
target_link_libraries(joincode_test PRIVATE btdd_net)
if(WIN32)
    target_link_libraries(joincode_test PRIVATE ws2_32)
endif()
btdd_warnings(joincode_test)
btdd_win_utf8_manifest(joincode_test)
# a failed or abandoned join must not lock the host: retry with the same code (src/platform/nethost.h)
add_executable(rejoin_test tests/net/rejoin_test.c src/platform/udp.c)
target_include_directories(rejoin_test PRIVATE src/platform)
target_link_libraries(rejoin_test PRIVATE btdd_net)
if(WIN32)
    target_link_libraries(rejoin_test PRIVATE ws2_32)
endif()
btdd_warnings(rejoin_test)
btdd_win_utf8_manifest(rejoin_test)
add_executable(nettest tools/nettest/nettest_main.c)
target_link_libraries(nettest PRIVATE btdd_net btdd_game btdd_mods)
btdd_warnings(nettest)
btdd_win_utf8_manifest(nettest)

add_executable(rewind_test tests/state/rewind_test.c)
target_link_libraries(rewind_test PRIVATE btdd_screen)
btdd_warnings(rewind_test)
btdd_win_utf8_manifest(rewind_test)

add_executable(hdpack_test tests/hdpack/hdpack_test.c)
target_link_libraries(hdpack_test PRIVATE btdd_screen)
btdd_warnings(hdpack_test)
btdd_win_utf8_manifest(hdpack_test)

add_executable(btdd_shot tools/shot/shot_main.c)
target_link_libraries(btdd_shot PRIVATE btdd_screen btdd_mods)
btdd_warnings(btdd_shot)
btdd_win_utf8_manifest(btdd_shot)

add_executable(btdd src/main.c)
target_link_libraries(btdd PRIVATE btdd_core)
btdd_warnings(btdd)
btdd_win_utf8_manifest(btdd)

# Coverage recorder, snapshots, warp/god mode, explorer (tools only; not part of the game exe)
# M7 mods (our own code hooked at ROM routine addresses; src/mods/mods.h)
add_library(btdd_mods STATIC
    src/mods/mods.c
    src/mods/mod_lives.c
    src/mods/mod_nolimit.c
    src/mods/mod_lagfix.c
    src/mods/mod_softlockfix.c
    src/mods/mod_wide.c
    src/mods/mod_wideplay.c
    src/mods/mod_cheats.c
)
target_link_libraries(btdd_mods PUBLIC btdd_core)
btdd_warnings(btdd_mods)

add_library(btdd_cov STATIC
    src/cov/coverage.c
    src/cov/snapshot.c
    src/cov/tracker.c
    src/cov/play.c
)
target_link_libraries(btdd_cov PUBLIC btdd_core)
btdd_warnings(btdd_cov)

add_executable(btdd_explore src/explore_main.c)
target_link_libraries(btdd_explore PRIVATE btdd_core btdd_cov)
btdd_warnings(btdd_explore)
btdd_win_utf8_manifest(btdd_explore)

add_executable(btdd_static src/static_main.c)
target_link_libraries(btdd_static PRIVATE btdd_core btdd_cov)
btdd_warnings(btdd_static)
btdd_win_utf8_manifest(btdd_static)

add_executable(btdd_headless src/headless_main.c)
target_link_libraries(btdd_headless PRIVATE btdd_core btdd_cov btdd_mods)
btdd_warnings(btdd_headless)
btdd_win_utf8_manifest(btdd_headless)

add_executable(btdd_apu_check tools/apu_check/apu_check_main.c)
target_link_libraries(btdd_apu_check PRIVATE btdd_core)
btdd_warnings(btdd_apu_check)
btdd_win_utf8_manifest(btdd_apu_check)

add_executable(apu_synth_test tests/apu/apu_synth_test.c)
target_link_libraries(apu_synth_test PRIVATE btdd_core)
btdd_warnings(apu_synth_test)
btdd_win_utf8_manifest(apu_synth_test)

add_executable(audio_dsp_test tests/platform/audio_dsp_test.c src/platform/audio_dsp.c)
target_include_directories(audio_dsp_test PRIVATE src)
if(BTDD_LIBM)
    target_link_libraries(audio_dsp_test PRIVATE ${BTDD_LIBM})
endif()
btdd_warnings(audio_dsp_test)
btdd_win_utf8_manifest(audio_dsp_test)

add_executable(pace_test tests/platform/pace_test.c src/platform/pace.c)
target_include_directories(pace_test PRIVATE src)
btdd_warnings(pace_test)
btdd_win_utf8_manifest(pace_test)

add_executable(nestest_check tests/cpu/nestest.c)
target_link_libraries(nestest_check PRIVATE btdd_core)
btdd_warnings(nestest_check)
btdd_win_utf8_manifest(nestest_check)

add_executable(cpu_call_test tests/cpu/call_test.c)
target_link_libraries(cpu_call_test PRIVATE btdd_core)
btdd_warnings(cpu_call_test)
btdd_win_utf8_manifest(cpu_call_test)

# M5: the generator in C (same output as recomp/gen.py), the step the shipped exe runs at first start.
add_executable(btdd_gen recomp/gen.c)
target_link_libraries(btdd_gen PRIVATE btdd_core)
btdd_warnings(btdd_gen)
btdd_win_utf8_manifest(btdd_gen)

# Sources of the headless runner without src/runtime/cpu.c: recomp/native_cpu.c compiles cpu.c into itself
# with cpu_run renamed and provides a cpu_run with native dispatch.
# The list is collected from btdd_headless and the libraries it links (recursively), so merged trees need no
# edit here. Must come after those targets are defined.
function(btdd_collect_sources target out)
    get_target_property(_src ${target} SOURCES)
    get_target_property(_dir ${target} SOURCE_DIR)
    set(_all)
    foreach(f IN LISTS _src)
        if(IS_ABSOLUTE "${f}")
            list(APPEND _all "${f}")
        else()
            list(APPEND _all "${_dir}/${f}")
        endif()
    endforeach()
    get_target_property(_libs ${target} LINK_LIBRARIES)
    foreach(l IN LISTS _libs)
        if(TARGET ${l})
            get_target_property(_type ${l} TYPE)
            if(_type STREQUAL "STATIC_LIBRARY" OR _type STREQUAL "OBJECT_LIBRARY")
                btdd_collect_sources(${l} _sub)
                list(APPEND _all ${_sub})
            endif()
        endif()
    endforeach()
    list(REMOVE_DUPLICATES _all)
    list(FILTER _all EXCLUDE REGEX "\\.(rc|manifest)$")
    set(${out} ${_all} PARENT_SCOPE)
endfunction()
btdd_collect_sources(btdd_headless BTDD_NATIVE_CORE)
list(FILTER BTDD_NATIVE_CORE EXCLUDE REGEX "/src/runtime/cpu\\.c$")
list(APPEND BTDD_NATIVE_CORE recomp/native_cpu.c)
# Trees whose Cpu has insn_hook/tick_hook (coverage + APU merged): generated code must call them (native_rt.h).
file(READ src/runtime/cpu.h BTDD_CPU_H)
set(BTDD_CPU_HOOK_DEFS)
if(BTDD_CPU_H MATCHES "tick_hook" AND BTDD_CPU_H MATCHES "insn_hook")
    set(BTDD_CPU_HOOK_DEFS BTDD_CPU_HOOKS)
endif()

# M5 test exe with the generated code linked in (ROM-derived, kept outside the repo, e.g.
# -DBTDD_NATIVE_GEN=C:/.../Gamefiles/Movies/m5/generated).
set(BTDD_NATIVE_GEN "" CACHE PATH "Folder with recomp/gen.py output; adds the btdd_native target")
if(BTDD_NATIVE_GEN)
    file(GLOB BTDD_NATIVE_SOURCES "${BTDD_NATIVE_GEN}/native_*.c")
    add_executable(btdd_native ${BTDD_NATIVE_CORE} ${BTDD_NATIVE_SOURCES})
    btdd_win_utf8_manifest(btdd_native)
    target_include_directories(btdd_native PRIVATE src recomp)
    if(BTDD_LIBM)
        target_link_libraries(btdd_native PRIVATE ${BTDD_LIBM})
    endif()
    target_compile_definitions(btdd_native PRIVATE BTDD_NATIVE_STATIC ${BTDD_CPU_HOOK_DEFS})
    if(MSVC)
        target_compile_definitions(btdd_native PRIVATE _CRT_SECURE_NO_WARNINGS)
    endif()
endif()

# M5 load-time recompiler: btdd_jit generates C from the player's ROM at first start, compiles it to a DLL in
# %LOCALAPPDATA%\btdd\cache and loads it. With BTDD_LIBTCC=ON the compiler is libtcc, used as a separate,
# dynamically linked DLL (LGPL) from BTDD_TINYCC_DIR (default ../tools/tinycc: libtcc.h, libtcc.dll, its import
# library, and tcc's include/ + lib/). Without it the compiler command comes from the BTDD_CC environment
# variable (development only).
option(BTDD_LIBTCC "Compile generated code with libtcc (M5)" OFF)
option(BTDD_RELEASE_PATHS "Omit local source/toolchain paths from release binaries" OFF)
set(BTDD_TINYCC_DIR "${CMAKE_SOURCE_DIR}/../tools/tinycc" CACHE PATH "TinyCC folder (libtcc.h, libtcc.dll)")
add_executable(btdd_jit ${BTDD_NATIVE_CORE} recomp/native_jit.c recomp/gen.c)
btdd_warnings(btdd_jit)
btdd_win_utf8_manifest(btdd_jit)
target_include_directories(btdd_jit PRIVATE src recomp)
if(BTDD_LIBM)
    target_link_libraries(btdd_jit PRIVATE ${BTDD_LIBM})
endif()
if(CMAKE_DL_LIBS)
    target_link_libraries(btdd_jit PRIVATE ${CMAKE_DL_LIBS})
endif()
target_compile_definitions(btdd_jit PRIVATE ${BTDD_CPU_HOOK_DEFS} BTDD_GEN_NO_MAIN)
if(NOT BTDD_RELEASE_PATHS)
    target_compile_definitions(btdd_jit PRIVATE "BTDD_SOURCE_DIR=\"${CMAKE_SOURCE_DIR}\"")
endif()
if(MSVC)
    target_compile_definitions(btdd_jit PRIVATE _CRT_SECURE_NO_WARNINGS)
endif()
if(BTDD_LIBTCC)
    find_path(LIBTCC_INCLUDE libtcc.h PATHS "${BTDD_TINYCC_DIR}" "${BTDD_TINYCC_DIR}/libtcc" NO_DEFAULT_PATH)
    find_library(LIBTCC_LIB NAMES libtcc tcc PATHS "${BTDD_TINYCC_DIR}" "${BTDD_TINYCC_DIR}/libtcc" NO_DEFAULT_PATH)
    if(NOT LIBTCC_INCLUDE OR NOT LIBTCC_LIB)
        message(FATAL_ERROR "BTDD_LIBTCC: libtcc.h / libtcc import library not found under ${BTDD_TINYCC_DIR}")
    endif()
    target_include_directories(btdd_jit PRIVATE "${LIBTCC_INCLUDE}")
    target_link_libraries(btdd_jit PRIVATE "${LIBTCC_LIB}")
    target_compile_definitions(btdd_jit PRIVATE BTDD_LIBTCC)
    if(NOT BTDD_RELEASE_PATHS)
        target_compile_definitions(btdd_jit PRIVATE "BTDD_TCC_LIB_DIR=\"${BTDD_TINYCC_DIR}\"")
    endif()
    # btdd_apu_check with native code compiled by libtcc (checks the APU tick under native dispatch)
    btdd_collect_sources(btdd_apu_check BTDD_APU_JIT_SOURCES)
    list(FILTER BTDD_APU_JIT_SOURCES EXCLUDE REGEX "/src/runtime/cpu\\.c$")
    add_executable(btdd_apu_check_jit ${BTDD_APU_JIT_SOURCES} recomp/native_cpu.c recomp/native_jit.c recomp/gen.c)
    btdd_win_utf8_manifest(btdd_apu_check_jit)
    target_include_directories(btdd_apu_check_jit PRIVATE src recomp "${LIBTCC_INCLUDE}")
    target_link_libraries(btdd_apu_check_jit PRIVATE "${LIBTCC_LIB}")
    if(BTDD_LIBM)
        target_link_libraries(btdd_apu_check_jit PRIVATE ${BTDD_LIBM})
    endif()
    if(CMAKE_DL_LIBS)
        target_link_libraries(btdd_apu_check_jit PRIVATE ${CMAKE_DL_LIBS})
    endif()
    target_compile_definitions(btdd_apu_check_jit PRIVATE BTDD_GEN_NO_MAIN ${BTDD_CPU_HOOK_DEFS} BTDD_LIBTCC)
    if(NOT BTDD_RELEASE_PATHS)
        target_compile_definitions(btdd_apu_check_jit PRIVATE "BTDD_SOURCE_DIR=\"${CMAKE_SOURCE_DIR}\""
            "BTDD_TCC_LIB_DIR=\"${BTDD_TINYCC_DIR}\"")
    endif()
    if(MSVC)
        target_compile_definitions(btdd_apu_check_jit PRIVATE _CRT_SECURE_NO_WARNINGS)
    endif()
    # libtcc stays a separate DLL (LGPL): put it next to the exe so the loader finds it
    if(EXISTS "${BTDD_TINYCC_DIR}/libtcc.dll")
        add_custom_command(TARGET btdd_jit POST_BUILD COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "${BTDD_TINYCC_DIR}/libtcc.dll" "$<TARGET_FILE_DIR:btdd_jit>")
    endif()
endif()

if(BTDD_SDL)
    include(FetchContent)
    set(SDL_SHARED OFF CACHE BOOL "" FORCE)
    set(SDL_STATIC ON CACHE BOOL "" FORCE)
    set(SDL_TEST_LIBRARY OFF CACHE BOOL "" FORCE)
    set(SDL_EXAMPLES OFF CACHE BOOL "" FORCE)
    FetchContent_Declare(SDL3
        GIT_REPOSITORY https://github.com/libsdl-org/SDL.git
        GIT_TAG        release-3.4.20  # f00dc919ca35b9756316e86c4777392de442f9b2
        GIT_SHALLOW    TRUE
        EXCLUDE_FROM_ALL
    )
    FetchContent_MakeAvailable(SDL3)

    add_executable(update_flow_test EXCLUDE_FROM_ALL tests/update/update_flow_test.c
        src/launcher/update.c src/launcher/unzip.c)
    target_link_libraries(update_flow_test PRIVATE btdd_core SDL3::SDL3-static)
    btdd_warnings(update_flow_test)
    btdd_win_utf8_manifest(update_flow_test)

    # Only target that links SDL for now; not part of the default build ("cmake --build ... --target btdd_sdl_probe").
    add_executable(btdd_sdl_probe EXCLUDE_FROM_ALL src/platform/sdl_probe.c)
    target_link_libraries(btdd_sdl_probe PRIVATE SDL3::SDL3-static)
    btdd_warnings(btdd_sdl_probe)
    btdd_win_utf8_manifest(btdd_sdl_probe)

    # M13: UPnP port mapping for hosting online games (miniupnpc, BSD licence)
    set(UPNPC_BUILD_STATIC ON CACHE BOOL "" FORCE)
    set(UPNPC_BUILD_SHARED OFF CACHE BOOL "" FORCE)
    set(UPNPC_BUILD_TESTS OFF CACHE BOOL "" FORCE)
    set(UPNPC_BUILD_SAMPLE OFF CACHE BOOL "" FORCE)
    FetchContent_Declare(miniupnpc
        GIT_REPOSITORY https://github.com/miniupnp/miniupnp.git
        GIT_TAG        miniupnpc_2_3_3
        GIT_SHALLOW    TRUE
        SOURCE_SUBDIR  miniupnpc
        EXCLUDE_FROM_ALL
    )
    FetchContent_MakeAvailable(miniupnpc)

    # M13: read-only network check (UPnP discovery + public IP, one STUN query; changes nothing on the router)
    add_executable(btdd_netcheck tools/netcheck/netcheck_main.c src/platform/udp.c src/platform/upnp.c)
    target_include_directories(btdd_netcheck PRIVATE src)
    target_link_libraries(btdd_netcheck PRIVATE btdd_net libminiupnpc-static)
    target_compile_definitions(btdd_netcheck PRIVATE MINIUPNP_STATICLIB)
    if(WIN32)
        target_link_libraries(btdd_netcheck PRIVATE ws2_32 iphlpapi)
    endif()
    btdd_warnings(btdd_netcheck)
    btdd_win_utf8_manifest(btdd_netcheck)

    # Exercise the actual discovery scheduler against fake router and DNS services.
    add_executable(discovery_test tests/net/discovery_test.c src/platform/discovery.c src/platform/upnp.c)
    target_include_directories(discovery_test PRIVATE src "$<TARGET_PROPERTY:libminiupnpc-static,INTERFACE_INCLUDE_DIRECTORIES>")
    target_link_libraries(discovery_test PRIVATE SDL3::SDL3-static)
    target_compile_definitions(discovery_test PRIVATE MINIUPNP_STATICLIB)
    if(WIN32)
        target_link_libraries(discovery_test PRIVATE ws2_32)
    endif()
    btdd_warnings(discovery_test)
    btdd_win_utf8_manifest(discovery_test)

    # M2: the game in a window
    add_executable(btdd_play WIN32 src/platform/play_main.c src/platform/console.c src/platform/config.c src/platform/video.c src/platform/pixfont.c src/platform/gpu.c
                             src/platform/menu.c src/platform/audio_dsp.c src/platform/pace.c src/platform/udp.c src/platform/upnp.c src/platform/discovery.c src/launcher/unzip.c src/launcher/stb_impl.c)
    target_include_directories(btdd_play PRIVATE third_party/stb)
    target_link_libraries(btdd_play PRIVATE libminiupnpc-static)
    target_compile_definitions(btdd_play PRIVATE MINIUPNP_STATICLIB)
    target_link_libraries(btdd_play PRIVATE btdd_net)
    if(WIN32)
        target_link_libraries(btdd_play PRIVATE ws2_32 iphlpapi)
    endif()
    # M10 prototype: offscreen renders of the GPU shader presets (PNG files for comparing display options)
    add_executable(btdd_gfxshot tools/gfxshot/gfxshot_main.c src/platform/gpu.c)
    target_link_libraries(btdd_gfxshot PRIVATE btdd_screen SDL3::SDL3-static)
    btdd_warnings(btdd_gfxshot)
    btdd_win_utf8_manifest(btdd_gfxshot)
    target_link_libraries(btdd_play PRIVATE btdd_screen btdd_game SDL3::SDL3-static)
    target_compile_definitions(btdd_play PRIVATE BTDD_HAVE_M15)
    set(_btdd_asset_dir "$<IF:$<BOOL:${CMAKE_CONFIGURATION_TYPES}>,${CMAKE_CURRENT_BINARY_DIR}/$<CONFIG>,${CMAKE_CURRENT_BINARY_DIR}>")
    add_custom_target(btdd_runtime_assets
        COMMAND ${CMAKE_COMMAND} -E make_directory "${_btdd_asset_dir}/fonts"
        COMMAND ${CMAKE_COMMAND} -E make_directory "${_btdd_asset_dir}/art"
        COMMAND ${CMAKE_COMMAND} -E copy_directory "${CMAKE_SOURCE_DIR}/res/fonts" "${_btdd_asset_dir}/fonts"
        COMMAND ${CMAKE_COMMAND} -E copy_directory "${CMAKE_SOURCE_DIR}/res/art" "${_btdd_asset_dir}/art"
        COMMENT "Staging runtime fonts and art assets")

    btdd_win_metadata(btdd_play "Pond to Pavement Game Engine" "btdd_play" "btdd_play.exe")
    add_dependencies(btdd_play btdd_runtime_assets)
    btdd_warnings(btdd_play)
    if(CMAKE_C_COMPILER_ID STREQUAL "GNU")
        target_compile_options(btdd_play PRIVATE -Wno-format-truncation)
    endif()
    # mods (M7) in the settings menu when this tree has them
    if(TARGET btdd_mods)
        target_link_libraries(btdd_play PRIVATE btdd_mods)
        target_compile_definitions(btdd_play PRIVATE BTDD_HAVE_MODS)
    endif()

    # Third-party single-header stb_truetype isolated into its own target so our launcher logs stay 100% D9025-free
    add_library(btdd_stb STATIC src/launcher/stb_impl.c)
    target_include_directories(btdd_stb PRIVATE third_party/stb)
    if(MSVC)
        target_compile_options(btdd_stb PRIVATE /w)
        target_compile_definitions(btdd_stb PRIVATE _CRT_SECURE_NO_WARNINGS)
    else()
        target_compile_options(btdd_stb PRIVATE -w)
    endif()

    # M11: the Pond to Pavement launcher (docs/LAUNCHER.md, docs/LAUNCHER_STYLE.md). Shares btdd.cfg with btdd_play
    # through src/platform/config.c; fonts (SIL OFL) are copied next to the exe.
    add_executable(btdd_launcher WIN32
        src/launcher/launcher_main.c src/launcher/app.c src/launcher/screens.c src/launcher/theme.c
        src/launcher/kit.c src/launcher/unzip.c src/launcher/romcheck.c src/launcher/romscan.c src/launcher/update.c src/platform/http_get.c
        src/platform/config.c src/platform/pace.c src/platform/video.c src/platform/pixfont.c src/platform/gpu.c src/platform/menu.c src/platform/console.c)
    if(CMAKE_SYSTEM_NAME STREQUAL "Linux")
        target_sources(btdd_launcher PRIVATE src/launcher/update_linux.c)
    elseif(WIN32)
        target_sources(btdd_launcher PRIVATE src/launcher/update_win.c)
    endif()
    set_target_properties(btdd_launcher PROPERTIES OUTPUT_NAME PondToPavement)
    btdd_win_metadata(btdd_launcher "Pond to Pavement Launcher" "PondToPavement" "PondToPavement.exe")
    target_include_directories(btdd_launcher PRIVATE src src/launcher third_party/stb)
    target_compile_definitions(btdd_launcher PRIVATE LAUNCHER_VERSION="${BTDD_APP_VERSION}" BTDD_HAVE_M15)
    if(WIN32)
        target_link_libraries(btdd_launcher PRIVATE winhttp)
    endif()
    target_link_libraries(btdd_launcher PRIVATE btdd_stb btdd_screen btdd_game btdd_mods btdd_net SDL3::SDL3-static)
    execute_process(COMMAND git rev-parse --short HEAD WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
                    OUTPUT_VARIABLE BTDD_GIT_HASH OUTPUT_STRIP_TRAILING_WHITESPACE ERROR_QUIET)
    if(NOT BTDD_RELEASE_PATHS)
        target_compile_definitions(btdd_launcher PRIVATE "BTDD_SOURCE_DIR=\"${CMAKE_SOURCE_DIR}\"")
    endif()
    if(BTDD_GIT_HASH)
        target_compile_definitions(btdd_launcher PRIVATE "BTDD_GIT_HASH=\"${BTDD_GIT_HASH}\"")
    endif()
    btdd_warnings(btdd_launcher)
    if(CMAKE_C_COMPILER_ID STREQUAL "GNU")
        # display strings and paths are cut to their boxes on purpose (snprintf into fixed buffers)
        target_compile_options(btdd_launcher PRIVATE -Wno-format-truncation)
    endif()
    add_dependencies(btdd_launcher btdd_runtime_assets)
endif()
