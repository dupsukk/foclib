/*
 * utils.c
 *
 *  Created on: Sep 26, 2025
 *      Author: yoont
 */


#include "foc.h"



void Clark_TF(Sensor_2_Clark *S2C , Clark_2_Park *C2P){
    //if()
    S2C->Iw = -S2C->Iu-S2C->Iv ; // u, v 값은 센서 파일에서 수정해두는거임
    
    C2P->Ia = S2C->Iu ;
    C2P->Ib = (S2C->Iv-S2C->Iw)* SQRT3_3 ;
}


void I_Clark_TF(I_Park_2_I_Clark* IP2IC , I_Clark_2_Motor* IC2M ){
    IC2M->Vu = IP2IC->Va ;
    IC2M->Vv = (-IP2IC->Va + IP2IC->Vb * SQRT3) / 2.0f ;
    IC2M->Vw = (-IP2IC->Va - IP2IC->Vb * SQRT3) / 2.0f ;
}


void Park_TF(Clark_2_Park* C2P , Park_2_Controller* P2Con,  Magnetic_encoder* M_en ){
    float cos_theta = _cos(M_en->filtered_angle);
    float sin_theta =  _sin(M_en->filtered_angle);
    P2Con->Id =  C2P->Ia * cos_theta + C2P->Ib *sin_theta ; //값들을 채워 놓을 것 
    P2Con->Iq = -C2P->Ia * sin_theta + C2P->Ib *cos_theta ;
}


void I_Park_TF(Controller_2_I_Park* Con2IP , I_Park_2_I_Clark* IP2IC ,  Magnetic_encoder* M_en){
    float cos_theta = _cos(M_en->filtered_angle);
    float sin_theta =  _sin(M_en->filtered_angle);
    IP2IC->Va = Con2IP->Vd *cos_theta - Con2IP->Vq * sin_theta ;
    IP2IC->Vb = Con2IP->Vd *sin_theta + Con2IP->Vq * cos_theta ;  // 이거 사인 코사인 계산하는 부분도 ADC 완료 인터럽트에서 계산하고 넘겨주는걸로 바꿀 것 
}


void Get_output(I_Clark_2_Motor* IC2M , BLDC_motor* motor){
    IC2M->Uduty = (int)((float)MAX_DUTY/2.0f + (float)MAX_DUTY * IC2M->Vu/(motor->power_bus_voltage));
    IC2M->Vduty = (int)((float)MAX_DUTY/2.0f + (float)MAX_DUTY * IC2M->Vv/(motor->power_bus_voltage));
    IC2M->Wduty = (int)((float)MAX_DUTY/2.0f + (float)MAX_DUTY * IC2M->Vw/(motor->power_bus_voltage));

    TIM1->CCR1 = IC2M->Uduty;
    TIM1->CCR2 = IC2M->Vduty;
    TIM1->CCR3 = IC2M->Wduty;
}
