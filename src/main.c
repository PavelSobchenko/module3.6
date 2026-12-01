#include "encoder.h"
#include "logger.h"

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_attr.h"

Encoder encoder = {
    .pinA = 9,
    .pinB = 10,
};

Logger logger = {
    .tag = "encoder"
};

static volatile bool fullTurnFlag = false;
static volatile int fullTurnDir = 0;
static bool IRAM_ATTR onFullTurn(Encoder *e, int direction, void *ctx) {
    fullTurnDir = direction;
    fullTurnFlag = true;
    return false;
}


void app_main(void) {
    encoderSetRevolutionCallback(&encoder, onFullTurn, NULL);
    initEncoder(&encoder);

    while(1) {
        if (fullTurnFlag) {
            fullTurnFlag = false;
            logInfo(&logger, "Full turn %s, total: %d",
                    fullTurnDir > 0 ? "CW" : "CCW", encoder.revolutions);
        }

        updateEncoder(&encoder);
        logInfo(&logger, "Position: %d steps; rpm: %0.2f; direction: %d", encoder.count, encoder.rpm, encoder.direction);
        vTaskDelay(pdMS_TO_TICKS(100));
    }
}