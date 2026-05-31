#include "lcd.h"
#include "driver/i2c.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#define I2C_MASTER_SCL_IO 9
#define I2C_MASTER_SDA_IO 8
#define I2C_MASTER_NUM I2C_NUM_0
#define I2C_MASTER_FREQ_HZ 100000
#define LCD_ADDR 0x27

#define LCD_BACKLIGHT 0x08
#define LCD_EN 0x04
#define LCD_RS 0x01

static void lcd_send_byte(uint8_t data, uint8_t flags) {
  uint8_t high = (data & 0xF0) | flags | LCD_BACKLIGHT;
  uint8_t low = ((data << 4) & 0xF0) | flags | LCD_BACKLIGHT;

  uint8_t buf[4] = {high | LCD_EN, high, low | LCD_EN, low};

  i2c_master_write_to_device(I2C_MASTER_NUM, LCD_ADDR, buf, 4,
                             pdMS_TO_TICKS(100));
  vTaskDelay(pdMS_TO_TICKS(2));
}

// Sends a single nibble — used only during init while LCD is in 8-bit mode.
// lcd_send_byte always sends two nibbles, which is wrong during the reset
// sequence where each nibble must be a separate command with its own delay.
static void lcd_send_nibble(uint8_t nibble) {
  uint8_t byte = ((nibble & 0x0F) << 4) | LCD_BACKLIGHT;
  uint8_t buf[2] = {byte | LCD_EN, byte & ~LCD_EN};
  i2c_master_write_to_device(I2C_MASTER_NUM, LCD_ADDR, buf, 2,
                             pdMS_TO_TICKS(100));
}

static void lcd_cmd(uint8_t cmd) { lcd_send_byte(cmd, 0x00); }
static void lcd_data(uint8_t c) { lcd_send_byte(c, LCD_RS); }

void lcd_init(void) {
  vTaskDelay(pdMS_TO_TICKS(50));

  // HD44780 reset sequence: three 0x30 nibbles with mandatory delays,
  // then 0x20 to switch to 4-bit mode. Each nibble must be sent separately
  // — the first two require >4.1ms between them per the datasheet.
  lcd_send_nibble(0x3);
  vTaskDelay(pdMS_TO_TICKS(5));
  lcd_send_nibble(0x3);
  vTaskDelay(pdMS_TO_TICKS(1));
  lcd_send_nibble(0x3);
  vTaskDelay(pdMS_TO_TICKS(1));
  lcd_send_nibble(0x2);
  vTaskDelay(pdMS_TO_TICKS(1));

  lcd_cmd(0x28);                // 4-bit, 2 lines, 5x8 font
  vTaskDelay(pdMS_TO_TICKS(1));
  lcd_cmd(0x0C);                // display on, cursor off
  vTaskDelay(pdMS_TO_TICKS(1));
  lcd_cmd(0x01);                // clear display
  vTaskDelay(pdMS_TO_TICKS(10)); // clear takes up to 1.52ms; be generous
  lcd_cmd(0x06);                // entry mode: increment, no shift
  vTaskDelay(pdMS_TO_TICKS(1));
}

void lcd_set_cursor(uint8_t col, uint8_t row) {
  uint8_t row_offsets[] = {0x00, 0x40};
  lcd_cmd(0x80 | (col + row_offsets[row]));
}

void lcd_print(const char *str) {
  while (*str) {
    lcd_data(*str++);
  }
}

void i2c_scan(void) {
  i2c_config_t conf = {
      .mode = I2C_MODE_MASTER,
      .sda_io_num = 8,
      .scl_io_num = 9,
      .sda_pullup_en = GPIO_PULLUP_ENABLE,
      .scl_pullup_en = GPIO_PULLUP_ENABLE,
      .master.clk_speed = 100000,
  };
  i2c_param_config(I2C_NUM_0, &conf);
  i2c_driver_install(I2C_NUM_0, conf.mode, 0, 0, 0);

  for (uint8_t addr = 1; addr < 127; addr++) {
    i2c_cmd_handle_t cmd = i2c_cmd_link_create();
    i2c_master_start(cmd);
    i2c_master_write_byte(cmd, (addr << 1) | I2C_MASTER_WRITE, true);
    i2c_master_stop(cmd);
    esp_err_t ret = i2c_master_cmd_begin(I2C_NUM_0, cmd, pdMS_TO_TICKS(50));
    i2c_cmd_link_delete(cmd);
    if (ret == ESP_OK) {
      ESP_LOGI("I2C_SCAN", "Found device at 0x%02X", addr);
    }
  }
}