/*
 * BSP.c
 *
 *  Created on: May 11, 2025
 *      Author: wisse
 */




#include "BSP.h"
#include "esp32Com_manager/esp32Com_manager.h"
#include "ON_OFF_controler.h"







void init_BSP(void){
	init_esp32Com_manager();
	init_on_off_controller();
}


void BSP_start(void){
	start_esp32Com_manager();
}
