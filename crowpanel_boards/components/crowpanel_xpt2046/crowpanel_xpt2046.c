#include <stdlib.h>
#include "driver/gpio.h"
#include "esp_check.h"
#include "esp_lcd_io_spi.h"
#include "esp_lcd_panel_io.h"
#include "esp_board_periph.h"
#include "esp_lcd_touch_xpt2046.h"
#include "periph_spi.h"
#include "crowpanel_xpt2046.h"

typedef struct {
    crowpanel_xpt2046_handles_t  handles;  // First member, returned to the application.
    const char                  *spi_name;
} crowpanel_xpt2046_t;

static const char *TAG = "crowpanel_xpt2046";

int crowpanel_xpt2046_bmgr_deinit(void *device_handle)
{
    ESP_RETURN_ON_FALSE(device_handle, ESP_ERR_INVALID_ARG, TAG, "Invalid touch handle");
    crowpanel_xpt2046_t *touch = device_handle;
    if (touch->handles.touch_handle) {
        ESP_RETURN_ON_ERROR(esp_lcd_touch_del(touch->handles.touch_handle), TAG, "Delete touch driver");
        touch->handles.touch_handle = NULL;
    }
    if (touch->handles.io_handle) {
        ESP_RETURN_ON_ERROR(esp_lcd_panel_io_del(touch->handles.io_handle), TAG, "Delete touch SPI IO");
        touch->handles.io_handle = NULL;
    }
    if (touch->spi_name) {
        ESP_RETURN_ON_ERROR(esp_board_periph_unref_handle(touch->spi_name), TAG, "Release touch SPI bus");
    }
    free(touch);
    return ESP_OK;
}

int crowpanel_xpt2046_bmgr_init(const crowpanel_xpt2046_config_t *config, void **device_handle)
{
    ESP_RETURN_ON_FALSE(config && config->spi_periph_name && device_handle,
                        ESP_ERR_INVALID_ARG, TAG, "Invalid lcd_touch config or output handle");

    crowpanel_xpt2046_t *touch = calloc(1, sizeof(*touch));
    ESP_RETURN_ON_FALSE(touch, ESP_ERR_NO_MEM, TAG, "Allocate touch handles");

    esp_err_t ret = ESP_OK;
    void *spi_handle = NULL;
    ESP_GOTO_ON_ERROR(esp_board_periph_ref_handle(config->spi_periph_name, &spi_handle), fail, TAG,
                      "Acquire touch SPI bus %s", config->spi_periph_name);
    touch->spi_name = config->spi_periph_name;

    void *spi_config = NULL;
    ESP_GOTO_ON_ERROR(esp_board_periph_get_config(touch->spi_name, &spi_config), fail, TAG,
                      "Read touch SPI bus config");
    const periph_spi_config_t *bus = spi_config;
    const esp_lcd_panel_io_spi_config_t io_config = ESP_LCD_TOUCH_IO_SPI_XPT2046_CONFIG(config->cs_gpio_num);
    ESP_GOTO_ON_ERROR(esp_lcd_new_panel_io_spi(bus->spi_port, &io_config, &touch->handles.io_handle),
                      fail, TAG, "Create touch SPI IO");

    const esp_lcd_touch_config_t touch_config = {
        .x_max = config->x_max,
        .y_max = config->y_max,
        .rst_gpio_num = GPIO_NUM_NC,
        .int_gpio_num = config->int_gpio_num,
        .levels.interrupt = 0,
    };
    ESP_GOTO_ON_ERROR(esp_lcd_touch_new_spi_xpt2046(touch->handles.io_handle, &touch_config, &touch->handles.touch_handle),
                      fail, TAG, "Create XPT2046 touch driver");

    *device_handle = &touch->handles;
    return ESP_OK;

fail:
    ESP_ERROR_CHECK_WITHOUT_ABORT(crowpanel_xpt2046_bmgr_deinit(touch));
    return ret;
}
