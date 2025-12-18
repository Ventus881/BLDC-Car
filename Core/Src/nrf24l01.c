/*
 * nrf24l01.c
 *
 *  Created on: Nov 25, 2025
 *      Author: Ventu
 */

#include "nrf24l01.h"

#define CS_LOW		HAL_GPIO_WritePin(NRF_CS_GPIO_Port, NRF_CS_Pin, GPIO_PIN_RESET)
#define CS_HIGH		HAL_GPIO_WritePin(NRF_CS_GPIO_Port, NRF_CS_Pin, GPIO_PIN_SET)
#define CE_LOW		HAL_GPIO_WritePin(NRF_CE_GPIO_Port, NRF_CE_Pin, GPIO_PIN_RESET)
#define CE_HIGH		HAL_GPIO_WritePin(NRF_CE_GPIO_Port, NRF_CE_Pin, GPIO_PIN_SET)
//
//
//
/* --------------------------------------------- Registers --------------------------------------------- */
//
//
//
static void NRF24L01_SendCommand(NRF24L01_HandleTypeDef *hnrf24l01, uint8_t address, uint8_t data)
{
	uint8_t reg = (NRF24L01_W_REGISTER | address);
	CS_LOW;
	HAL_SPI_Transmit(hnrf24l01->SPI_Handle, &reg, 1, 1000);
	HAL_SPI_Transmit(hnrf24l01->SPI_Handle, &data, 1, 1000);
	CS_HIGH;
}

static void NRF24L01_SendCommands(NRF24L01_HandleTypeDef *hnrf24l01, uint8_t address, uint8_t *data, uint8_t size)
{
	uint8_t reg = (NRF24L01_W_REGISTER | address);
	CS_LOW;
	HAL_SPI_Transmit(hnrf24l01->SPI_Handle, &reg, 1, 1000);
	HAL_SPI_Transmit(hnrf24l01->SPI_Handle, data, size, 1000);
	CS_HIGH;
}

static uint8_t NRF24L01_ReadCommand(NRF24L01_HandleTypeDef *hnrf24l01, uint8_t address)
{
	uint8_t RxData = 0;
	uint8_t reg = (NRF24L01_R_REGISTER | address);

	CS_LOW;
	HAL_SPI_Transmit(hnrf24l01->SPI_Handle, &reg, 1, 1000);
	HAL_SPI_Receive(hnrf24l01->SPI_Handle, &RxData, 1, 1000);
	CS_HIGH;

	return RxData;
}

void NRF24L01_ReadCommands(NRF24L01_HandleTypeDef *hnrf24l01, uint8_t address, uint8_t *RxBuf, uint8_t size)
{
	uint8_t reg = (NRF24L01_R_REGISTER | address);
	CS_LOW;
	HAL_SPI_Transmit(hnrf24l01->SPI_Handle, &reg, 1, 1000);
	HAL_SPI_Receive(hnrf24l01->SPI_Handle, RxBuf, size, 1000);
	CS_HIGH;
}

static uint8_t NRF24L01_ReadConfig(NRF24L01_HandleTypeDef *hnrf24l01)
{
	return NRF24L01_ReadCommand(hnrf24l01, NRF24L01_CONFIG);
}

static void NRF24L01_SetConfig(NRF24L01_HandleTypeDef *hnrf24l01, uint8_t data)
{
	NRF24L01_SendCommand(hnrf24l01, NRF24L01_CONFIG, data);
}

static uint8_t NRF24L01_ReadStatus(NRF24L01_HandleTypeDef *hnrf24l01)
{
	return NRF24L01_ReadCommand(hnrf24l01, NRF24L01_STATUS);
}

static void NRF24L01_SetStatus(NRF24L01_HandleTypeDef *hnrf24l01, uint8_t data)
{
	NRF24L01_SendCommand(hnrf24l01, NRF24L01_STATUS, data);
}

static void NRF24L01_EnableRxDR(NRF24L01_HandleTypeDef *hnrf24l01, uint8_t rx_dr)
{
	uint8_t conf = NRF24L01_ReadConfig(hnrf24l01);
	NRF24L01_SendCommand(hnrf24l01, NRF24L01_CONFIG, (conf | rx_dr));
}

static void NRF24L01_EnableTxDS(NRF24L01_HandleTypeDef *hnrf24l01, uint8_t tx_ds)
{
	uint8_t conf = NRF24L01_ReadConfig(hnrf24l01);
	NRF24L01_SendCommand(hnrf24l01, NRF24L01_CONFIG, (conf | tx_ds));
}

static void NRF24L01_EnableMaxRT(NRF24L01_HandleTypeDef *hnrf24l01, uint8_t max_rt)
{
	uint8_t conf = NRF24L01_ReadConfig(hnrf24l01);
	NRF24L01_SendCommand(hnrf24l01, NRF24L01_CONFIG, (conf | max_rt));
}

static void NRF24L01_SetAutoACK(NRF24L01_HandleTypeDef *hnrf24l01, uint8_t enaa_p)
{
	NRF24L01_SendCommand(hnrf24l01, NRF24L01_EN_AA, enaa_p);
}

static void NRF24L01_EnableRXAddress(NRF24L01_HandleTypeDef *hnrf24l01, uint8_t erx_p)
{
	uint8_t pipe = NRF24L01_ReadCommand(hnrf24l01, NRF24L01_EN_RXADDR);
	NRF24L01_SendCommand(hnrf24l01, NRF24L01_EN_RXADDR, (pipe | erx_p));
}

static void NRF24L01_SetAddressWidth(NRF24L01_HandleTypeDef *hnrf24l01, uint8_t aw)
{
	hnrf24l01->address_size = aw+2;
	NRF24L01_SendCommand(hnrf24l01, NRF24L01_SETUP_AW, aw);
}

static void NRF24L01_SetAutomaticRetransmission(NRF24L01_HandleTypeDef *hnrf24l01, uint8_t ard, uint8_t arc)
{
	NRF24L01_SendCommand(hnrf24l01, NRF24L01_SETUP_RETR, ard | arc);
}

static void NRF24L01_SetRFChannel(NRF24L01_HandleTypeDef *hnrf24l01, uint8_t ch_freq)
{
	NRF24L01_SendCommand(hnrf24l01, NRF24L01_RF_CH, RF_CH & ch_freq);
}

static void NRF24L01_SetRFSetup(NRF24L01_HandleTypeDef *hnrf24l01, uint8_t cont_wave, uint8_t rf_speed, uint8_t pll_lock, uint8_t rf_pwr)
{
	NRF24L01_SendCommand(hnrf24l01, NRF24L01_RF_SETUP, (cont_wave | rf_speed | pll_lock | rf_pwr));
}

//static void NRF24L01_SetFeatureRegister(NRF24L01_HandleTypeDef *hnrf24l01, uint8_t en_feature)
//{
//	NRF24L01_SendCommand(hnrf24l01, NRF24L01_FEATURE, en_feature);
//}

//static void NRF24L01_SetDynamicPayloadLength(NRF24L01_HandleTypeDef *hnrf24l01, uint8_t dpl)
//{
//	NRF24L01_SetFeatureRegister(hnrf24l01, EN_DPL);				// EN_DPL is required for dynamic payload length data pipe
//	NRF24L01_SetAutoACK(hnrf24l01, dpl);
//	NRF24L01_SendCommand(hnrf24l01, NRF24L01_DYNPD, dpl);
//}

static void NRF24L01_SetPayloadSize(NRF24L01_HandleTypeDef *hnrf24l01, uint8_t rx_pw_p, uint8_t size)
{
	hnrf24l01->payload_size = (size & RX_PW_MASK);
	NRF24L01_SendCommand(hnrf24l01, rx_pw_p, (size & RX_PW_MASK));
}
//
//
//
/* --------------------------------------------- Receive section --------------------------------------------- */
//
//
//
void NRF24L01_SetRXAddress(NRF24L01_HandleTypeDef *hnrf24l01, uint8_t rx_addr_p, uint8_t *addr)
{
	if(rx_addr_p == RX_ADDR_P0 || rx_addr_p == RX_ADDR_P1)
	{
		uint8_t i;
		uint8_t addr_rev[hnrf24l01->address_size];
		for(i = 0; i < hnrf24l01->address_size; i++)
		{
			addr_rev[hnrf24l01->address_size - 1 - i] = addr[i];
			NRF24L01_SendCommands(hnrf24l01, rx_addr_p, addr_rev, hnrf24l01->address_size);
		}
	}
	else
	{
		NRF24L01_SendCommand(hnrf24l01, rx_addr_p, addr[hnrf24l01->address_size-1]);
	}
}

void NRF24L01_FlushRx(NRF24L01_HandleTypeDef *hnrf24l01)
{
	NRF24L01_SendCommand(hnrf24l01, NRF24L01_FLUSH_RX, 0);
}

void NRF24L01_RxMode(NRF24L01_HandleTypeDef *hnrf24l01)
{
	uint8_t conf = NRF24L01_ReadConfig(hnrf24l01);

	NRF24L01_SetRXAddress(hnrf24l01, RX_ADDR_P0, hnrf24l01->addr_p0_bck);

	conf |= PWR_UP_ON;
	conf |= PRIM_RX_PRX;
	NRF24L01_SetConfig(hnrf24l01, conf);
	NRF24L01_SetStatus(hnrf24l01, (RX_DR_CLEAR | TX_DS_CLEAR | MAX_RT_CLEAR));

	NRF24L01_FlushRx(hnrf24l01);
	NRF24L01_FlushTx(hnrf24l01);

	CE_HIGH;
	HAL_Delay(1);

}

void NRF24L01_ReadRxPayload(NRF24L01_HandleTypeDef *hnrf24l01, uint8_t *RxBuf)
{
	NRF24L01_ReadCommands(hnrf24l01, NRF24L01_R_RX_PAYLOAD, RxBuf, hnrf24l01->payload_size);
	NRF24L01_SetStatus(hnrf24l01, RX_DR_CLEAR);
	if(NRF24L01_ReadStatus(hnrf24l01) & TX_DS_CLEAR)
	{
		NRF24L01_SetStatus(hnrf24l01, TX_DS_CLEAR);
	}

}

uint8_t NRF24L01_ReadyRx(NRF24L01_HandleTypeDef *hnrf24l01)
{
	uint8_t status = NRF24L01_ReadStatus(hnrf24l01);

	if (status & RX_DR_CLEAR)
	{
		status |= RX_DR_CLEAR;
		NRF24L01_SetStatus(hnrf24l01, status);
		return 1;
	}
	return 0;
}
//
//
//
/* --------------------------------------------- Transmit section --------------------------------------------- */
//
//
//
void NRF24L01_SetTXAddress(NRF24L01_HandleTypeDef *hnrf24l01, uint8_t *addr)
{
	uint8_t i;
	uint8_t addr_rev[hnrf24l01->address_size];

	NRF24L01_ReadCommands(hnrf24l01, RX_ADDR_P0, addr_rev, hnrf24l01->address_size);
	for(i = 0; i < hnrf24l01->address_size; i++)
	{
		hnrf24l01->addr_p0_bck[hnrf24l01->address_size - 1 - i] = addr_rev[i];
	}

	for(i = 0; i < hnrf24l01->address_size; i++)
	{
		addr_rev[hnrf24l01->address_size - 1 - i] = addr[i];
	}

	NRF24L01_SendCommands(hnrf24l01, RX_ADDR_P0, addr_rev, hnrf24l01->address_size);
	NRF24L01_SendCommands(hnrf24l01, TX_ADDR, addr_rev, hnrf24l01->address_size);
}

void NRF24L01_FlushTx(NRF24L01_HandleTypeDef *hnrf24l01)
{
	NRF24L01_SendCommand(hnrf24l01, NRF24L01_FLUSH_TX, 0);
}

void NRF24L01_TxMode(NRF24L01_HandleTypeDef *hnrf24l01)
{
	uint8_t conf = NRF24L01_ReadConfig(hnrf24l01);

	conf |= PWR_UP_ON;
	conf &=~(PRIM_RX_PTX);
	NRF24L01_SetConfig(hnrf24l01, conf);
	NRF24L01_SetStatus(hnrf24l01, (RX_DR_CLEAR | TX_DS_CLEAR | MAX_RT_CLEAR));

	NRF24L01_FlushTx(hnrf24l01);
	NRF24L01_FlushRx(hnrf24l01);
	HAL_Delay(1);
	CE_HIGH;

}

void NRF24L01_WriteTxPayload(NRF24L01_HandleTypeDef *hnrf24l01, uint8_t *data)
{
	NRF24L01_SendCommands(hnrf24l01, NRF24L01_W_TX_PAYLOAD, data, hnrf24l01->payload_size);
}

void NRF24L01_WaitTX(NRF24L01_HandleTypeDef *hnrf24l01)
{
	uint8_t status;
	CE_HIGH;
	HAL_Delay(1);
	CE_LOW;
	do
	{
		status = NRF24L01_ReadStatus(hnrf24l01);
	}while(!((status & MAX_RT_CLEAR) || (status & TX_DS_CLEAR)));
}

void NRF24L01_SendPacket(NRF24L01_HandleTypeDef *hnrf24l01, uint8_t *data)
{
	NRF24L01_WriteTxPayload(hnrf24l01, data);
	NRF24L01_WaitTX(hnrf24l01);
}
//
//
/* --------------------------------------------- Initialization --------------------------------------------- */
//
//
void NRF24L01_Init(NRF24L01_HandleTypeDef *hnrf24l01, SPI_HandleTypeDef *hspi)
{
	hnrf24l01->SPI_Handle = hspi;

	CE_LOW;
	CS_HIGH;

	NRF24L01_EnableRXAddress(hnrf24l01, ERX_P0_ON);
	NRF24L01_SetAddressWidth(hnrf24l01, AW_3bytes);
	NRF24L01_SetAutomaticRetransmission(hnrf24l01, ARD_1000us, ARC_7);
	NRF24L01_SetRFChannel(hnrf24l01, 10);
	NRF24L01_SetRFSetup(hnrf24l01, CONT_WAVE_OFF, RF_1Mbps, PLL_LOCK_OFF, RF_PWR_0dBm);
	NRF24L01_SetAutoACK(hnrf24l01, ENAA_P0_ON);
	NRF24L01_SetPayloadSize(hnrf24l01, RX_PW_P0, 32);
//	NRF24L01_SetDynamicPayloadLength(hnrf24l01, DPL_P0_ON);

	NRF24L01_EnableRxDR(hnrf24l01, RX_DR_OFF);
	NRF24L01_EnableTxDS(hnrf24l01, TX_DS_OFF);
	NRF24L01_EnableMaxRT(hnrf24l01, MAX_RT_OFF);

}
