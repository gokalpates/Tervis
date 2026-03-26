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
 
 "Include/Common/WorldFileData.h"
 "Include/Rendering/TervisRenderer.h"
 "Include/Service/ClientServices.h"
 "Include/Service/SRTMService.h"
 "Include/Service/ChunkCacheService.h"
 "Include/System/SRTMDataLoaderSystem.h"
 "Include/System/QuadTreeSystem.h"

 "Source/Common/Tile.cpp"
 "Source/Common/SRTMData.cpp"
 "Source/Common/TerrainChunk.cpp"
 "Source/Rendering/TervisRenderer.cpp"
 "Source/Service/ClientServices.cpp"
 "Source/Service/SRTMService.cpp"
 "Source/Service/ChunkCacheService.cpp"
 "Source/System/SRTMDataLoaderSystem.cpp"
 "Source/System/QuadTreeSystem.cpp"

 "Source/Tervis.cpp"





 "Include/Common/TerrainChunkView.h"
 "Source/Common/TerrainChunkView.cpp"
 "Include/Scene/Component/TerrainChunkComponent.h"
 "Include/System/TervisEditorSystem.h"
 "Source/System/TervisEditorSystem.cpp"
 "Source/Rendering/Pipeline/TerrainPipeline.cpp"
 "Include/Rendering/Pipeline/TerrainPipeline.h"
 "Include/Service/TileService.h"
 "Source/Service/TileService.cpp" "Include/Common/FallbackTransform.h")

target_include_directories (Tervis PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/Include)

add_subdirectory("ThirdParty/GCE")
target_link_libraries(Tervis PUBLIC Engine)

add_subdirectory("ThirdParty/libtiff")
target_link_libraries(Tervis PUBLIC TIFF::tiff)