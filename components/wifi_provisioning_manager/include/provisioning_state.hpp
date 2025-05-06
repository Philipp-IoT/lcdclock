
#pragma once

namespace wifi::provisioning
{
    enum class ProvisioningState
    {
        NOT_INITIALIZED,
        WAITING_FOR_PROVISIONING,
        PROVISIONED,
        ERROR,
    };
}
