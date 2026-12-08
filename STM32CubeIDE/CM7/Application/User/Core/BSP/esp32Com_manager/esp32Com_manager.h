/*
 * esp32Com_manager.h
 *
 *  Created on: May 11, 2025
 *      Author: wisse
 */

#ifndef APPLICATION_USER_CORE_BSP_ESP32COM_MANAGER_ESP32COM_MANAGER_H_
#define APPLICATION_USER_CORE_BSP_ESP32COM_MANAGER_ESP32COM_MANAGER_H_

#include <stdint.h>

void init_esp32Com_manager(void);
void start_esp32Com_manager(void);

#ifdef __cplusplus
extern "C" {
#endif

uint8_t get_speed_value(void);
uint8_t get_battry_level_value(void);
uint8_t get_timedata_value(void);
#ifdef __cplusplus
}
#endif

#endif /* APPLICATION_USER_CORE_BSP_ESP32COM_MANAGER_ESP32COM_MANAGER_H_ */
