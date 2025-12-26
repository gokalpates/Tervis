cmake_minimum_required (VERSION 3.20)

add_executable(Tervis 

 "Include/Common/WGS84Point.h"
 "Include/Common/SRTMData.h"
 "Include/Rendering/TervisRenderer.h"
 "Include/System/SRTMDataLoaderSystem.h"

 "Source/Common/SRTMData.cpp"
 "Source/Rendering/TervisRenderer.cpp"
 "Source/System/SRTMDataLoaderSystem.cpp"

 "Source/Tervis.cpp"

 "Include/Service/SRTMDataService.h" "Include/Service/Services.h" "Source/Service/SRTMDataService.cpp" "Source/Service/Services.cpp")

target_include_directories (Tervis PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/Include)

add_subdirectory("ThirdParty/GCE")
target_link_libraries(Tervis PUBLIC Engine)

add_subdirectory("ThirdParty/libtiff")
target_link_libraries(Tervis PUBLIC TIFF::tiff)