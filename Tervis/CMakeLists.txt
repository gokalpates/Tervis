cmake_minimum_required (VERSION 3.20)

add_executable(Tervis 

"Include/System/TervisMainSystem.h"
"Source/System/TervisMainSystem.cpp"

"Source/Tervis.cpp"

)

target_include_directories (Tervis PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/Include)

add_subdirectory("ThirdParty/GCE")
target_link_libraries(Tervis PUBLIC Engine)