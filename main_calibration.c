#include <stdio.h>

#include "FreeRTOS.h"
#include "task.h"

#define CALIBRATION_PERIOD_MS    100

static void CalibrationTask(void *pvParameters)
{
    TickType_t lastWakeTime = xTaskGetTickCount();
    const TickType_t period = pdMS_TO_TICKS(CALIBRATION_PERIOD_MS);

    (void) pvParameters;

    while (1)
    {
        printf("Calibration task executed\n");

        /* Wait until the next 100 ms period. */
        vTaskDelayUntil(&lastWakeTime, period);
    }
}

void main_calibration(void)
{
    BaseType_t result;

    result = xTaskCreate(
        CalibrationTask,
        "Calibration",
        configMINIMAL_STACK_SIZE,
        NULL,
        tskIDLE_PRIORITY + 1,
        NULL
    );

    if (result == pdPASS)
    {
        printf("Starting calibration demo\n");
        vTaskStartScheduler();
    }
    else
    {
        printf("ERROR: Could not create calibration task\n");
    }

    /* Normally, the scheduler does not return. */
    for (;;)
    {
    }
}