#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/drivers/led_strip.h>
#include <zephyr/drivers/auxdisplay.h>

#define STRIP_NODE DT_ALIAS(led_strip)
#define LCD_NODE   DT_NODELABEL(lcd)

const struct device *strip;
const struct device *lcd;

struct led_rgb colors[] = {
    { .r = 0x00, .g = 0xFF, .b = 0x00 }, /* Green */
    { .r = 0xFF, .g = 0x00, .b = 0x00 }, /* Red   */
    { .r = 0x00, .g = 0x00, .b = 0xFF }, /* Blue  */
};

const char *color_names[] = { "Green", "Red", "Blue" };

void main(void) {
    strip = DEVICE_DT_GET(STRIP_NODE);
    if (!device_is_ready(strip)) {
        printk("LED strip not ready\n");
        return;
    }

    lcd = DEVICE_DT_GET(LCD_NODE);
    if (!device_is_ready(lcd)) {
        printk("LCD not ready\n");
        return;
    }

    auxdisplay_write(lcd, 0, "Current color:");
    auxdisplay_write(lcd, 1, "                ");

    while (1) {
        for (size_t i = 0; i < ARRAY_SIZE(colors); i++) {
            led_strip_update_rgb(strip, &colors[i], 1);
            auxdisplay_write(lcd, 1, color_names[i]);
            k_msleep(1000);
        }
    }
}