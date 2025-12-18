/*
 * nrf24l01.h
 *
 *  Created on: Nov 25, 2025
 *      Author: Ventu
 */

#ifndef INC_NRF24L01_H_
#define INC_NRF24L01_H_

#include "main.h"

// Command set
#define NRF24L01_R_REGISTER				0x00
#define NRF24L01_W_REGISTER				0x20
#define NRF24L01_R_RX_PAYLOAD			0x61
#define NRF24L01_W_TX_PAYLOAD			0xA0
#define NRF24L01_FLUSH_TX				0xE1
#define NRF24L01_FLUSH_RX				0xE2
#define NRF24L01_REUSE_TX_PL			0xE3
#define NRF24L01_R_RX_PL_WIDTH			0x60
#define NRF24L01_W_ACK_PAYLOAD			0xA8
#define NRF24L01_W_TX_PAYLOAD_NO_ACK	0xB0
#define NRF24L01_NOP					0xFF

// Configuration register
#define NRF24L01_CONFIG					0x00
#define RX_DR_MASK						6
#define RX_DR_ON						(0 << RX_DR_MASK)
#define RX_DR_OFF						(1 << RX_DR_MASK)
#define TX_DS_MASK						5
#define TX_DS_ON						(0 << TX_DS_MASK)
#define TX_DS_OFF						(1 << TX_DS_MASK)
#define MAX_RT_MASK						4
#define MAX_RT_ON						(0 << MAX_RT_MASK)
#define MAX_RT_OFF						(1 << MAX_RT_MASK)
#define CRCO							2
#define CRC_1B							(0 << CRC)
#define CRC_2B							(1 << CRC)
#define PWR_UP							1
#define PWR_UP_ON						(1 << PWR_UP)
#define PWR_UP_OFF						(0 << PWR_UP)
#define PRIM_RX							0
#define PRIM_RX_PRX						(1 << PRIM_RX)
#define PRIM_RX_PTX						(0 << PRIM_RX)

// Enhanced ShockBurst register
#define NRF24L01_EN_AA					0x01
#define ENAA_P5							5
#define ENAA_P5_ON						(1 << ENAA_P5)
#define ENAA_P5_OFF						(0 << ENAA_P5)
#define ENAA_P4							4
#define ENAA_P4_ON						(1 << ENAA_P4)
#define ENAA_P4_OFF						(0 << ENAA_P4)
#define ENAA_P3							3
#define ENAA_P3_ON						(1 << ENAA_P3)
#define ENAA_P3_OFF						(0 << ENAA_P3)
#define ENAA_P2							2
#define ENAA_P2_ON						(1 << ENAA_P2)
#define ENAA_P2_OFF						(0 << ENAA_P2)
#define ENAA_P1							1
#define ENAA_P1_ON						(1 << ENAA_P1)
#define ENAA_P1_OFF						(0 << ENAA_P1)
#define ENAA_P0							0
#define ENAA_P0_ON						(1 << ENAA_P0)
#define ENAA_P0_OFF						(0 << ENAA_P0)

// Enabled RX Addresses register
#define NRF24L01_EN_RXADDR				0x02
#define ERX_P5							5
#define ERX_P5_ON						(1 << ERX_P5)
#define ERX_P5_OFF						(0 << ERX_P5)
#define ERX_P4							4
#define ERX_P4_ON						(1 << ERX_P4)
#define ERX_P4_OFF						(0 << ERX_P4)
#define ERX_P3							3
#define ERX_P3_ON						(1 << ERX_P3)
#define ERX_P3_OFF						(0 << ERX_P3)
#define ERX_P2							2
#define ERX_P2_ON						(1 << ERX_P2)
#define ERX_P2_OFF						(0 << ERX_P2)
#define ERX_P1							1
#define ERX_P1_ON						(1 << ERX_P1)
#define ERX_P1_OFF						(0 << ERX_P1)
#define ERX_P0							0
#define ERX_P0_ON						(1 << ERX_P0)
#define ERX_P0_OFF						(0 << ERX_P0)

// Setup of Addresses Widths register
#define NRF24L01_SETUP_AW				0x03
#define AW								0x03
#define AW_3bytes						(1 & AW)
#define AW_4bytes						(2 & AW)
#define AW_5bytes						(3 & AW)

// Setup of Automatic Retransmission
#define NRF24L01_SETUP_RETR				0x04
#define ARD								4	// Read/Write
#define ARD_250us						(0 << ARD)
#define ARD_500us						(1 << ARD)
#define ARD_750us						(2 << ARD)
#define ARD_1000us						(3 << ARD)
#define ARD_1250us						(4 << ARD)
#define ARD_1500us						(5 << ARD)
#define ARD_1750us						(6 << ARD)
#define ARD_2000us						(7 << ARD)
#define ARD_2250us						(8 << ARD)
#define ARD_2500us						(9 << ARD)
#define ARD_2750us						(10 << ARD)
#define ARD_3000us						(11 << ARD)
#define ARD_3250us						(12 << ARD)
#define ARD_3500us						(13 << ARD)
#define ARD_3750us						(14 << ARD)
#define ARD_4000us						(15 << ARD)
#define ARC								0	// Read/Write
#define ARC_OFF							(0 << ARC)
#define ARC_1							(1 << ARC)
#define ARC_2							(2 << ARC)
#define ARC_3							(3 << ARC)
#define ARC_4							(4 << ARC)
#define ARC_5							(5 << ARC)
#define ARC_6							(6 << ARC)
#define ARC_7							(7 << ARC)
#define ARC_8							(8 << ARC)
#define ARC_9							(9 << ARC)
#define ARC_10							(10 << ARC)
#define ARC_11							(11 << ARC)
#define ARC_12							(12 << ARC)
#define ARC_13							(13 << ARC)
#define ARC_14							(14 << ARC)
#define ARC_15							(15 << ARC)


// RF Channel register
#define NRF24L01_RF_CH					0x05
#define RF_CH							0x7F	// Read/Write

// RF Setup register
#define NRF24L01_RF_SETUP				0x06
#define CONT_WAVE						7	// Read/Write
#define CONT_WAVE_ON					(1 << CONT_WAVE)
#define CONT_WAVE_OFF					(0 << CONT_WAVE)
#define RF_DR_LOW						5	// Read/Write
#define PLL_LOCK						4	// Read/Write
#define PLL_LOCK_ON						(1 << PLL_LOCK)
#define PLL_LOCK_OFF					(0 << PLL_LOCK)
#define RF_DR_HIGH						3	// Read/Write
#define RF_1Mbps						((0 << RF_DR_LOW) | (0 << RF_DR_HIGH))
#define RF_2Mbps						((0 << RF_DR_LOW) | (1 << RF_DR_HIGH))
#define RF_250kbps						((1 << RF_DR_LOW) | (0 << RF_DR_HIGH))
#define RF_PWR							1	// Read/Write
#define RF_PWR_n18dBm					(0 << RF_PWR)
#define RF_PWR_n12dBm					(1 << RF_PWR)
#define RF_PWR_n6dBm					(2 << RF_PWR)
#define RF_PWR_0dBm						(3 << RF_PWR)

// Status register
#define NRF24L01_STATUS					0x07
#define RX_DR							6	// Read/Write
#define RX_DR_CLEAR						(1 << RX_DR)
#define TX_DS							5	// Read/Write
#define TX_DS_CLEAR						(1 << TX_DS)
#define MAX_RT							4 	// Read/Write
#define MAX_RT_CLEAR					(1 << MAX_RT)
#define RX_P_NO_MASK					1	// Read
#define RX_P_NO0						(0x00 << RX_P_NO_MASK)
#define RX_P_NO1						(0x01 << RX_P_NO_MASK)
#define RX_P_NO2						(0x02 << RX_P_NO_MASK)
#define RX_P_NO3						(0x03 << RX_P_NO_MASK)
#define RX_P_NO4						(0x04 << RX_P_NO_MASK)
#define RX_P_NO5						(0x05 << RX_P_NO_MASK)
#define RX_P_EMPTY						(0x07 << RX_P_NO_MASK)
//#define TX_FULL							0 		// Read

// Transmit observe register
#define NRF24L01_OBSERVE_TX				0x08
#define PLOS_CNT						0xF0	// Read
#define ARC_CNT							0x0F	// Read

// Received Power Detector register
#define NRF24L01_RPD					0x09
#define RPD								0 		// Read

// Receive Address Data Pipes
#define RX_ADDR_P0				0x0A	// Read/Write
#define RX_ADDR_P1				0x0B	// Read/Write
#define RX_ADDR_P2				0x0C	// Read/Write
#define RX_ADDR_P3				0x0D	// Read/Write
#define RX_ADDR_P4				0x0E	// Read/Write
#define RX_ADDR_P5				0x0F	// Read/Write

// Transmit Address
#define TX_ADDR				0x10	// Read/Write

// RX Payload in data pipe 0 register
#define RX_PW_P0				0x11
#define RX_PW_MASK						0x3F	// Read/Write

// RX Payload in data pipe 1 register
#define RX_PW_P1				0x12

// RX Payload in data pipe 2 register
#define RX_PW_P2				0x13

// RX Payload in data pipe 3 register
#define RX_PW_P3				0x14

// RX Payload in data pipe 4 register
#define RX_PW_P4				0x15

// RX Payload in data pipe 5 register
#define RX_PW_P5				0x16

// FIFO Status register
#define NRF24L01_FIFO_STATUS			0x17
#define TX_REUSE						6		// Read
#define TX_FULL							5		// Read
#define TX_EMPTY_MASK					4		// Read
#define TX_EMPTY						(1 << TX_EMPTY_MASK)
#define RX_FULL							1		// Read
#define RX_EMPTY_MASK					0		// Read
#define RX_EMPTY						(1 << RX_EMPTY_MASK)

// Enable dynamic payload length register
#define NRF24L01_DYNPD					0x1C
#define DPL_P5							5		// Read/Write
#define DPL_P5_ON						(1 << DPL_P5)
#define DPL_P5_OFF						(0 << DPL_P5)
#define DPL_P4							4		// Read/Write
#define DPL_P4_ON						(1 << DPL_P4)
#define DPL_P4_OFF						(0 << DPL_P4)
#define DPL_P3							3		// Read/Write
#define DPL_P3_ON						(1 << DPL_P3)
#define DPL_P3_OFF						(0 << DPL_P3)
#define DPL_P2							2		// Read/Write
#define DPL_P2_ON						(1 << DPL_P2)
#define DPL_P2_OFF						(0 << DPL_P2)
#define DPL_P1							1		// Read/Write
#define DPL_P1_ON						(1 << DPL_P1)
#define DPL_P1_OFF						(0 << DPL_P1)
#define DPL_P0							0		// Read/Write
#define DPL_P0_ON						(1 << DPL_P0)
#define DPL_P0_OFF						(0 << DPL_P0)

// Feature register
#define NRF24L01_FEATURE				0x1D
#define EN_DPL							2		// Read/Write
#define EN_DPL_ON						(1 << EN_DPL)
#define EN_DPL_OFF						(0 << EN_DPL)
#define EN_ACK_PAY						1		// Read/Write
#define EN_ACK_PAY_ON					(1 << EN_ACK_PAY)
#define EN_ACK_PAY_OFF					(0 << EN_ACK_PAY)
#define EN_DYN_ACK						0		// Read/Write
#define EN_DYN_ACK_ON					(1 << EN_DYN_ACK)
#define EN_DYN_ACK_OFF					(0 << EN_DYN_ACK)

typedef struct
{
	uint8_t address_size;
	uint8_t payload_size;
	uint8_t addr_p0_bck[3];

	SPI_HandleTypeDef *SPI_Handle;
}NRF24L01_HandleTypeDef;

void NRF24L01_ReadCommands(NRF24L01_HandleTypeDef *hnrf24l01, uint8_t address, uint8_t *RxBuf, uint8_t size);

void NRF24L01_SetRXAddress(NRF24L01_HandleTypeDef *hnrf24l01, uint8_t rx_addr_p, uint8_t *addr);
void NRF24L01_FlushRx(NRF24L01_HandleTypeDef *hnrf24l01);
void NRF24L01_RxMode(NRF24L01_HandleTypeDef *hnrf24l01);
void NRF24L01_ReadRxPayload(NRF24L01_HandleTypeDef *hnrf24l01, uint8_t *RxBuf);
uint8_t NRF24L01_ReadyRx(NRF24L01_HandleTypeDef *hnrf24l01);

void NRF24L01_SetTXAddress(NRF24L01_HandleTypeDef *hnrf24l01, uint8_t *addr);
void NRF24L01_TxMode(NRF24L01_HandleTypeDef *hnrf24l01);
void NRF24L01_FlushTx(NRF24L01_HandleTypeDef *hnrf24l01);
void NRF24L01_WaitTX(NRF24L01_HandleTypeDef *hnrf24l01);
void NRF24L01_WriteTxPayload(NRF24L01_HandleTypeDef *hnrf24l01, uint8_t *data);
void NRF24L01_SendPacket(NRF24L01_HandleTypeDef *hnrf24l01, uint8_t *data);

void NRF24L01_Init(NRF24L01_HandleTypeDef *hnrf24l01, SPI_HandleTypeDef *hspi);

#endif /* INC_NRF24L01_H_ */
