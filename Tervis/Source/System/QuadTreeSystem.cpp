#include "System/QuadTreeSystem.h"

#include "Common/CoordinateConverter.h"
#include "Common/TerrainChunkView.h"
#include "Scene/Component/TerrainChunkComponent.h"

#include <Scene/Component/gceTransformComponent.h>
#include <Scene/Component/gceViewRelativeTransformComponent.h>

namespace tervis
{
    QuadTreeSystem::QuadTreeSystem(gce::Services& services, ClientServices& clientServices)
        : m_CameraService(services.GetCameraService()),
          m_DebugDrawService(services.GetDebugDrawService()),
          m_WindowService(services.GetWindowService()),
          m_SceneService(services.GetSceneService()),
          m_ResourceManagerService(services.GetResourceManagerService()),
          m_GraphicsService(services.GetGraphicsService()),
          m_PathService(services.GetPathService()),
          m_SRTMService(clientServices.GetSRTMService()),
          m_ChunkCacheService(clientServices.GetChunkCacheService()),
          m_TileService(clientServices.GetTileService()),
          m_TerrainGridIndexCount(0u),
          m_MinZoomLevel(0u),
          m_MaxZoomLevel(19u),
          m_SSEThreshold(50.0),
          m_GridSize(64u)
    {
    }

    QuadTreeSystem::~QuadTreeSystem()
    {
    }

    void QuadTreeSystem::Initialize()
    {
        CreateTerrainGridIndexBuffer();
        CreateTerrainGridTextureCoordinateBuffer();
        CreateTerrainSampleTexture();
    }

    void QuadTreeSystem::Update()
    {
        Traverse();
    }

    void QuadTreeSystem::Shutdown()
    {
    }

    void QuadTreeSystem::Traverse()
    {
        gce::ICamera* camera = m_CameraService.GetActiveCamera();
        const Tile rootTile = Tile(0u, 0u, 0u);
        Tile fallbackTile = rootTile;
        const glm::ivec2 framebufferSize = m_WindowService.GetFramebufferSize();

        ClearTerrainChunkEntities();

        TraverseRecursive(camera, rootTile, framebufferSize, fallbackTile);

        auto evictedTiles = m_ChunkCacheService.EvictCache();
        for (auto& evicted : evictedTiles)
        {
            m_ResourceManagerService.DestroyGpuBuffer(evicted.GetTileString());
        }
    }

    void QuadTreeSystem::TraverseRecursive(gce::ICamera* camera,
                                           const Tile& tile,
                                           const glm::ivec2& framebufferSize,
                                           Tile fallbackTile)
    {
        if (!IsTileInFrontOfCamera(camera, tile))
        {
            return;
        }

        TerrainChunkView view;
        BoundingBox estimatedBoundingBox = view.Generate(m_SRTMService, tile, 8u);

        double sse = ComputeSSE(camera, tile, framebufferSize, estimatedBoundingBox);
        if ((tile.GetZoom() >= m_MinZoomLevel) && ((tile.GetZoom() == m_MaxZoomLevel) || (sse < m_SSEThreshold)))
        {
            m_ChunkCacheService.TryGenerateOrTouchChunk(tile, m_GridSize);

            FallbackTransform fallbackTransform;

            if (m_TileService.IsTileExist(tile))
            {
                m_TileService.TryLoadTile(tile);
            }
            else
            {
                m_TileService.TryLoadTile(fallbackTile);
                fallbackTransform = ComputeFallbackTransform(tile, fallbackTile);
            }

            CreateTerrainChunkEntity(tile, fallbackTile, fallbackTransform);

            return;
        }

        if (m_TileService.IsTileExist(tile))
        {
            fallbackTile = tile;
        }

        auto zoom = tile.GetZoom() + 1u;
        auto x = tile.GetX() * 2u;
        auto y = tile.GetY() * 2u;

        TraverseRecursive(camera, Tile(zoom, x, y), framebufferSize, fallbackTile);
        TraverseRecursive(camera, Tile(zoom, x + 1u, y), framebufferSize, fallbackTile);
        TraverseRecursive(camera, Tile(zoom, x, y + 1u), framebufferSize, fallbackTile);
        TraverseRecursive(camera, Tile(zoom, x + 1u, y + 1u), framebufferSize, fallbackTile);

        return;
    }

    bool QuadTreeSystem::IsTileInFrontOfCamera(gce::ICamera* camera, const Tile& tile) const
    {
        auto tileBoundingBox = coordinateConverter::ToWGS84BoundingBox2D(tile);

        const auto& tileTopLeftWgs84 = tileBoundingBox.m_TopLeftCorner;
        const auto& tileBottomRightWgs84 = tileBoundingBox.m_BottomRightCorner;

        WGS84Point3D tileTopRightWgs84(tileBottomRightWgs84.m_LongitudeInDegrees, tileTopLeftWgs84.m_LatitudeInDegrees, 0.0);
        WGS84Point3D tileBottomLeftWgs84(tileTopLeftWgs84.m_LongitudeInDegrees, tileBottomRightWgs84.m_LatitudeInDegrees, 0.0);

        glm::dvec3 corners[4] = {
            coordinateConverter::ToGL(coordinateConverter::ToWebMercator(
                {tileTopLeftWgs84.m_LongitudeInDegrees, tileTopLeftWgs84.m_LatitudeInDegrees, 0.0})),
            coordinateConverter::ToGL(coordinateConverter::ToWebMercator(
                {tileBottomRightWgs84.m_LongitudeInDegrees, tileBottomRightWgs84.m_LatitudeInDegrees, 0.0})),
            coordinateConverter::ToGL(coordinateConverter::ToWebMercator(tileTopRightWgs84)),
            coordinateConverter::ToGL(coordinateConverter::ToWebMercator(tileBottomLeftWgs84))};

        glm::dvec3 cameraPosition = camera->GetCameraPosition();
        glm::dvec3 cameraDirection = camera->GetCameraDirection();

        for (const glm::dvec3& position : corners)
        {
            if (glm::dot(cameraDirection, position - cameraPosition) > 0.0)
            {
                return true;
            }
        }

        return false;
    }

    double QuadTreeSystem::ComputeSSE(gce::ICamera* camera,
                                      const Tile& tile,
                                      const glm::ivec2& framebufferSize,
                                      const BoundingBox& currentBoundingBox) const
    {
        auto tileBoundingBox = coordinateConverter::ToWGS84BoundingBox2D(tile);

        double tileCenterLongitude =
            (tileBoundingBox.m_TopLeftCorner.m_LongitudeInDegrees + tileBoundingBox.m_BottomRightCorner.m_LongitudeInDegrees) *
            0.5;
        double tileCenterLatitude =
            (tileBoundingBox.m_TopLeftCorner.m_LatitudeInDegrees + tileBoundingBox.m_BottomRightCorner.m_LatitudeInDegrees) *
            0.5;

        auto tileCenterWebMercator = coordinateConverter::ToWebMercator({tileCenterLongitude, tileCenterLatitude, 0.0});
        auto tileCenterGL = coordinateConverter::ToGL(tileCenterWebMercator);

        auto tileTopLeftWebMercator = coordinateConverter::ToWebMercator(
            {tileBoundingBox.m_TopLeftCorner.m_LongitudeInDegrees, tileBoundingBox.m_TopLeftCorner.m_LatitudeInDegrees, 0.0});
        auto tileTopLeftGL = coordinateConverter::ToGL(tileTopLeftWebMercator);

        double tileRadius = glm::length(tileTopLeftGL - tileCenterGL);
        glm::dvec3 viewCenterGL = (currentBoundingBox.m_Maximum + currentBoundingBox.m_Minimum) / 2.0;

        double geometricError = 2.0 * tileRadius / m_GridSize;

        if (tile.GetZoom() == m_MaxZoomLevel)
        {
            geometricError = 0.0;
        }

        double screenHeight = framebufferSize.y;
        double distance = glm::length(viewCenterGL - camera->GetCameraPosition());
        distance = glm::max(distance - tileRadius, 0.0001);
        double fov = glm::radians(camera->GetCameraFov());

        return (geometricError * screenHeight) / (2.0 * distance * std::tan(fov * 0.5));
    }

    void QuadTreeSystem::CreateTerrainGridIndexBuffer()
    {
        const uint32_t traverseSize = m_GridSize + 1u;
        const uint32_t skirtGridSize = m_GridSize + 2u;

        std::vector<uint32_t> indices;
        indices.reserve(traverseSize * traverseSize * 6u);

        for (uint32_t y = 0; y < traverseSize; y++)
        {
            for (uint32_t x = 0; x < traverseSize; x++)
            {
                uint32_t baseIndex = skirtGridSize * y + x;
                uint32_t rightIndex = baseIndex + 1u;
                uint32_t bottomIndex = baseIndex + skirtGridSize;
                uint32_t bottomRightIndex = rightIndex + skirtGridSize;

                indices.push_back(baseIndex);
                indices.push_back(bottomIndex);
                indices.push_back(rightIndex);

                indices.push_back(rightIndex);
                indices.push_back(bottomIndex);
                indices.push_back(bottomRightIndex);
            }
        }

        m_TerrainGridIndexCount = static_cast<uint32_t>(indices.size());

        gce::Resource<gce::GpuBuffer> indexBuffer;
        indexBuffer.Get() =
            m_GraphicsService.CreateIndexBuffer(indices, "IndexBuffer_TerrainGrid", "StagingBuffer_TerrainGridIndexBuffer");

        m_ResourceManagerService.CreateGpuBuffer("IndexBuffer_TerrainGrid", indexBuffer);
    }

    void QuadTreeSystem::CreateTerrainGridTextureCoordinateBuffer()
    {
        float textureDelta = 1.f / static_cast<float>((m_GridSize - 1u));

        const uint32_t skirtGridSize = m_GridSize + 2u;

        std::vector<glm::vec2> textureCoordinates;
        textureCoordinates.reserve(skirtGridSize * skirtGridSize);

        for (int32_t y = -1; y <= static_cast<int32_t>(m_GridSize); y++)
        {
            for (int32_t x = -1; x <= static_cast<int32_t>(m_GridSize); x++)
            {
                textureCoordinates.emplace_back(glm::clamp(x * textureDelta, 0.f, 1.f), glm::clamp(y * textureDelta, 0.f, 1.f));
            }
        }

        gce::Resource<gce::GpuBuffer> textureCoordinateBuffer;
        textureCoordinateBuffer.Get() = m_GraphicsService.CreateVertexBuffer(
            textureCoordinates, "VertexBuffer_TerrainGridTextureCoords", "StagingBuffer_TerrainGridTextureCoordsVertexBuffer");

        m_ResourceManagerService.CreateGpuBuffer("VertexBuffer_TerrainGridTextureCoords", textureCoordinateBuffer);
    }

    void QuadTreeSystem::CreateTerrainSampleTexture()
    {
        gce::Resource<gce::CpuImage> sampleImage;
        sampleImage->LoadFromDisk(m_PathService.Resolve("ClientAsset/Texture/Debug.jpg"), true, false);

        auto& gpuImage = m_ResourceManagerService.CreateGpuImage("Image_TerrainGridSampleTexture", sampleImage, true);
        m_GraphicsService.UpdateImageBindlessDescriptorSet(*gpuImage);
    }

    void QuadTreeSystem::CreateTerrainChunkEntity(const Tile& tile,
                                                  const Tile& fallbackTile,
                                                  const FallbackTransform& fallbackTransform) const
    {
        auto& activeScene = m_SceneService.GetActiveScene();
        auto& registry = activeScene.GetRegistry();

        const auto entityName = tile.GetTileString();
        auto entity = activeScene.CreateEntity(entityName);

        auto center = GetTerrainChunkCenter(tile);

        registry.emplace_or_replace<gce::TransformComponent>(entity, center, glm::dvec3(0.0), glm::dvec3(1.0));
        CreateTerrainChunkComponent(registry, entity, tile, fallbackTile, fallbackTransform, center);

        activeScene.SetEntityTransformDirty(entity);
    }

    glm::dvec3 QuadTreeSystem::GetTerrainChunkCenter(const Tile& tile) const
    {
        const auto& boundingBox = m_ChunkCacheService.GetChunks().at(tile).GetBoundingBox();

        auto center = (boundingBox.m_Minimum + boundingBox.m_Maximum) / 2.0;
        center.y = 0.0;

        return center;
    }

    void QuadTreeSystem::CreateTerrainChunkComponent(entt::registry& registry,
                                                     entt::entity entity,
                                                     const Tile& tile,
                                                     const Tile& fallbackTile,
                                                     const FallbackTransform& fallbackTransform,
                                                     const glm::dvec3& center) const
    {
        const auto meshName = tile.GetTileString();
        if (!m_ResourceManagerService.HasGpuBuffer(meshName))
        {
            const auto& globalMesh = m_ChunkCacheService.GetChunks().at(tile).GetMesh();

            std::vector<glm::vec3> localMesh;
            localMesh.reserve(m_GridSize * m_GridSize);

            for (auto& globalVertex : globalMesh)
            {
                localMesh.push_back(globalVertex - center);
            }

            gce::Resource<gce::GpuBuffer> terrainChunkVertexBuffer;
            terrainChunkVertexBuffer.Get() =
                m_GraphicsService.CreateVertexBuffer(localMesh, meshName, "StagingBuffer_" + meshName);
            m_ResourceManagerService.CreateGpuBuffer(meshName, terrainChunkVertexBuffer);
        }

        registry.emplace<TerrainChunkComponent>(entity, tile, m_TerrainGridIndexCount, m_TileService.IsTileExistInGPU(tile),
                                                fallbackTile, fallbackTransform);
    }

    void QuadTreeSystem::ClearTerrainChunkEntities() const
    {
        auto& activeScene = m_SceneService.GetActiveScene();
        auto& registry = activeScene.GetRegistry();

        auto destroyView = registry.view<TerrainChunkComponent>();
        std::vector<entt::entity> shouldBeDestroyed;
        shouldBeDestroyed.reserve(destroyView.size());

        for (const auto& entity : destroyView)
        {
            shouldBeDestroyed.push_back(entity);
        }

        for (const auto& entity : shouldBeDestroyed)
        {
            registry.destroy(entity);
        }
    }

    FallbackTransform QuadTreeSystem::ComputeFallbackTransform(const Tile& tile, const Tile& fallbackTile) const
    {
        FallbackTransform fallbackTransform;

        uint32_t levelDifference = tile.GetZoom() - fallbackTile.GetZoom();
        uint32_t factor = (1 << levelDifference);

        uint32_t localX = tile.GetX() & (factor - 1);
        uint32_t localY = tile.GetY() & (factor - 1);

        fallbackTransform.m_Scale = 1.f / factor;
        fallbackTransform.m_Offset = glm::vec2(localX, localY) * fallbackTransform.m_Scale;

        return fallbackTransform;
    }
}  // namespace tervis