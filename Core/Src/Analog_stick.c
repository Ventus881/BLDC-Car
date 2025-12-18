/*
 * Analog_stick.c
 *
 *  Created on: Nov 25, 2025
 *      Author: Ventu
 */

#include "Analog_stick.h"

uint16_t min_max(uint16_t out_min, uint16_t out_max, uint16_t adc_val, uint16_t adc_max)
{
    if (adc_val > adc_max) adc_val = adc_max;

    return out_min + ((adc_val * (out_max - out_min)) / adc_max);
}

uint16_t map_joystick(uint16_t adc_value)
{
	uint16_t mid = 2040;
    uint16_t adcMax = 4095;
    uint16_t range = 499;

    if (adc_value > mid)
    {
        // zakres 2040..4095 → 0..999
        return (uint16_t)((adc_value - mid) * range / (adcMax - mid));
    }
    else if (adc_value < mid)
    {
        // zakres 2040..0 → 0..999
        return (uint16_t)((mid - adc_value) * range / mid);
    }
    else
    {
        return 0;
    }
}

uint16_t mean_adc(uint16_t adc_value[][2], uint16_t samples, Adc_t channel)
{
	uint32_t tmp = 0;
	for(uint8_t i = 0; i < samples; i++)
	{
		tmp += adc_value[i][channel];
	}
	return (tmp / samples);
}
