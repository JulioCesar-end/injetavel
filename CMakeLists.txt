cmake_minimum_required(VERSION 3.20)
project(MultiClientInjector)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# ── Injector executable (console) ────────────────────────────────────────────
file(GLOB_RECURSE INJECTOR_SOURCES
    "src/*.cpp"
    "src/*.h"
)

# Remove standalone_main.cpp from console version
list(REMOVE_ITEM INJECTOR_SOURCES "${CMAKE_CURRENT_SOURCE_DIR}/src/standalone_main.cpp")

add_executable(Injector ${INJECTOR_SOURCES})

target_link_options(Injector PRIVATE
    "/MANIFESTUAC:level='requireAdministrator' uiAccess='false'"
)

target_link_libraries(Injector PRIVATE Psapi)

set_target_properties(Injector PROPERTIES OUTPUT_NAME "injector")

# ── Standalone Auto-Injector (Windows app) ───────────────────────────────────
file(GLOB_RECURSE STANDALONE_SOURCES
    "src/detector/*.cpp"
    "src/detector/*.h"
    "src/injector/*.cpp"
    "src/injector/*.h"
    "src/utils/*.cpp"
    "src/utils/*.h"
    "src/standalone_main.cpp"
)

add_executable(AutoInjector WIN32 ${STANDALONE_SOURCES})

target_link_options(AutoInjector PRIVATE
    "/MANIFESTUAC:level='requireAdministrator' uiAccess='false'"
)

target_link_libraries(AutoInjector PRIVATE Psapi)

set_target_properties(AutoInjector PROPERTIES OUTPUT_NAME "auto_injector")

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
