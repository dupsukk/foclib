/*
 * sensor.c
 *
 *  Created on: Sep 26, 2025
 *      Author: yoont
 */


#include "../inc/sensor.h"

extern TIM_HandleTypeDef htim1;
extern SPI_HandleTypeDef hspi2;
extern ADC_HandleTypeDef hadc1;
extern DMA_HandleTypeDef hdma_adc1;


void Search_offset(Magnetic_encoder *M_encoder){
    uint16_t encoder_val=0;
    uint16_t tx = 0xFFFF;
    //대강 하나의 상에 전류를 흘리고

    TIM1->CCR1 = 100;
    TIM1->CCR2 = 0;
    TIM1->CCR3 = 0;
    HAL_Delay(100);
    GPIOA->BSRR = (uint32_t)GPIO_PIN_4 << 16U;
	HAL_SPI_TransmitReceive(&hspi2 , (uint8_t*)&tx , (uint8_t*)&encoder_val , 1 , HAL_MAX_DELAY);
    GPIOA->BSRR = GPIO_PIN_4;

    M_encoder->currunt_value =  M_encoder->currunt_value& 0x3FFF;
    TIM1->CCR1 = 0;
    TIM1->CCR2 = 0;
    TIM1->CCR3 = 0;
    //대강 인코더 값을 읽은 다음
    M_encoder->offset = encoder_val;  //저장. 인데 지금 현재로서는 이 오프셋을 사용하는 로직은 없음
}


void Sensor_init(Currunt_sensor* C_sen , Magnetic_encoder* M_enc){
    // 이름 그대로 인코더와 전류 센서의 초기화 
    Search_offset(M_enc);
}


void Measuer_Currunt(Currunt_sensor* current_sen){
	HAL_ADC_Start_DMA(&hadc1, (uint32_t*)current_sen->adc_values, 2);

    current_sen->sensed_currunt[0] = ((float)current_sen->adc_values[0]*3.3f/4096 - 1.65f)/current_sen->sensor_gain ;  // 이 부분은 여기보다는 ADC 완료 인터럽트에 넣을 것 
}


void Measuer_Angle(Magnetic_encoder* M_enc){
    uint16_t tx = 0xFFFF;
    
    GPIOA->BSRR = (uint32_t)GPIO_PIN_4 << 16U;
	HAL_SPI_TransmitReceive(&hspi2 , (uint8_t*)&tx , (uint8_t*)&M_enc->currunt_value , 1 , 3);
    GPIOA->BSRR = GPIO_PIN_4;
    

    M_enc->currunt_value =  M_enc->currunt_value& 0x3FFF; 
    M_enc->sensed_angle = _PI_2* ((float)M_enc->currunt_value)/((float)M_enc->resolution) ; // 이거는 14비트 각도 정보를 라디안으로


}
