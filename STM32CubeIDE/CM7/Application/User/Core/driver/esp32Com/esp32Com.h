/*
 * esp32Com.h
 *
 *  Created on: May 11, 2025
 *      Author: wisse
 */

#ifndef APPLICATION_USER_CORE_DRIVER_ESP32COM_ESP32COM_H_
#define APPLICATION_USER_CORE_DRIVER_ESP32COM_ESP32COM_H_

#include <stdbool.h>
#include <stdint.h>

void init_esp32Com(void);
void esp32Com_read(void);

bool dataRecivedNot_NULL(void);
void PUSH_data_recived_from_esp32Com(void);
uint8_t get_timedata_from_queue(void);
uint8_t get_speed_from_queue(void);
uint8_t get_bat_level_from_queue(void);


#endif /* APPLICATION_USER_CORE_DRIVER_ESP32COM_ESP32COM_H_ */
