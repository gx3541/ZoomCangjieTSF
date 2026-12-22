cmake_minimum_required(VERSION 3.20)
project(ZoomCangjieTSF LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(MSCTF_LIB "msctf" CACHE FILEPATH "Path to msctf.lib")

add_library(ZoomCangjieTSF SHARED
    dll_main.cpp
    text_service.cpp
    candidate_window.cpp
    ZoomCangjieTSF.def
)

target_compile_definitions(ZoomCangjieTSF PRIVATE
    UNICODE
    _UNICODE
    WIN32_LEAN_AND_MEAN
    NOMINMAX
)

target_link_libraries(ZoomCangjieTSF PRIVATE
    "${MSCTF_LIB}"
    advapi32
    ole32
)