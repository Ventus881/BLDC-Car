/*
 * Analog_stick.h
 *
 *  Created on: Nov 25, 2025
 *      Author: Ventu
 */

#ifndef INC_ANALOG_STICK_H_
#define INC_ANALOG_STICK_H_

#include "main.h"
#include "drv8301.h"

uint16_t min_max(uint16_t out_min, uint16_t out_max, uint16_t adc_val, uint16_t adc_max);
uint16_t map_joystick(uint16_t adc_value);
uint16_t mean_adc(uint16_t adc_value[][2], uint16_t samples, Adc_t channel);

#endif /* INC_ANALOG_STICK_H_ */
