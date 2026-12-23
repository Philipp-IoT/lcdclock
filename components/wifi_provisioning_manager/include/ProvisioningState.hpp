/**
 * @file
 * @date 2025-05-10
 * @author Philipp Bolte (philipp@bolte.engineer)
 *
 * @brief Generic provisioning state enum
 */
#pragma once

namespace wifi::provisioning
{
    /// Generic provisioning state
    enum class ProvisioningState
    {
        NOT_INITIALIZED,           ///< Proviioning process not initialized
        WAITING_FOR_PROVISIONING,  ///< Provisioning is active but not yet completed
        WAIT_FOR_CONNECTION,       ///< Device is provisioned but not yet connected to AP
        CONNECTED,                 ///< Device is connected to AP
        ERROR,                     ///< Error occurred during provisioning or connection
    };
}
