cmake_minimum_required(VERSION 3.20)
project(MinecraftBase)

set(CMAKE_CXX_STANDARD 17)

# ── Sources ───────────────────────────────────────────────────────────────────
file(GLOB_RECURSE SOURCES
    "src/*.cpp"
    "src/*.h"
)

# ── DLL target ────────────────────────────────────────────────────────────────
add_library(${PROJECT_NAME} SHARED ${SOURCES})

# ── JDK headers (detecta automaticamente via JAVA_HOME ou path padrão) ────────
if(DEFINED ENV{JAVA_HOME})
    set(JDK_INCLUDE "$ENV{JAVA_HOME}/include")
else()
    file(GLOB JDK_CANDIDATES "C:/Program Files/Java/jdk*")
    list(GET JDK_CANDIDATES 0 JDK_ROOT)
    set(JDK_INCLUDE "${JDK_ROOT}/include")
endif()

# ── Include dirs ──────────────────────────────────────────────────────────────
target_include_directories(${PROJECT_NAME} PRIVATE
    src
    deps/minhook/include
    "${JDK_INCLUDE}"
    "${JDK_INCLUDE}/win32"
)

# ── MinHook ───────────────────────────────────────────────────────────────────
add_subdirectory(deps/minhook)
target_link_libraries(${PROJECT_NAME} PRIVATE minhook opengl32 Psapi)

# ── Output name ───────────────────────────────────────────────────────────────
set_target_properties(${PROJECT_NAME} PROPERTIES OUTPUT_NAME "base")
