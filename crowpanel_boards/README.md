# CrowPanel boards for ESP Board Manager

These board definitions cover the CrowPanel ESP32 HMI tutorial boards. The package uses ESP Board Manager 0.7.6 and was built with ESP-IDF 6.0.1.

| Board ID | Module | Display | Touch | Schematic |
| --- | --- | --- | --- | --- |
| `crowpanel_24` | ESP32-WROOM-32-N4 | 240 × 320 SPI, ILI9341 | XPT2046 on LCD SPI | [2.4-inch V2.1](../CrowPanel_ESP32_Tutorial/File/Circuit%20Schematic%20Diagram/CrowPanel%20ESP32%20Display-2.4-V2.1-SCH-20240314.pdf) |
| `crowpanel_28` | ESP32-WROOM-32-N4 | 240 × 320 SPI, ILI9341 | XPT2046 on LCD SPI | [2.8-inch V2.1](../CrowPanel_ESP32_Tutorial/File/Circuit%20Schematic%20Diagram/CrowPanel%20ESP32%20Display-2.8-V2.1-SCH-20240314.pdf) |
| `crowpanel_35` | ESP32-WROOM-32-N4 | 320 × 480 SPI, ILI9488 | XPT2046 on LCD SPI | [3.5-inch V2.1](../CrowPanel_ESP32_Tutorial/File/Circuit%20Schematic%20Diagram/CrowPanel%20ESP32%20Display-3.5-V2.1-SCH-20240508.pdf) |
| `crowpanel_43` | ESP32-S3-WROOM-1-N4R2 | 480 × 272 RGB565, 8 MHz | XPT2046 on microSD SPI | [4.3-inch V2.1](../CrowPanel_ESP32_Tutorial/File/Circuit%20Schematic%20Diagram/CrowPanel%20ESP32%20Display-4.3-inch-V2.1--SCH-20240314.pdf) |
| `crowpanel_50` | ESP32-S3-WROOM-1-N4R8 | 800 × 480 RGB565, 12 MHz | GT911 with PCA9557 reset | [5.0-inch V2.1](../CrowPanel_ESP32_Tutorial/File/Circuit%20Schematic%20Diagram/CrowPanel%20ESP32%20Display-5.0-inch-V2.1-SCH-20240314%20%E5%AE%9A%E5%88%B6.pdf) |
| `crowpanel_70` | ESP32-S3-WROOM-1-N4R8 | 800 × 480 RGB565, 15 MHz | GT911 with PCA9557 reset | [7.0-inch V2.2](../CrowPanel_ESP32_Tutorial/File/Circuit%20Schematic%20Diagram/CrowPanel%20ESP32%20Display-7.0-inch-V2.2-SCH-20240319%E5%AE%9A%E5%88%B6.pdf) |

Use `crowpanel_50` and `crowpanel_70` for assemblies fitted with the PCA9557 at 7-bit address `0x18`. The tutorial's [V3.0 5.0/7.0 reset sequence](../CrowPanel_ESP32_Tutorial/Code/V3.0/Lesson%202%20Draw%20GUI%20with%20LovyanGFX/4.3inch_5inch_7inch/Draw/Draw.ino#L31-L42) uses the expander, while earlier sketches assume touch is already out of reset. Verify the fitted hardware before selecting the board.

## Use in an ESP-IDF project

Add the local component to the application's `main/idf_component.yml`. Replace the path with the location of this directory.

```yaml
dependencies:
  crowpanel_boards:
    path: /path/to/crowpanel_boards
```

With the ESP-IDF environment active, run these commands from the application directory. Replace `crowpanel_50` with the desired board ID.

```sh
idf.py reconfigure
idf.py bmgr -b crowpanel_50
idf.py build
```

To use the board definitions directly, add `espressif/esp_board_manager: "^0.7.6"` to `main/idf_component.yml` and pass the boards directory to `bmgr`.

```sh
idf.py reconfigure
idf.py bmgr -c /path/to/crowpanel_boards/boards -b crowpanel_50
idf.py build
```

BMGR generates the configuration and selects the target from `board_info.yaml`. At runtime, `esp_board_manager_init()` initializes the display, then `lcd_backlight`. The backlight is active high on GPIO27 on the SPI boards and GPIO2 on the RGB boards. The GPIO peripheral starts low, and `lcd_backlight` drives it high after the panel initializes.

All profiles define the SPI microSD slot as `fs_sdcard`. With a card inserted, call `esp_board_device_init("fs_sdcard")` to mount it at `/sdcard`. The RGB profiles also expose the NS4168's I²S output as `audio_dac`.

## SPI LCDs

All three boards configure the shared LCD and touch SPI bus with SCLK/MOSI/MISO on GPIO14/13/12. The LCD uses GPIO15 for CS and GPIO2 for D/C. The panel reset is tied to the board reset circuit, so BMGR uses the driver's software reset. The LCD clock setting is `15999999` Hz as in the vendor's TFT_eSPI files. [2.4-inch setup](../CrowPanel_ESP32_Tutorial/File/TFT_eSPI%20Setup%20file/2.4inch/User_Setup.h), [2.8-inch setup](../CrowPanel_ESP32_Tutorial/File/TFT_eSPI%20Setup%20file/2.8inch/User_Setup.h), [3.5-inch setup](../CrowPanel_ESP32_Tutorial/File/TFT_eSPI%20Setup%20file/3.5inch/User_Setup.h)

On `crowpanel_35`, the schematic leaves the LCD's SDO pin open and connects GPIO12 to XPT2046 DOUT. The ILI9488 driver accepts native-endian RGB565 and converts it to RGB666 for SPI. Limit each bitmap submission to 6,400 pixels (20 full-width lines in portrait mode) to fit the driver's shared conversion buffer. Wait for color transfer completion before submitting the next bitmap. [ILI9488 component](https://components.espressif.com/components/atanisoft/esp_lcd_ili9488/versions/1.1.1/readme)

## XPT2046 resistive touch

BMGR initializes `lcd_touch` as a custom device on these four boards. The device acquires the board's SPI bus and registers its own chip select through ESP-IDF panel IO. [XPT2046 component](https://components.espressif.com/components/atanisoft/esp_lcd_touch_xpt2046/versions/1.0.6/readme)

| Board | SPI peripheral | CS | PENIRQ (active low) | Coordinate range |
| --- | --- | --- | --- | --- |
| `crowpanel_24`, `crowpanel_28` | `spi_lcd` (`SPI2_HOST`) | GPIO33 | GPIO36 | 240 × 320 |
| `crowpanel_35` | `spi_lcd` (`SPI2_HOST`) | GPIO33 | GPIO36 | 320 × 480 |
| `crowpanel_43` | `spi_sdcard` (`SPI2_HOST`) | GPIO0 | GPIO36 | 480 × 272 |

Selecting an XPT2046 board adds the local `crowpanel_xpt2046` component, which declares the XPT2046 driver dependency. Both component mode and `bmgr -c` make `crowpanel_xpt2046.h` available to `main` without extra include paths. Application components with explicit CMake dependencies can use `PRIV_REQUIRES crowpanel_xpt2046`.

After `esp_board_manager_init()`, fetch `lcd_touch` as a `crowpanel_xpt2046_handles_t *`. Its `touch_handle` and `io_handle` fields match the layout of BMGR's `dev_lcd_touch_handles_t`.

```c
#include "esp_board_manager.h"
#include "crowpanel_xpt2046.h"

void poll_touch(void)
{
    void *handle = NULL;
    ESP_ERROR_CHECK(esp_board_manager_get_device_handle("lcd_touch", &handle));
    const crowpanel_xpt2046_handles_t *touch = handle;
    ESP_ERROR_CHECK(esp_lcd_touch_read_data(touch->touch_handle));
}
```

Read the sampled point with the `esp_lcd_touch` coordinate API. Apply calibration and display rotation when mapping resistive touch coordinates in the UI. BMGR owns both handles and releases them when `lcd_touch` is deinitialized.

## ESP32 DAC speaker output

On `crowpanel_24`, `crowpanel_28` and `crowpanel_35`, `dac_audio` is a continuous `periph_dac` on GPIO26 (`DAC_CHANNEL_MASK_CH1`) that drives the SC8002B speaker amplifier. It defaults to 16 kHz with `DAC_DIGI_CLK_SRC_APLL`. With `init_skip: true`, the application can call `esp_board_periph_init("dac_audio")` directly when it needs the DAC.

To change the sample rate, set `continuous_cfg.freq_hz` and call `esp_board_periph_override_config()` before initialization. To leave APLL available for other peripherals, set `continuous_cfg.clk_src` to `DAC_DIGI_CLK_SRC_DEFAULT` and choose a rate of approximately 19.6 kHz or higher. [ESP-IDF DAC documentation](https://docs.espressif.com/projects/esp-idf/en/v6.0.1/esp32/api-reference/peripherals/dac.html)

```c
#include "esp_err.h"
#include "esp_board_manager.h"
#include "esp_board_periph.h"
#include "periph_dac.h"

void start_speaker(void)
{
    ESP_ERROR_CHECK(esp_board_periph_init("dac_audio"));

    void *handle = NULL;
    ESP_ERROR_CHECK(esp_board_manager_get_periph_handle("dac_audio", &handle));
    const periph_dac_handle_t *dac = handle;
    ESP_ERROR_CHECK(dac_continuous_enable(dac->continuous));
}
```

Pass `dac->continuous` to `dac_continuous_write()` with mono unsigned 8-bit PCM centered at 128. With the default `CONFIG_DAC_DMA_AUTO_16BIT_ALIGN` setting, ESP-IDF expands each sample for the ESP32 DMA format. Disable the DAC channel before deinitializing `dac_audio`.

## RGB LCDs and GT911

RGB timings follow the 4.3-inch and 5.0-inch branches of the tutorial's LovyanGFX configuration and the dedicated 7.0-inch V3.0 example. The sync idle levels and pixel clock edge follow the register writes in LovyanGFX 1.1.8. [4.3/5.0-inch RGB setup](../CrowPanel_ESP32_Tutorial/Code/V3.0/Lesson%202%20Draw%20GUI%20with%20LovyanGFX/4.3inch_5inch_7inch/Draw/gfx_conf.h), [7.0-inch RGB setup](../CrowPanel_ESP32_Tutorial/Code/7.0%20v3.0%20touch%20new%20code/10/CrowPanel_ESP32_LVGL_Demo/gfx_conf.h), [LovyanGFX ESP32-S3 RGB bus](https://github.com/lovyan03/LovyanGFX/blob/1.1.8/src/lgfx/v1/platforms/esp32s3/Bus_RGB.cpp)

GT911 shares GPIO19 (SDA) and GPIO20 (SCL) with the PCA9557. The PCA9557 uses the TCA9554 port driver's register operations for input (`0x00`), output (`0x01`) and direction (`0x03`), with the address supplied by BMGR. Its board hook drives touch reset (IO0) and INT (IO1) low for 20 ms, releases reset, waits 100 ms and returns INT to input. On the 7.0-inch board, the expander also drives IO3 high to enable TFT-3V3 before the RGB display initializes. [PCA9557 datasheet](https://www.ti.com/lit/ds/symlink/pca9557.pdf), [ESP-IDF expander port](https://github.com/espressif/esp-bsp/blob/master/components/io_expander/esp_io_expander_tca9554/esp_io_expander_tca9554.c)

After expander initialization, BMGR probes the GT911's two 8-bit address candidates, `0xBA` and `0x28`, as 7-bit addresses `0x5D` and `0x14`. The `lcd_touch` factory then creates the GT911 driver on the selected address. Use `dev_lcd_touch_handles_t` from `dev_lcd_touch.h` to access its `touch_handle`.

## Expansion headers

External sensors, switches and encoders in the tutorial connect through the expansion headers. Configure the attached hardware in the application.

All six boards passed configuration generation and a clean firmware build. Display, touch, microSD and audio operation still require hardware verification.
