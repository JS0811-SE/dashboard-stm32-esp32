/*
 * led_manager.c
 *
 *  Created on: May 10, 2025
 *      Author: wisse
 */


#include "led_manger.h"
#include "LED_driver/led_drv.h"



void led1_toggle(void){
	toggle_led1();
}
void led2_toggle(void){
	toggle_led2();
}
