/*
 * foc.h
 *
 *  Created on: Sep 26, 2025
 *      Author: yoont
 */

#ifndef INC_FOC_H_
#define INC_FOC_H_

//#include "main.h"
#include "utils.h"
#include "sensor.h"
#include "motor.h"


#define SQRT3_2 0.86603f
#define SQRT3_3 0.57735f
#define SQRT3 1.73205f

#define MAX_DUTY 2000


// 보통은 FOC 함수 내에서 정의하면서 계산을 진행하지만 난 한번에 메모리를 다 잡고 갈래. 어쩌면 이게 모니터링하기엔 편할 수 있음

typedef struct{
    float Iu , Iv, Iw;
}Sensor_2_Clark;
// 센서값은 DMA해서 나오는 값을 필터링해서 아무튼 그런 녀석을 쓸 거임 읽어오면 끝. 


typedef struct{
    float Ia , Ib;
}Clark_2_Park;


typedef struct{
    float Id, Iq;
}Park_2_Controller;
// 이 두개의 각도를 필요로 하는 녀석도 맨 처음에 DMA에 쓰는 값들을 읽어오고 끝날거임


typedef struct{
    float Vq , Vd;
}Controller_2_I_Park;


typedef struct{
    float Va, Vb;
}I_Park_2_I_Clark;


typedef struct{
    float Vu, Vv, Vw;
    int Uduty, Vduty, Wduty;
}I_Clark_2_Motor;


void Clark_TF(Sensor_2_Clark *S2C , Clark_2_Park *C2P);
void I_Clark_TF(I_Park_2_I_Clark* IP2IC , I_Clark_2_Motor* IC2M);

void Park_TF(Clark_2_Park* C2P , Park_2_Controller* P2Con,  Magnetic_encoder* M_en);
void I_Park_TF(Controller_2_I_Park* Con2IP , I_Park_2_I_Clark* IP2IC ,  Magnetic_encoder* M_en);

void Get_output(I_Clark_2_Motor* IC2M , BLDC_motor* motor );

#endif /* INC_FOC_H_ */
