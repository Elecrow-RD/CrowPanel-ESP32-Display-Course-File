#pragma once

#include <stdint.h>
#include "esp_lcd_types.h"
#include "esp_lcd_touch.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief  XPT2046 handles owned by the CrowPanel device
 *
 *         The field layout matches BMGR's dev_lcd_touch_handles_t.
 */
typedef struct {
    esp_lcd_touch_handle_t     touch_handle;  /*!< Touch driver handle */
    esp_lcd_panel_io_handle_t  io_handle;     /*!< SPI panel IO handle */
} crowpanel_xpt2046_handles_t;

/**
 * @brief  Configuration for an XPT2046 on a BMGR SPI peripheral
 */
typedef struct {
    const char *spi_periph_name;  /*!< BMGR SPI peripheral name */
    int         cs_gpio_num;      /*!< SPI chip select GPIO */
    int         int_gpio_num;     /*!< Active-low PENIRQ GPIO, or -1 for polling */
    uint16_t    x_max;            /*!< Maximum X coordinate */
    uint16_t    y_max;            /*!< Maximum Y coordinate */
} crowpanel_xpt2046_config_t;

/**
 * @brief  Acquire the SPI peripheral and initialize the XPT2046
 *
 * @param[in]   config         Device configuration. Keep spi_periph_name valid until deinitialization.
 * @param[out]  device_handle  Pointer to the resulting crowpanel_xpt2046_handles_t on success
 *
 * @return  ESP_OK on success or an ESP-IDF or BMGR error code on failure
 */
int crowpanel_xpt2046_bmgr_init(const crowpanel_xpt2046_config_t *config, void **device_handle);

/**
 * @brief  Delete the touch driver and panel IO, then release the SPI peripheral
 *
 * @param[in]  device_handle  Handle returned by crowpanel_xpt2046_bmgr_init()
 *
 * @return  ESP_OK on success or an ESP-IDF or BMGR error code on failure
 */
int crowpanel_xpt2046_bmgr_deinit(void *device_handle);

#ifdef __cplusplus
}
#endif
