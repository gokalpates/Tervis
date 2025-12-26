#include "Service/ClientServices.h"

namespace tervis
{
    ClientServices::ClientServices()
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

    SRTMDataService& ClientServices::GetSRTMDataService()
    {
        return m_SRTMDataService;
    }
}  // namespace tervis