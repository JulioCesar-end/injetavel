cmake_minimum_required(VERSION 3.20)
project(MultiClientInjector)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# ── Injector executable ───────────────────────────────────────────────────────
file(GLOB_RECURSE INJECTOR_SOURCES
    "src/*.cpp"
    "src/*.h"
)

add_executable(Injector ${INJECTOR_SOURCES})

target_link_options(Injector PRIVATE
    "/MANIFESTUAC:level='requireAdministrator' uiAccess='false'"
)

target_link_libraries(Injector PRIVATE Psapi)

set_target_properties(Injector PROPERTIES OUTPUT_NAME "injector")

# ── Client DLL ────────────────────────────────────────────────────────────────
file(GLOB_RECURSE DLL_SOURCES
    "dll/*.cpp"
    "dll/*.h"
)

add_library(ClientDLL SHARED ${DLL_SOURCES})

target_include_directories(ClientDLL PRIVATE
    dll
    deps/minhook/include
)

add_subdirectory(deps/minhook)

target_link_libraries(ClientDLL PRIVATE
    minhook
    opengl32
    Psapi
)

set_target_properties(ClientDLL PROPERTIES OUTPUT_NAME "client")
