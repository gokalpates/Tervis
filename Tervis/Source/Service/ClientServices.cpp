#include "Service/ClientServices.h"

namespace tervis
{
    ClientServices::ClientServices(gce::Services& services) : m_SRTMDataService(services)
    {
    }

    ClientServices::~ClientServices()
    {
    }

    void ClientServices::Initialize()
    {
    }

    void ClientServices::Shutdown()
    {
    }

    SRTMService& ClientServices::GetSRTMDataService()
    {
        return m_SRTMDataService;
    }
}  // namespace tervis