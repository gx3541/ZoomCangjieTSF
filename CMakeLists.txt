cmake_minimum_required(VERSION 3.20)
project(ZoomCangjieTSF LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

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

file(GLOB SDK_UM_X64_DIRS
    "C:/Program Files (x86)/Windows Kits/10/Lib/*/um/x64"
)
list(SORT SDK_UM_X64_DIRS ORDER DESCENDING)

find_library(MSCTF_LIBRARY
    NAMES msctf
    PATHS ${SDK_UM_X64_DIRS}
    NO_DEFAULT_PATH
)

if(NOT MSCTF_LIBRARY)
    set(MSCTF_LIBRARY "msctf")
endif()

target_link_libraries(ZoomCangjieTSF PRIVATE
    ${MSCTF_LIBRARY}
    advapi32
    ole32
)