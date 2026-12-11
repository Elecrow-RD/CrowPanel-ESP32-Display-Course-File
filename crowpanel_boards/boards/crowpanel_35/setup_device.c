#include "sdkconfig.h"

#if CONFIG_ESP_BOARD_DEV_CUSTOM_SUPPORT && __has_include("gen_board_device_custom.h") \
    && __has_include("crowpanel_xpt2046.h")
#include "esp_err.h"
#include "dev_custom.h"
#include "gen_board_device_custom.h"
#include "crowpanel_xpt2046.h"

static int lcd_touch_init(void *cfg, int cfg_size, void **device_handle)
{
    const dev_custom_lcd_touch_config_t *config = cfg;
    if (!config || cfg_size != sizeof(*config) || config->peripheral_count != 1) {
        return ESP_ERR_INVALID_ARG;
    }
    const crowpanel_xpt2046_config_t touch_config = {
        .spi_periph_name = config->peripheral_name,
        .cs_gpio_num = config->cs_gpio_num,
        .int_gpio_num = config->int_gpio_num,
        .x_max = config->x_max,
        .y_max = config->y_max,
    };
    return crowpanel_xpt2046_bmgr_init(&touch_config, device_handle);
}

CUSTOM_DEVICE_IMPLEMENT(lcd_touch, lcd_touch_init, crowpanel_xpt2046_bmgr_deinit);
#endif

#if __has_include(<esp_lcd_ili9488.h>)
#include "esp_lcd_ili9488.h"

// Match the 19200-byte SPI transfer limit at three bytes per pixel.
#define ILI9488_MAX_DRAW_PIXELS  6400

__attribute__((weak)) esp_err_t lcd_panel_factory_entry_t(esp_lcd_panel_io_handle_t io,
                                                         const esp_lcd_panel_dev_config_t *panel_dev_config,
                                                         esp_lcd_panel_handle_t *ret_panel)
{
    // The driver consumes RGB565 and sends RGB666 over SPI.
    esp_lcd_panel_dev_config_t spi_config = *panel_dev_config;
    spi_config.bits_per_pixel = 18;
    return esp_lcd_new_panel_ili9488(io, &spi_config, ILI9488_MAX_DRAW_PIXELS, ret_panel);
}
#endif
