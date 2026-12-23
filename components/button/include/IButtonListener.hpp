/**
 * @file
 * @date 2026-12-23
 * @author Philipp Bolte (philipp@bolte.engineer)
 *
 * @brief Interface for button events
 */

#pragma once

namespace Button
{
    /**
     * @brief Subscriber of button events
     *
     * The methods are called from the button task. Implementations have to return
     * quickly and hand the event over to their own task.
     */
    class IButtonListener
    {
    public:
        virtual ~IButtonListener() = default;

        /// The button was released before the long press time
        virtual void OnShortPress() = 0;

        /// The button has been held for the long press time, called while it is still held
        virtual void OnLongPress() = 0;
    };
}
