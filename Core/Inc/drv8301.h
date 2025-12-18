/*
 * drv8301.h
 *
 *  Created on: Nov 25, 2025
 *      Author: Ventu
 */

#include "main.h"
#include "Analog_stick.h"

#ifndef INC_DRV8301_H_
#define INC_DRV8301_H_

/* *---------------- User Config ----------------* */
#define GATE_CURRENT 			GATE_CURRENT_07
#define GATE_RESET				GATE_RESET_NORMAL_MODE
#define PWM_MODE				PWM_MODE3
#define OCP						OCP_CURRENT_LIMIT
#define X						1
#define OCTW_REPORT				OCTW_REPORT_OTOC
#define GAIN					GAIN_10
#define DC_CAL_CH1				DC_CAL_CH1_CONNECT
#define DC_CAL_CH2				DC_CAL_CH2_CONNECT
#define OC_TOFF					OC_TOFF_CYCLE_BY_CYCLE

//uint16_t TAB[32] = {60, 68, 76, 86, 97, 109, 123, 138, 155, 175, 197, 222, 250, 282, 317, 358, 403, 454, 511, 576, 648, 730, 822, 926, 1043, 1175, 1324, 1491, 1679, 1892, 2131, 2400};

#define WRITE_DATA (0x00 << 15)
#define READ_DATA (0x01 << 15)

// Address
#define STATUS_REGISTER_1 		(0x00 << 11)
#define STATUS_REGISTER_2 		(0x01 << 11)
#define CONTROL_REGISTER_1		(0x02 << 11)
#define CONTROL_REGISTER_2		(0x03 << 11)

// Control register 1
#define GATE_CURRENT_17 		(0x00 << 0)
#define GATE_CURRENT_07			(0x01 << 0)
#define GATE_CURRENT_025		(0x02 << 0)
#define GATE_RESET_NORMAL_MODE	(0x00 << 2)
#define GATE_RESET_RESET_DRIVER	(0x01 << 2)
#define PWM_MODE6				(0x00 << 3)
#define PWM_MODE3				(0x01 << 3)
#define OCP_CURRENT_LIMIT		(0x00 << 4)
#define OCP_LATCH_SHUT_DOWN		(0x01 << 4)
#define OCP_REPORT_ONLY			(0x02 << 4)
#define OCP_DISABLED			(0x03 << 4)
//#define OC_ADJ_SET(X)			(TAB[(X)])

// Control register 2
#define OCTW_REPORT_OTOC		(0x00 << 0)
#define OCTW_REPORT_OT			(0x01 << 0)
#define OCTW_REPORT_OC			(0x02 << 0)
#define GAIN_10					(0x00 << 2)
#define GAIN_20					(0x01 << 2)
#define GAIN_40					(0x02 << 2)
#define GAIN_80					(0x03 << 2)
#define DC_CAL_CH1_CONNECT		(0x00 << 4)
#define DC_CAL_CH1_SHORT		(0x10 << 4)
#define DC_CAL_CH2_CONNECT		(0x00 << 5)
#define DC_CAL_CH2_SHORT		(0x10 << 5)
#define OC_TOFF_CYCLE_BY_CYCLE	(0x00 << 6)
#define OC_TOFF_TIME_CONTROL	(0x01 << 6)

typedef enum
{
	Ok = 0,
	Error = 1
}Status_t;

typedef enum
{
	FORWARD = 0,
	REVERSE = 1
}Direction_t;

typedef enum
{
	JOYSTICK_X = 0,
	JOYSTICK_Y = 1
}Adc_t;

typedef struct
{
	Direction_t direction;
	uint16_t speed;
	uint8_t dir_flag;

	// Channels for corresponding phases
	uint32_t Channel_A;
	uint32_t Channel_B;
	uint32_t Channel_C;

	// Timers for corresponding phases
	TIM_HandleTypeDef *Timer_Phase_A;
	TIM_HandleTypeDef *Timer_Phase_B;
	TIM_HandleTypeDef *Timer_Phase_C;
}Motor_HandleTypeDef;

typedef struct
{
	// inputs
	Status_t nFault;
	Status_t nOCTW;
	Status_t PWRGD;

	// outputs
	uint8_t EN_GATE;
	uint8_t DC_CAL; // Mogę zmienić stan przez spi

	uint16_t device_faults;

	// config
	uint32_t DRV8301_Conf;
	SPI_HandleTypeDef *SPI_Handle;
	Motor_HandleTypeDef *Motor_Handle;

}DRV8301_HandleTypeDef;

Status_t DRV8301_ChannelAConfig(DRV8301_HandleTypeDef *hdrv8301, TIM_HandleTypeDef *htim, uint32_t tim_channel);
Status_t DRV8301_ChannelBConfig(DRV8301_HandleTypeDef *hdrv8301, TIM_HandleTypeDef *htim, uint32_t tim_channel);
Status_t DRV8301_ChannelCConfig(DRV8301_HandleTypeDef *hdrv8301, TIM_HandleTypeDef *htim, uint32_t tim_channel);
Status_t DRV8301_ChangeDirection(DRV8301_HandleTypeDef *hdrv8301);
Status_t DRV8301_ChangeSpeed(DRV8301_HandleTypeDef *hdrv8301);
Status_t DRV8301_ControlMotor(DRV8301_HandleTypeDef *hdrv8301, uint16_t speed);

Status_t DRV8301_Init(DRV8301_HandleTypeDef *hdrv8301, SPI_HandleTypeDef *hspi, Motor_HandleTypeDef *hmotor);
uint16_t ReadStatus(DRV8301_HandleTypeDef *hdrv8301, uint16_t reg);

#endif /* INC_DRV8301_H_ */
