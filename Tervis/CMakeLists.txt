cmake_minimum_required (VERSION 3.20)

add_executable(Tervis 
 "Include/Common/Tile.h"
 "Include/Common/BoundingBox.h"
 "Include/Common/CoordinateConverter.h"
 "Include/Common/WebMercatorPoint2D.h"
 "Include/Common/WebMercatorPoint3D.h"
 "Include/Common/WGS84BoundingBox2D.h"
 "Include/Common/WGS84Point2D.h"
 "Include/Common/WGS84Point3D.h"
 "Include/Common/SRTMData.h"
 
 "Include/Common/TerrainChunk.h"
 "Include/Common/TerrainChunkCreateSettings.h"
 
 "Include/Common/WorldFileData.h"
 "Include/Rendering/TervisRenderer.h"
 "Include/Service/ClientServices.h"
 "Include/Service/SRTMService.h"
 "Include/System/SRTMDataLoaderSystem.h"

 "Source/Common/Tile.cpp"
 "Source/Common/SRTMData.cpp"
 "Source/Common/TerrainChunk.cpp"
 "Source/Rendering/TervisRenderer.cpp"
 "Source/Service/ClientServices.cpp"
 "Source/Service/SRTMService.cpp"
 "Source/System/SRTMDataLoaderSystem.cpp"

 "Source/Tervis.cpp"
 "Include/Common/Terrain.h" "Source/Common/Terrain.cpp" "Include/System/TerrainUpdateSystem.h" "Source/System/TerrainUpdateSystem.cpp" "Include/Common/SRTMSampleMode.h" "Include/System/QuadTreeSystem.h" "Source/System/QuadTreeSystem.cpp")

target_include_directories (Tervis PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/Include)

add_subdirectory("ThirdParty/GCE")
target_link_libraries(Tervis PUBLIC Engine)

add_subdirectory("ThirdParty/libtiff")
target_link_libraries(Tervis PUBLIC TIFF::tiff)