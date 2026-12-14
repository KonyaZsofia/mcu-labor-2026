/*
 * potentiometer.c
 *
 *  Created on: Dec 5, 2026
 *      Author: ZenBook
 */

#include "potentiometer.h"

#define ADC_MAX_VALUE 4095U
#define ADC_SAMPLES 25U

uint16_t Potentiometer_ReadSeconds(ADC_HandleTypeDef *hadc)
{
	uint32_t sum = 0;
	uint32_t avg = 0;
	uint8_t valid_samples = 0;
	static uint16_t last_time = MIN_TIME;

	for (uint8_t i = 0; i < ADC_SAMPLES; i++)
	{
		if(HAL_ADC_Start(hadc) == HAL_OK)
		{
			if (HAL_ADC_PollForConversion(hadc, 10) == HAL_OK)
			{
				sum+= HAL_ADC_GetValue(hadc);
				valid_samples++;
			}
			HAL_ADC_Stop(hadc);
		}
	}

	if(valid_samples > 0)
	{
		avg = sum / valid_samples;
		last_time = MIN_TIME + (avg * (MAX_TIME - MIN_TIME)
				+ ADC_MAX_VALUE / 2U) / ADC_MAX_VALUE;
	}

	return last_time;
}
