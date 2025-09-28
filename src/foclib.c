/*
 * foclib.c
 *
 *  Created on: Sep 26, 2025
 *      Author: yoont
 */

 #include "foclib.h"

 void FOClib_init(Focinfo* focinfo){

    Motor_init(&focinfo->Motor);

    Sensor_init(&focinfo->C_sen , &focinfo->M_en);
}

void Run_FOC(Focinfo* focinfo){
    Measuer_Angle(&focinfo->M_en);
    Measuer_Currunt(&focinfo->C_sen);

    //여기서 각도로 변환 해야 함 
    focinfo->M_en.sensed_angle = focinfo->M_en.sensed_angle *(float)focinfo->Motor.pole_pair;

    LPF(&focinfo->M_en.sensed_angle , &focinfo->M_en.filtered_angle , 0.5);              //알파값 계산요망
    LPF(&focinfo->C_sen.sensed_currunt[0] , &focinfo->C_sen.filtered_currunt[0] , 0.1);
    LPF(&focinfo->C_sen.sensed_currunt[1] , &focinfo->C_sen.filtered_currunt[1] , 0.1);   //이 부분도 ADC 완료 인터럽트에 넣을 수 있을 것임

    Clark_TF(&focinfo->S2C , &focinfo->C2P);
    Park_TF(&focinfo->C2P , &focinfo->P2Con , &focinfo->M_en);
    Cal_Currunt2Voltage(&focinfo->Motor ,&focinfo->con , &focinfo->P2Con , &focinfo->Con2IP);
    I_Park_TF(&focinfo->Con2IP , &focinfo->IP2IC , &focinfo->M_en);
    I_Clark_TF(&focinfo->IP2IC , &focinfo->IC2M);

    Get_output(&focinfo->IC2M , &focinfo->Motor);
}
