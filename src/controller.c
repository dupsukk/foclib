/*
 * controller.c
 *
 *  Created on: Sep 26, 2025
 *      Author: yoont
 */


#include "../inc/controller.h"


void Cal_Currunt2Voltage(BLDC_motor* motor, Controller* PI , Park_2_Controller* P2C , Controller_2_I_Park* Con2IP){
    float iderror = PI->refId - P2C->Id;
    float iqerror = PI->refIq - P2C->Iq;

    Con2IP->Vd = PI->Pgain *iderror* motor->phase_resistance;  // 지금은 p만 써보자
    Con2IP->Vq = PI->Pgain *iqerror* motor->phase_resistance;  
}