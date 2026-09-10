#ifndef __QSPI_UTILS_H
#define __QSPI_UTILS_H

#include "stm32f746xx.h"

#define DATA_SINGLE_LINE      ((uint32_t)0x01000000)
#define DATA_FOUR_LINES       ((uint32_t)0x03000000)

typedef struct {
  uint32_t CommandID;
  uint32_t NumData;
  uint32_t DataMode;
  uint32_t Address;
  uint8_t UseAddress;
}QSPI_CommandTypeDef;

void QSPI_Init(void);
void QSPI_SendCommand(QSPI_CommandTypeDef* cmd);
void QSPI_SendData(uint8_t *data,uint32_t size);
void QSPI_ReadData(uint8_t *data,uint32_t size);
void QSPI_SendDataQuad(uint8_t *data,uint32_t size);

#endif
