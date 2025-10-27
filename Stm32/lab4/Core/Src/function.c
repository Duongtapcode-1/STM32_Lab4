/*
 * function.c
 *
 *  Created on: Oct 27, 2025
 *      Author: Duong Nguyen
 */


#include "function.h"
#include "main.h"

void ledTestRED1(){
	HAL_GPIO_TogglePin(GPIOA, LED_1_Pin);
}

void ledTestRED2(){
	HAL_GPIO_TogglePin(GPIOA, LED_2_Pin);
}

void ledTestRED3(){
	HAL_GPIO_TogglePin(GPIOA, LED_RED_Pin);
}

void ledTestRED4(){
	HAL_GPIO_TogglePin(GPIOA,LED_3_Pin);
}

void ledTestRED5(){
	HAL_GPIO_TogglePin(GPIOA, LED_4_Pin);
}
void oneShot(){
	HAL_GPIO_TogglePin(GPIOA, oneShot_Led_Pin);
}
