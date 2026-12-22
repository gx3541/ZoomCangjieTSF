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

find_library(MSCTF_LIBRARY NAMES msctf)
if(NOT MSCTF_LIBRARY AND DEFINED ENV{WindowsSdkDir} AND DEFINED ENV{WindowsSDKVersion})
    string(REPLACE "\\" "/" _sdk_dir "$ENV{WindowsSdkDir}")
    string(REPLACE "\\" "/" _sdk_ver "$ENV{WindowsSDKVersion}")
    string(REGEX REPLACE "/+$" "" _sdk_dir "${_sdk_dir}")
    string(REGEX REPLACE "/+$" "" _sdk_ver "${_sdk_ver}")
    set(_msctf_candidate "${_sdk_dir}/Lib/${_sdk_ver}/um/x64/msctf.lib")
    if(EXISTS "${_msctf_candidate}")
        set(MSCTF_LIBRARY "${_msctf_candidate}" CACHE FILEPATH "Path to msctf.lib" FORCE)
    endif()
endif()

if(NOT MSCTF_LIBRARY)
    file(GLOB _msctf_glob "C:/Program Files (x86)/Windows Kits/10/Lib/*/um/x64/msctf.lib")
    if(_msctf_glob)
        list(SORT _msctf_glob ORDER DESCENDING)
        list(GET _msctf_glob 0 _msctf_latest)
        set(MSCTF_LIBRARY "${_msctf_latest}" CACHE FILEPATH "Path to msctf.lib" FORCE)
    endif()
endif()

if(MSCTF_LIBRARY)
    message(STATUS "Using msctf library: ${MSCTF_LIBRARY}")
    set(TSF_LINK_LIB "${MSCTF_LIBRARY}")
else()
    message(WARNING "msctf.lib not found by CMake; falling back to linker name 'msctf'")
    set(TSF_LINK_LIB "msctf")
endif()

target_link_libraries(ZoomCangjieTSF PRIVATE
    ole32
    uuid
    ${TSF_LINK_LIB}
    user32
    gdi32
)

set_target_properties(ZoomCangjieTSF PROPERTIES
    OUTPUT_NAME "ZoomCangjieTSF"
    RUNTIME_OUTPUT_DIRECTORY_RELEASE "${CMAKE_BINARY_DIR}/Release"
)