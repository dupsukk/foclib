/*
 * utils.h
 *
 *  Created on: Sep 26, 2025
 *      Author: yoont
 */

#ifndef INC_UTILS_H_
#define INC_UTILS_H_
//#include "main.h"
#include <stdint.h>


#define _PI_2 1.57079632679f
#define _PI   3.14159265359f
#define _2PI  6.28318530718f


void LPF(const float* currunt_val, float* filtered_val , float cuttoff);     // 어디서 컷 할지도 넣어야 하나

float _sin(float a);
float _cos(float a);

#endif /* INC_UTILS_H_ */
