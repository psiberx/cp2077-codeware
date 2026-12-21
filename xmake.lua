set_xmakever("2.5.9")

set_project("Codeware")
set_version("1.22.4", {build = "%y%m%d%H%M"})

set_arch("x64")
set_languages("cxx20")
add_cxxflags("/MP /GR- /EHsc /Zi /bigobj")

if is_mode("debug") then
    set_optimize("none")
    set_symbols("debug")
    set_strip("none")
    add_cxxflags("/Od /Ob0 /RTC1")
elseif is_mode("release") then
    set_optimize("fastest")
    set_symbols("debug")
    set_strip("all")
    add_cxxflags("/Ob2 /Gy")
    add_ldflags("/DEBUG:FULL")
    add_ldflags("/INCREMENTAL:NO")
    add_ldflags("/OPT:REF")
    add_ldflags("/OPT:ICF")
elseif is_mode("releasedbg") then
    set_optimize("fastest")
    set_symbols("debug")
    set_strip("all")
    add_cxxflags("/Ob1")
end

if is_mode("debug") then
    set_runtimes("MDd")
else
    set_runtimes("MD")
end

add_requires("hopscotch-map", "spdlog", "tiltedcore")
add_requireconfs("tiltedcore.mimalloc", {version = "2.x", override = true}) -- mimalloc 3.x dropped mi_malloc_size used by TiltedCore

target("Codeware")
    set_default(true)
    set_kind("shared")
    set_filename("Codeware.dll")
    set_pcxxheader("src/pch.hpp")
    add_files("src/**.cpp", "src/**.rc", "lib/**.cpp")
    add_headerfiles("src/**.hpp", "lib/**.hpp")
    add_includedirs("src/", "lib/")
    add_deps("RED4ext.SDK", "clip", "nameof", "semver", "wil", "float16_t", "minhook")
    add_packages("hopscotch-map", "spdlog", "tiltedcore")
    add_syslinks("Version", "User32")
    add_defines("WINVER=0x0601", "WIN32_LEAN_AND_MEAN", "NOMINMAX", "RED4EXT_HEADER_ONLY")
    set_configdir("src")
    add_configfiles("config/Project.hpp.in", {prefixdir = "App"})
    add_configfiles("config/Version.rc.in", {prefixdir = "App"})
    set_configvar("AUTHOR", "psiberx")
    set_configvar("NAME", "Codeware")

-- MinHook is vendored (instead of the xmake package) so that its thread
-- enumeration can be patched; see vendor/minhook/src/hook.c.
target("minhook")
    set_default(false)
    set_kind("static")
    set_group("vendor")
    add_files("vendor/minhook/src/*.c", "vendor/minhook/src/hde/hde64.c")
    add_headerfiles("vendor/minhook/include/MinHook.h")
    add_includedirs("vendor/minhook/include/", { public = true })
    add_includedirs("vendor/minhook/src/", "vendor/minhook/src/hde/")

target("RED4ext.SDK")
    set_default(false)
    set_kind("headeronly")
    set_group("vendor")
    add_headerfiles("vendor/RED4ext.SDK/include/**.hpp")
    add_includedirs("vendor/RED4ext.SDK/include/", { public = true })
    add_defines("RED4EXT_HEADER_ONLY")

target("clip")
    set_default(false)
    set_kind("static")
    set_group("vendor")
    add_files("vendor/clip/clip.cpp", "vendor/clip/clip_win.cpp")
    add_headerfiles("vendor/clip/*.h")
    add_includedirs("vendor/clip/", { public = true })

target("nameof")
    set_default(false)
    set_kind("headeronly")
    set_group("vendor")
    add_headerfiles("vendor/nameof/include/**.hpp")
    add_includedirs("vendor/nameof/include/", { public = true })

target("semver")
    set_default(false)
    set_kind("headeronly")
    set_group("vendor")
    add_headerfiles("vendor/semver/include/**.hpp")
    add_includedirs("vendor/semver/include/", { public = true })

target("wil")
    set_default(false)
    set_kind("headeronly")
    set_group("vendor")
    add_headerfiles("vendor/wil/include/**.h")
    add_includedirs("vendor/wil/include/", { public = true })

target("float16_t")
    set_default(false)
    set_kind("headeronly")
    set_group("vendor")
    add_headerfiles("vendor/float16_t/**.hpp")
    add_includedirs("vendor/float16_t/", { public = true })

add_rules("plugin.vsxmake.autoupdate")
