#include "Service/Services.h"

namespace tervis
{
    Services::Services()
    {
    }
    Services::~Services()
    {
    }

    void Services::Initialize()
    {
    }

    void Services::Shutdown()
    {
    }

    SRTMDataService& Services::GetSRTMDataService()
    {
        return m_SRTMDataService;
    }
}  // namespace tervis