#include <zephyr/kernel.h>
#include <zephyr/drivers/led_strip.h>
#include <zephyr/logging/log.h>

LOG_MODULE_REGISTER(rgb, LOG_LEVEL_INF);
#define STRIP_NUM_PIXELS 1

void main(void)
{
    const struct device *strip = DEVICE_DT_GET(DT_ALIAS(led_strip));
    struct led_rgb pixels[STRIP_NUM_PIXELS] = {0};

    if (!device_is_ready(strip)) {
        LOG_ERR("LED strip not ready on GPIO48!");
        LOG_ERR("Did you bridge the RGB pads on the board?");
        return;
    }

    LOG_INF("Cycling RGB on GPIO48 (500ms per color)");

    while (true) {
        /* RED */
        pixels[0] = (struct led_rgb){.r = 255, .g = 0, .b = 0};
        led_strip_update_rgb(strip, pixels, STRIP_NUM_PIXELS);
        k_msleep(500);

        /* GREEN */
        pixels[0] = (struct led_rgb){.r = 0, .g = 255, .b = 0};
        led_strip_update_rgb(strip, pixels, STRIP_NUM_PIXELS);
        k_msleep(500);

        /* BLUE */
        pixels[0] = (struct led_rgb){.r = 0, .g = 0, .b = 255};
        led_strip_update_rgb(strip, pixels, STRIP_NUM_PIXELS);
        k_msleep(500);
    }
}