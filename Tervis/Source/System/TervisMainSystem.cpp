#include "System/TervisMainSystem.h"

namespace tervis
{
    TervisMainSystem::TervisMainSystem(gce::Services& services) : m_LoggerService(services.GetLoggerService())
    {
    }

    TervisMainSystem::~TervisMainSystem()
    {
    }

    void TervisMainSystem::Initialize()
    {
        m_LoggerService.Info("Initialize tervis main system.");
    }

    void TervisMainSystem::Update()
    {
    }

    void TervisMainSystem::Shutdown()
    {
        m_LoggerService.Info("Shutdown tervis main system.");
    }
}  // namespace tervis