/*
 * controller.h
 *
 *  Created on: Sep 26, 2025
 *      Author: yoont
 */

#ifndef INC_CONTROLLER_H_
#define INC_CONTROLLER_H_
//#include "main.h"
#include "foc.h"
#include "motor.h"

typedef struct{
    float refId;
    float refIq;
    float Pgain;
    float Igain;
}Controller;

void Cal_Currunt2Voltage(BLDC_motor* motor, Controller* PI , Park_2_Controller* P2C , Controller_2_I_Park* Con2IP);

#endif /* INC_CONTROLLER_H_ */
