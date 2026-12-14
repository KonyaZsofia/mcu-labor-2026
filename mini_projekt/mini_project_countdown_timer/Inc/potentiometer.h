/*
 * potentiometer.h
 *
 *  Created on: Dec 5, 2026
 *      Author: ZenBook
 */

#ifndef POTENTIOMETER_H_
#define POTENTIOMETER_H_

#include "main.h"
#define MIN_TIME 5U
#define MAX_TIME 120U

uint16_t Potentiometer_ReadSeconds(ADC_HandleTypeDef *hadc);




#endif /* POTENTIOMETER_H_ */
