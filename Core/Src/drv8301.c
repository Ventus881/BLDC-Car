/*
 * drv8301.c
 *
 *  Created on: Nov 25, 2025
 *      Author: Ventu
 */

#include "drv8301.h"

#define CS_LOW		HAL_GPIO_WritePin(DRV8301_CS_GPIO_Port, DRV8301_CS_Pin, GPIO_PIN_RESET)
#define CS_HIGH		HAL_GPIO_WritePin(DRV8301_CS_GPIO_Port, DRV8301_CS_Pin, GPIO_PIN_SET)

#define TIM_CCR(tim, channel) (*((__IO uint32_t*)&((tim)->CCR1) + (channel)))

Status_t DRV8301_Read(DRV8301_HandleTypeDef *hdrv8301, uint8_t address)
{
	CS_LOW;
	HAL_SPI_TransmitReceive(hdrv8301->SPI_Handle, (uint8_t*)(READ_DATA << 15 | address << 11), (uint8_t*)&hdrv8301->device_faults, 4, 100);
	CS_HIGH;

	return Ok;
}

Status_t DRV8301_ChannelAConfig(DRV8301_HandleTypeDef *hdrv8301, TIM_HandleTypeDef *htim, uint32_t tim_channel)
{
	hdrv8301->Motor_Handle->Timer_Phase_A = htim;
	hdrv8301->Motor_Handle->Channel_A = tim_channel;
	return Ok;
}

Status_t DRV8301_ChannelBConfig(DRV8301_HandleTypeDef *hdrv8301, TIM_HandleTypeDef *htim, uint32_t tim_channel)
{
	hdrv8301->Motor_Handle->Timer_Phase_B = htim;
	hdrv8301->Motor_Handle->Channel_B = tim_channel;
	return Ok;
}

Status_t DRV8301_ChannelCConfig(DRV8301_HandleTypeDef *hdrv8301, TIM_HandleTypeDef *htim, uint32_t tim_channel)
{
	hdrv8301->Motor_Handle->Timer_Phase_C = htim;
	hdrv8301->Motor_Handle->Channel_C = tim_channel;
	return Ok;
}

Status_t DRV8301_ChangeDirection(DRV8301_HandleTypeDef *hdrv8301)
{
	if(hdrv8301->Motor_Handle->direction == FORWARD && !(hdrv8301->Motor_Handle->dir_flag))
	{
		// Turn off trigger mode before modyfing TS bits to avoid wrong edge detection at the transition
		hdrv8301->Motor_Handle->Timer_Phase_B->Instance->SMCR &= ~(7 << 0);
		hdrv8301->Motor_Handle->Timer_Phase_C->Instance->SMCR &= ~(7 << 0);

		// Change Tim2 as phase V (ITR0 = TS=0x00)
		hdrv8301->Motor_Handle->Timer_Phase_B->Instance->SMCR &= ~(7 << 4);
		//Change Tim3 as phase W (ITR1 = TS=0x01)
		hdrv8301->Motor_Handle->Timer_Phase_C->Instance->SMCR |= (1 << 4);

		// Turn on trigger mode
		hdrv8301->Motor_Handle->Timer_Phase_B->Instance->SMCR |= (6 << 0);
		hdrv8301->Motor_Handle->Timer_Phase_C->Instance->SMCR |= (6 << 0);

		hdrv8301->Motor_Handle->dir_flag = 1;
	}
	else if(hdrv8301->Motor_Handle->direction == REVERSE && hdrv8301->Motor_Handle->dir_flag)
	{
		// Turn off trigger mode before modyfing TS bits to avoid wrong edge detection at the transition
		hdrv8301->Motor_Handle->Timer_Phase_B->Instance->SMCR &= ~(7 << 0);
		hdrv8301->Motor_Handle->Timer_Phase_C->Instance->SMCR &= ~(7 << 0);

		// Change Tim2 as phase W (ITR2 = TS=0x02)
		hdrv8301->Motor_Handle->Timer_Phase_B->Instance->SMCR |= (2 << 4);
		//Change Tim3 as phase V (ITR0 = TS=0x00)
		hdrv8301->Motor_Handle->Timer_Phase_C->Instance->SMCR &= ~(7 << 4);

		// Turn on trigger mode
		hdrv8301->Motor_Handle->Timer_Phase_B->Instance->SMCR |= (6 << 0);
		hdrv8301->Motor_Handle->Timer_Phase_C->Instance->SMCR |= (6 << 0);

		hdrv8301->Motor_Handle->dir_flag = 0;
	}
	return Ok;
}

Status_t DRV8301_ChangeSpeed(DRV8301_HandleTypeDef *hdrv8301)
{
	TIM_TypeDef *t1 = hdrv8301->Motor_Handle->Timer_Phase_A->Instance;
	TIM_TypeDef *t2 = hdrv8301->Motor_Handle->Timer_Phase_B->Instance;
	TIM_TypeDef *t3 = hdrv8301->Motor_Handle->Timer_Phase_C->Instance;

	TIM_CCR(t1, hdrv8301->Motor_Handle->Channel_A) = hdrv8301->Motor_Handle->speed;
	TIM_CCR(t2, hdrv8301->Motor_Handle->Channel_B) = hdrv8301->Motor_Handle->speed;
	TIM_CCR(t3, hdrv8301->Motor_Handle->Channel_C) = hdrv8301->Motor_Handle->speed;

	return Ok;
}

Status_t DRV8301_ControlMotor(DRV8301_HandleTypeDef *hdrv8301, uint16_t speed)
{
	if(speed > 2050)
	{
		hdrv8301->Motor_Handle->direction = FORWARD;
		hdrv8301->Motor_Handle->speed = map_joystick(speed);
	}
	else if(speed < 2020)
	{
		hdrv8301->Motor_Handle->direction = REVERSE;
		hdrv8301->Motor_Handle->speed = map_joystick(speed);
	}
	else
	{
		hdrv8301->Motor_Handle->direction = FORWARD;
		hdrv8301->Motor_Handle->speed = map_joystick(speed);
	}

	DRV8301_ChangeDirection(hdrv8301);
	DRV8301_ChangeSpeed(hdrv8301);

	return Ok;
}

Status_t DRV8301_Init(DRV8301_HandleTypeDef *hdrv8301, SPI_HandleTypeDef *hspi, Motor_HandleTypeDef *hmotor)
{
	uint16_t control_reg_1 = 0;
	uint16_t control_reg_2 = 0;

	HAL_GPIO_WritePin(DRV8301_EN_GATE_GPIO_Port, DRV8301_EN_GATE_Pin, GPIO_PIN_SET);
	HAL_Delay(1);

//	HAL_StatusTypeDef status;
	hdrv8301->SPI_Handle = hspi;
	hdrv8301->Motor_Handle = hmotor;
	control_reg_1 = (WRITE_DATA | CONTROL_REGISTER_1 | GATE_CURRENT_025 | GATE_RESET_NORMAL_MODE | PWM_MODE3 | OCP_DISABLED);
	control_reg_2 = (WRITE_DATA | CONTROL_REGISTER_2 | OCTW_REPORT_OTOC | GAIN_10 | DC_CAL_CH1_CONNECT | DC_CAL_CH2_CONNECT | OC_TOFF_CYCLE_BY_CYCLE);

	hdrv8301->DRV8301_Conf = (control_reg_1 | control_reg_2);


	CS_LOW;
	HAL_SPI_Transmit(hdrv8301->SPI_Handle, (uint8_t*)&control_reg_1, 1, 100);
	CS_HIGH;


	CS_LOW;
	HAL_SPI_Transmit(hdrv8301->SPI_Handle, (uint8_t*)&control_reg_2, 1, 100);
	CS_HIGH;

//	if(status == HAL_OK)
//	{
		return Ok;
//	}
//	else
//	{
//		return Error;
//	}
}

uint16_t ReadStatus(DRV8301_HandleTypeDef *hdrv8301, uint16_t reg)
{
	HAL_StatusTypeDef sts;
	uint16_t status = 0;
	uint16_t command = (READ_DATA | reg);
	CS_LOW;
	HAL_SPI_Transmit(hdrv8301->SPI_Handle, (uint8_t*)&command, 1, 1000);
	sts = HAL_SPI_Receive(hdrv8301->SPI_Handle, (uint8_t*)&status, 1, 1000);
//	HAL_SPI_TransmitReceive(hdrv8301->SPI_Handle, (uint8_t*)&command, (uint8_t*)&status, 1, 100);
	CS_HIGH;
	return status;
}

Status_t GetStatus(GPIO_TypeDef* GPIOx, uint16_t GPIO_Pin)
{
	return HAL_GPIO_ReadPin(GPIOx, GPIO_Pin);
}
