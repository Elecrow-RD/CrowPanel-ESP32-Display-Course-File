#if __has_include(<esp_io_expander_tca9554.h>)
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_check.h"
#include "esp_io_expander_tca9554.h"

static const char *TAG = "crowpanel_touch";

__attribute__((weak)) esp_err_t io_expander_factory_entry_t(i2c_master_bus_handle_t bus,
                                                           uint16_t address,
                                                           esp_io_expander_handle_t *handle)
{
    // The PCA9557 uses the same input, output and direction register commands.
    // Register 0x02 resets to 0xF0, inverting inputs IO4 through IO7 only.
    ESP_RETURN_ON_ERROR(esp_io_expander_new_i2c_tca9554(bus, address, handle),
                        TAG, "Create PCA9557 handle");

    // Strap GT911 INT low while releasing reset, before BMGR probes for touch.
    const uint32_t reset_pin = IO_EXPANDER_PIN_NUM_0;
    const uint32_t int_pin = IO_EXPANDER_PIN_NUM_1;
    ESP_RETURN_ON_ERROR(esp_io_expander_set_dir(*handle, reset_pin | int_pin, IO_EXPANDER_OUTPUT),
                        TAG, "Configure GT911 reset and INT as outputs");
    ESP_RETURN_ON_ERROR(esp_io_expander_set_level(*handle, reset_pin | int_pin, 0),
                        TAG, "Drive GT911 reset and INT low");
    vTaskDelay(pdMS_TO_TICKS(20));
    ESP_RETURN_ON_ERROR(esp_io_expander_set_level(*handle, reset_pin, 1),
                        TAG, "Release GT911 reset");
    vTaskDelay(pdMS_TO_TICKS(100));
    return esp_io_expander_set_dir(*handle, int_pin, IO_EXPANDER_INPUT);
}
#endif

#if __has_include(<esp_lcd_touch_gt911.h>)
#include "esp_lcd_touch_gt911.h"

__attribute__((weak)) esp_err_t lcd_touch_factory_entry_t(esp_lcd_panel_io_handle_t io,
                                                         const esp_lcd_touch_config_t *touch_config,
                                                         esp_lcd_touch_handle_t *ret_touch)
{
    return esp_lcd_touch_new_i2c_gt911(io, touch_config, ret_touch);
}
#endif
