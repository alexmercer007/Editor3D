
cmake_minimum_required(VERSION 3.20)

project(Editor3D LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(Editor3D WIN32
        Editor3D.cpp
        windows/button.cpp
        windows/managerButton.cpp
        windows/menuBar.cpp
        windows/TextRenderer.cpp
        windows/UIConstants.hpp
)

target_compile_definitions(Editor3D PRIVATE
        UNICODE
        _UNICODE
)

set(DIRECTXTEX_ROOT
        "${CMAKE_CURRENT_SOURCE_DIR}/packages/directxtex_desktop_2019.2024.10.29.1"
)

target_include_directories(Editor3D PRIVATE
        "${DIRECTXTEX_ROOT}/include"
)

target_link_libraries(Editor3D PRIVATE
        "$<$<CONFIG:Debug>:${DIRECTXTEX_ROOT}/native/lib/x64/Debug/DirectXTex.lib>"
        "$<$<CONFIG:Release>:${DIRECTXTEX_ROOT}/native/lib/x64/Release/DirectXTex.lib>"
)