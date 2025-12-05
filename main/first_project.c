#include <stdio.h>
#include "esp_log.h"
#include "driver/i2c_master.h"
#include "vl53l1_platform.h"
#include "VL53L1X_api.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#define I2C_SCL   21
#define I2C_SDA   23
#define VL53L1X_ADDR 0x29

i2c_master_dev_handle_t device; 
i2c_master_bus_handle_t bus;

void initialise_i2c(){
i2c_master_bus_config_t i2c_mst_config = {
    .clk_source = I2C_CLK_SRC_DEFAULT,
    .i2c_port = 0,
    .scl_io_num = I2C_SCL,
    .sda_io_num = I2C_SDA,
    .glitch_ignore_cnt = 7,
    .flags.enable_internal_pullup = true,
};
ESP_ERROR_CHECK(i2c_new_master_bus(&i2c_mst_config, &bus));
i2c_device_config_t dev_cfg = {
    .dev_addr_length = I2C_ADDR_BIT_LEN_7,
    .device_address = VL53L1X_ADDR,
    .scl_speed_hz = 100000,
};
ESP_ERROR_CHECK(i2c_master_bus_add_device(bus, &dev_cfg, &device));
}

void app_main(void)
{
initialise_i2c();
uint16_t sensor = 0; // device handle with global variable and extern
uint8_t booted;
booted = 0;
while (booted == 0) {
    VL53L1X_BootState(sensor, &booted);
    VL53L1_WaitMs(sensor, 20);
}
ESP_LOGI("VL53", "Booted");
VL53L1X_SensorInit(sensor);
VL53L1X_StartRanging(sensor);
uint8_t ready = 0;
uint16_t distance;
while (1) {

    VL53L1X_CheckForDataReady(sensor, &ready);

    if (ready) {
        VL53L1X_GetDistance(sensor, &distance);
        ESP_LOGI("VL53", "Distance = %d mm", distance);

        VL53L1X_ClearInterrupt(sensor);
    }

    VL53L1_WaitMs(sensor, 20);   // MUST delay!!!
}
}

