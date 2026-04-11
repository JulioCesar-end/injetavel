cmake_minimum_required(VERSION 3.20)
project(Injector)

set(CMAKE_CXX_STANDARD 17)

add_executable(${PROJECT_NAME} main.cpp)

# Exige privilégio de administrador (UAC prompt ao abrir)
target_link_options(${PROJECT_NAME} PRIVATE
    "/MANIFESTUAC:level='requireAdministrator' uiAccess='false'"
)

set_target_properties(${PROJECT_NAME} PROPERTIES OUTPUT_NAME "injector")
