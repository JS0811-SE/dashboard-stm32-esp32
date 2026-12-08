/*
 * led_driver.c
 *
 *  Created on: May 10, 2025
 *      Author: wisse
 */




#include "main.h"

#include "led_drv.h"
#include "stm32h7xx_hal_gpio.h"


#define LED1_Pin GPIO_PIN_4
#define LED1_GPIO_Port GPIOJ

#define LED2_Pin GPIO_PIN_5
#define LED2_GPIO_Port GPIOJ


void init_led_driver(void){

	 GPIO_InitTypeDef GPIO_InitStruct = {0};
	__HAL_RCC_GPIOJ_CLK_ENABLE();



      GPIO_InitStruct.Pin = LED2_Pin|LED1_Pin;
	  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
	  GPIO_InitStruct.Pull = GPIO_NOPULL;
	  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
	  HAL_GPIO_Init(GPIOJ, &GPIO_InitStruct);

	  HAL_GPIO_WritePin(GPIOJ,LED1_Pin|LED2_Pin, GPIO_PIN_RESET);


}



void toggle_led1(void){
	HAL_GPIO_TogglePin(LED1_GPIO_Port, LED1_Pin);
}

void toggle_led2(void){
	HAL_GPIO_TogglePin(LED2_GPIO_Port, LED2_Pin);
}
