#include "qspi_utils.h"

static void QSPI_WaitFlag(uint32_t flag, uint8_t value)
{
  if(value)
  {
    while((QUADSPI->SR & flag) == 0) {};
  }
  else
  {
    while((QUADSPI->SR & flag) != 0) {};
  }
}

void QSPI_Init()
{
  // FIFO threshold = 4
  QUADSPI->CR = ((4 - 1) << 8);

  QSPI_WaitFlag(QUADSPI_SR_BUSY,0);

  // Prescaler = 32,
  QUADSPI->CR |= ((uint32_t)(31) << 24);
  // Flash size 24 address bits, Clock mode 3
  QUADSPI->DCR = (24 << 16) | 0x1;
  // Enable
  QUADSPI->CR |= QUADSPI_CR_EN;
}

void QSPI_SendCommand(QSPI_CommandTypeDef* cmd)
{
uint32_t tmp_ccr;

  QSPI_WaitFlag(QUADSPI_SR_BUSY,0);

  tmp_ccr = (0x2 << 12) | (0x1 << 8) | (cmd->CommandID);

  if(cmd->UseAddress)
  {
    tmp_ccr |= (0x1 << 10);
  }

  tmp_ccr |= cmd->DataMode;

  QUADSPI->DLR = cmd->NumData - 1;
  QUADSPI->CCR = tmp_ccr;
  QUADSPI->ABR = 0;

  if(cmd->UseAddress)
  {
    QUADSPI->AR = cmd->Address;
  }

  if(cmd->NumData == 0)
  {
    QSPI_WaitFlag(QUADSPI_SR_TCF,1);
    QUADSPI->FCR |= QUADSPI_FCR_CTCF;
  }
}

void QSPI_SendData(uint8_t *data,uint32_t size)
{
uint32_t i,tmp_ccr,tmp_ar;

  QSPI_WaitFlag(QUADSPI_SR_BUSY,0);

  tmp_ar = QUADSPI->AR;
  tmp_ccr = QUADSPI->CCR;
  tmp_ccr &= ~(uint32_t)(0x3 << 26);
  QUADSPI->CCR = tmp_ccr;
  QUADSPI->AR = tmp_ar;

  for(i = 0;i < size;i++)
  {
    QSPI_WaitFlag(QUADSPI_SR_FTF,1);
    //QUADSPI->FCR |= QUADSPI_FCR_CTCF;

    //QUADSPI->DR = *(uint32_t*)(data[i*4]);
    *(__IO uint8_t *)(&QUADSPI->DR) = data[i];
  }
  QSPI_WaitFlag(QUADSPI_SR_FTF,1);
  //QUADSPI->FCR |= QUADSPI_FCR_CTCF;
}

void QSPI_ReadData(uint8_t *data,uint32_t size)
{
uint32_t i,tmp_ccr,tmp_ar;

  tmp_ar = QUADSPI->AR;
  tmp_ccr = QUADSPI->CCR;
  tmp_ccr &= ~(uint32_t)(0x3 << 26);
  tmp_ccr |= (0x1 << 26);
  QUADSPI->CCR = tmp_ccr;
  QUADSPI->AR = tmp_ar;

  for(i = 0;i < size;++i)
  {
    QSPI_WaitFlag(QUADSPI_SR_FTF | QUADSPI_SR_TCF,1);
    //QUADSPI->FCR |= QUADSPI_FCR_CTCF;

    data[i] = QUADSPI->DR;
  }
}
