#pragma once

#include "WGS84Point2D.h"

namespace tervis
{
    struct WorldFileData
    {
            WorldFileData() : PixelSizeXInDegrees(0.0), RotationX(0.0), RotationY(0.0), PixelSizeYInDegrees(0.0)
            {
            }

            // A: pixel size in X direction (map units per pixel)
            double PixelSizeXInDegrees;

            // B: rotation term (row rotation / X skew)
            double RotationX;

            // D: rotation term (column rotation / Y skew)
            double RotationY;

            // E: pixel size in Y direction (usually negative for north-up)
            double PixelSizeYInDegrees;

            // C: X coordinate of the center of the top-left pixel
            // F: Y coordinate of the center of the top-left pixel
            WGS84Point2D TopLeftCenter;
    };
}  // namespace tervis