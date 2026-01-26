#pragma once

#include <glm/glm.hpp>

namespace tervis
{
    struct BoundingBox
    {
            BoundingBox() : m_Minimum(0.0), m_Maximum(0.0)
            {
            }

            glm::dvec3 m_Minimum;
            glm::dvec3 m_Maximum;
    };
}  // namespace tervis