/*
 * driver.c
 *
 *  Created on: May 10, 2025
 *      Author: wisse
 */



#include "driver.h"
#include "LED_driver/led_drv.h"
#include "esp32Com/esp32Com.h"


void init_driver(void){
	init_led_driver();
	init_esp32Com();
}


