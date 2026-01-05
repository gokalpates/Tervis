#pragma once

namespace tervis
{
    struct WorldFileData
    {
            WorldFileData()
                : PixelSizeX(0.0), RotationX(0.0), RotationY(0.0), PixelSizeY(0.0), TopLeftCenterX(0.0), TopLeftCenterY(0.0)
            {
            }

            // A: pixel size in X direction (map units per pixel)
            double PixelSizeX;

            // B: rotation term (row rotation / X skew)
            double RotationX;

            // D: rotation term (column rotation / Y skew)
            double RotationY;

            // E: pixel size in Y direction (usually negative for north-up)
            double PixelSizeY;

            // C: X coordinate of the center of the top-left pixel
            double TopLeftCenterX;

            // F: Y coordinate of the center of the top-left pixel
            double TopLeftCenterY;
    };
}  // namespace tervis