#pragma once

#include <glm/glm.hpp>

namespace tervis
{
    struct FallbackTransform
    {
            FallbackTransform() : m_Scale(1.f), m_Offset(glm::vec2(0.f))
            {
            }

            float m_Scale;
            glm::vec2 m_Offset;
    };
}  // namespace tervis