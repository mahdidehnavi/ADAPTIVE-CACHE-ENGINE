cmake_minimum_required(VERSION 3.10)

project(ADAPTIVE-CACHE-ENGINE LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS
    "src/*.cpp"
)

add_executable(a ${SOURCES})

target_include_directories(a PRIVATE
    ${PROJECT_SOURCE_DIR}/include
)

if(WIN32)
    target_link_libraries(a PRIVATE ws2_32)
endif()
enable_testing()
add_subdirectory(tests)