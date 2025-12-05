/**
  *
  * Copyright (c) 2023 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */

#include "vl53l1_platform.h"
#include "driver/i2c_master.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include <string.h>
#include <time.h>
#include <math.h>

extern i2c_master_dev_handle_t device;

int8_t VL53L1_WriteMulti( uint16_t dev, uint16_t index, uint8_t *pdata, uint32_t count) {
	uint8_t status = 255;
	// high and low address bytes, extract last 8 bits for high shift to right by 8 first
	(void)dev; //very important for such cases
	i2c_master_transmit_multi_buffer_info_t buffers[2];
	uint8_t  register_address[2];
	register_address[0] = (index>>8) & 0xFF;
	register_address[1] = index & 0xFF;
	buffers[0].write_buffer = register_address;
	buffers[0].buffer_size = 2;
	buffers[1].write_buffer = pdata;
	buffers[1].buffer_size = count;
	//buffers is multi buffer with 2 8 bit adresses and 1 8 bit data
	esp_err_t err = i2c_master_multi_buffer_transmit(
                        device,
                        buffers,
                        2,
                        -1);
	if (err != ESP_OK) return -1;
	/* To be filled by customer. Return 0 if OK */
	/* Warning : For big endian platforms, fields 'RegisterAdress' and 'value' need to be swapped. */
	return 0;
}
 // count is how many bytes of data i want to receive or send
int8_t VL53L1_ReadMulti(uint16_t dev, uint16_t index, uint8_t *pdata, uint32_t count){
	uint8_t status = 255;
	(void) dev;
	uint8_t  register_address[2];
	register_address[0] = (index>>8) & 0xFF;
	register_address[1] = index & 0xFF;

	esp_err_t err = i2c_master_transmit(device, register_address, 2, -1);
	if (err != ESP_OK)
        return -1;
/* To be filled by customer. Return 0 if OK */
	/* Warning : For big endian platforms, fields 'RegisterAdress' and 'value' need to be swapped. */
	err = i2c_master_receive(device, pdata, count, -1);
	if (err != ESP_OK)
        return -1;

    return 0;   // SUCCESS
}

int8_t VL53L1_WrByte(uint16_t dev, uint16_t index, uint8_t data) {
	return VL53L1_WriteMulti(dev, index, &data, 1);
}

int8_t VL53L1_WrWord(uint16_t dev, uint16_t index, uint16_t data) {
	uint8_t buffer[2];
    buffer[0] = (data >> 8) & 0xFF;   // MSB first (big endian)
    buffer[1] = data & 0xFF;          // LSB

    return VL53L1_WriteMulti(dev, index, buffer, 2);
}

int8_t VL53L1_WrDWord(uint16_t dev, uint16_t index, uint32_t data) {
	uint8_t status = 255;
	
	/* To be filled by customer. Return 0 if OK */
	/* Warning : For big endian platforms, fields 'RegisterAdress' and 'value' need to be swapped. */
	
	return status;
}

int8_t VL53L1_RdByte(uint16_t dev, uint16_t index, uint8_t *data) {
	uint8_t status = 255;
	return VL53L1_ReadMulti(dev, index, data, 1);	
}

int8_t VL53L1_RdWord(uint16_t dev, uint16_t index, uint16_t *data) {
	uint8_t status = 255;
	uint8_t buf[2];   // buffer to store 2 bytes
    // Read 2 bytes using ReadMulti
    VL53L1_ReadMulti(dev, index, buf, 2);
    // Combine bytes (big-endian → high byte first)
    *data = ((uint16_t)buf[0] << 8) | buf[1];
	return 0;   // SUCCESS
}

int8_t VL53L1_RdDWord(uint16_t dev, uint16_t index, uint32_t *data) {
	uint8_t status = 255;
	
	/* To be filled by customer. Return 0 if OK */
	/* Warning : For big endian platforms, fields 'RegisterAdress' and 'value' need to be swapped. */
	
	return status;
}

int8_t VL53L1_WaitMs(uint16_t dev, int32_t wait_ms){
	uint8_t status = 255;
	(void)dev;  // unused
    // FreeRTOS function: delay for given milliseconds
    vTaskDelay(pdMS_TO_TICKS(wait_ms));
    return 0;   // success	
}
