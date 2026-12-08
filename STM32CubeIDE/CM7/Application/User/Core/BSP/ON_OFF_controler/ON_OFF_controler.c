/*
 * ON_OFF_controler.c
 *
 *  Created on: May 20, 2025
 *      Author: wisse
 */




#include "ON_OFF_controler.h"
#include "main.h"




static void __config_pin_controller(void);





void init_on_off_controller(void){
	__config_pin_controller();
}





static void __config_pin_controller(void){
	 GPIO_InitTypeDef GPIO_InitStruct = {0};
		__HAL_RCC_GPIOJ_CLK_ENABLE();



	      GPIO_InitStruct.Pin = GPIO_PIN_3;
		  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
		  GPIO_InitStruct.Pull = GPIO_NOPULL;
		  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
		  HAL_GPIO_Init(GPIOJ, &GPIO_InitStruct);

		  HAL_GPIO_WritePin(GPIOJ,GPIO_PIN_3, GPIO_PIN_RESET);
}


void ON_OFF_scotor(void){
	HAL_GPIO_TogglePin(GPIOJ, GPIO_PIN_3);
}
