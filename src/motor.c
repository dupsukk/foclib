/*
 * motor.c
 *
 *  Created on: Sep 26, 2025
 *      Author: yoont
 */


#include "../inc/motor.h"

extern TIM_HandleTypeDef htim1;


void Motor_init(BLDC_motor* bldcmotor){
    if(bldcmotor->phase_resistance == 0){
        //HAL_UART_Transmit(&huart2 , (uint8_t*)"error: phase resistance is 0\n\r" , strlen("error: phase resistance is 0\n\r" ), HAL_MAX_DELAY);
        while (1){}
    }
    
    HAL_TIM_PWM_Start(&htim1, TIM_CHANNEL_1); // Phase U
    HAL_TIM_PWM_Start(&htim1, TIM_CHANNEL_2); // Phase V
    HAL_TIM_PWM_Start(&htim1, TIM_CHANNEL_3); // Phase W

    bldcmotor->max_phase_currunt = bldcmotor->power_bus_voltage/bldcmotor->phase_resistance;    //PWM이 인가되는 정상상태의 인덕터라면 흐르는 전류는 저항만으로 결정됨 
    //여기서 모터를 초기화 하는건데 
}
