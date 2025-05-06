#pragma once

void wifi_provisioning_init(void);

void wifi_start_provisioning_task(void);

namespace wifi::provisioning
{
    class Manager
    {
        public:
            static Manager& GetInstance()
            {
                static Manager instance;
                return instance;
            }

            void StartTask();
        private:
            Manager() = default;
            // Delete copy, copy assign, move and move assign constructors
            Manager(const Manager&) = delete;
            Manager& operator=(const Manager&) = delete;
            Manager(Manager&&) = delete;
            Manager& operator=(Manager&&) = delete;

            static void TaskFunctionWrapper(void* pvParameters);

            void TaskFunction();

            TaskHandle_t mTaskHandle = NULL;
    };
}
