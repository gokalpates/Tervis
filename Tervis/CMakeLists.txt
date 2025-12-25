cmake_minimum_required (VERSION 3.20)

add_executable(Tervis 

 "Include/Mapping/WGS84Point.h"
 "Include/Mapping/SRTMData.h"
 "Include/System/SRTMDataLoaderSystem.h"
 "Include/Rendering/TervisRenderer.h"

 "Source/Mapping/SRTMData.cpp"
 "Source/System/SRTMDataLoaderSystem.cpp"
 "Source/Rendering/TervisRenderer.cpp"

 "Source/Tervis.cpp"

)

target_include_directories (Tervis PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/Include)

add_subdirectory("ThirdParty/GCE")
target_link_libraries(Tervis PUBLIC Engine)

add_subdirectory("ThirdParty/libtiff")
target_link_libraries(Tervis PUBLIC TIFF::tiff)