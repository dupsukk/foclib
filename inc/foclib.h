/*
 * foclib.h
 *
 *  Created on: Sep 26, 2025
 *      Author: yoont
 */

#ifndef INC_FOCLIB_H_
#define INC_FOCLIB_H_

//#include "main.h"
#include "foc.h"
#include "motor.h"
#include "sensor.h"
#include "controller.h"
#include "utils.h"


typedef struct {
    BLDC_motor Motor;
    Magnetic_encoder M_en;
    Currunt_sensor C_sen;
    Controller con;
    //아래의 녀석들은 초기화 할적에 의미 없는 녀석들. 
    Sensor_2_Clark S2C;
    Clark_2_Park C2P;
    Park_2_Controller P2Con;
    Controller_2_I_Park Con2IP;
    I_Park_2_I_Clark IP2IC;
    I_Clark_2_Motor IC2M;
}Focinfo;


void FOClib_init(Focinfo* focinfo);

void Run_FOC(Focinfo* focinfo);


#endif /* INC_FOCLIB_H_ */
