/*
 * motor.h
 *
 *  Created on: Sep 26, 2025
 *      Author: yoont
 */

#ifndef INC_MOTOR_H_
#define INC_MOTOR_H_
#include "main.h"
#include <stdint.h>
#include "utils.h"


typedef struct{
    uint8_t pole_pair;
    float phase_resistance;
    float phase_inductance;
    float power_bus_voltage;
    float max_phase_currunt;
}BLDC_motor;

void Motor_init(BLDC_motor*);

#endif /* INC_MOTOR_H_ */
