/*
 * esp32Com_uart_IT.c
 *
 *  Created on: May 11, 2025
 *      Author: wisse
 */

#include "main.h"
#include "esp32Com.h"



void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart){

	if(huart->Instance == UART8){
		if(dataRecivedNot_NULL()){
			PUSH_data_recived_from_esp32Com();
			esp32Com_read();

		}
	}
}
