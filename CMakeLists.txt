cmake_minimum_required(VERSION 3.20)
project(ZoomCangjieTSF LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(ZoomCangjieTSF SHARED
    dll_main.cpp
    tsf_guids.cpp
    text_service.cpp
    candidate_window.cpp
)

target_include_directories(ZoomCangjieTSF PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_compile_definitions(ZoomCangjieTSF PRIVATE
    UNICODE
    _UNICODE
    WIN32_LEAN_AND_MEAN
    NOMINMAX
)

if(MSVC)
    target_compile_options(ZoomCangjieTSF PRIVATE
        /utf-8
        /W4
        /EHsc
    )
    target_link_options(ZoomCangjieTSF PRIVATE
        /MACHINE:X64
    )
endif()

# 注意：TSF 透過 COM / msctf.h + tsf_guids.cpp 運作，Windows SDK 唔需要亦通常冇 msctf.lib
target_link_libraries(ZoomCangjieTSF PRIVATE
    ole32
    uuid
    advapi32
    user32
    gdi32
)

set_target_properties(ZoomCangjieTSF PROPERTIES
    OUTPUT_NAME "ZoomCangjieTSF"
    RUNTIME_OUTPUT_DIRECTORY_RELEASE "${CMAKE_BINARY_DIR}/Release"
)