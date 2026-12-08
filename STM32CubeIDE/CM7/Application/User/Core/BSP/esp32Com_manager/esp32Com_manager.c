/*
 * esp32Com_manager.c
 *
 *  Created on: May 11, 2025
 *      Author: wisse
 */


#include "esp32Com_manager.h"
#include "esp32Com/esp32Com.h"
#include "cmsis_os.h"




osThreadId_t esp32Com_task;
const osThreadAttr_t esp32ComTask_attributes = {
  .name = "esp32ComTask",
  .stack_size = 3048 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};




static void esp32Com_thread(void*parm);

void init_esp32Com_manager(void){
	;
}



void start_esp32Com_manager(void){

	esp32Com_task = osThreadNew(esp32Com_thread	, NULL, &esp32ComTask_attributes);
}




static void esp32Com_thread(void*parm){

	while(1){
		esp32Com_read();
		osDelay(1);
	}

}




uint8_t get_speed_value(void){
	return get_speed_from_queue();
}

uint8_t get_battry_level_value(void){
	return get_bat_level_from_queue();
}

uint8_t get_timedata_value(void){
	return get_timedata_from_queue();
}
