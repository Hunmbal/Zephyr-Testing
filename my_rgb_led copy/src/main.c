#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/drivers/led_strip.h>


#define STRIP_NODE DT_ALIAS(led_strip)

const struct device *strip;

int main(void)
{

    /* Match the color-mapping from app.overlay: GREEN, RED, BLUE */
    struct led_rgb colors[] = {
        { .r = 0x00, .g = 0xff, .b = 0x00 }, /* Green */
        { .r = 0xff, .g = 0x00, .b = 0x00 }, /* Red */
        { .r = 0x00, .g = 0x00, .b = 0xff }, /* Blue */
        // { .r = 0x80, .g = 0x00, .b = 0x80 }, /* Purple */
    };

    strip = DEVICE_DT_GET(STRIP_NODE);
    if (!device_is_ready(strip)) {
        return 0;
    }


    while (1) {
        for (size_t i = 0; i < ARRAY_SIZE(colors); i++) {
            led_strip_update_rgb(strip, &colors[i], 1);
            k_msleep(1000);
        }
    }

    return 0;
}