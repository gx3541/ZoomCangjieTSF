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
)

set(MSCTF_LIB "msctf.lib")
if(DEFINED ENV{WindowsSdkDir} AND DEFINED ENV{WindowsSDKLibVersion})
    file(TO_CMAKE_PATH "$ENV{WindowsSdkDir}" SDK_DIR)
    string(STRIP "$ENV{WindowsSDKLibVersion}" SDK_VER)
    string(REGEX REPLACE "/+$" "" SDK_VER "${SDK_VER}")
    set(CANDIDATE_MSCTF "${SDK_DIR}/Lib/${SDK_VER}/um/x64/msctf.lib")
    if(EXISTS "${CANDIDATE_MSCTF}")
        set(MSCTF_LIB "${CANDIDATE_MSCTF}")
    endif()
endif()

target_link_libraries(ZoomCangjieTSF PRIVATE
    ${MSCTF_LIB}
    advapi32
    ole32
)