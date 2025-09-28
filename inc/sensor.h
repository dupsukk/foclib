/*
 * sensor.h
 *
 *  Created on: Sep 26, 2025
 *      Author: yoont
 */

#ifndef INC_SENSOR_H_
#define INC_SENSOR_H_
#include "main.h"
#include <stdint.h>
#include "utils.h"

typedef enum {TWO_SHUNT = 2, THREE_SHUNT = 3}I_sence_type;


typedef struct{
    uint16_t resolution;
    uint16_t offset;
    uint16_t currunt_value;
    uint16_t previous_value;
    float sensed_angle;
    float filtered_angle;
}Magnetic_encoder;


typedef struct{
    float sensor_gain;
    I_sence_type sen_num; //나중에 3션트냐 2션트냐 구분할 거임
    uint16_t adc_values[2];
    float sensed_currunt[2];
    float filtered_currunt[2];
}Currunt_sensor;



void Sensor_init(Currunt_sensor* C_sen , Magnetic_encoder* M_enc);
void Search_offset(Magnetic_encoder *M_enc);

void Measuer_Currunt(Currunt_sensor* C_sen);
void Measuer_Angle(Magnetic_encoder* M_enc);   // 지금의 계획은 여기서 일단 DMA호출만. 필터링은 콜백함수에서 하는 거임

#endif /* INC_SENSOR_H_ */
