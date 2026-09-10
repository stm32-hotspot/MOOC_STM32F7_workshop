#include "qspi_spansion.h"

#define SPANSION_READ_CFG_REG_CMD          0x35
#define SPANSION_READ_SR_REG_CMD           0x05
#define SPANSION_WRITE_REG_CMD             0x01

void QSPI_Spansion_Configure()
{
QSPI_CommandTypeDef cmd;
uint8_t regs[2];


  /* Read Volatile Configuration register --------------------------- */
  cmd.CommandID       = SPANSION_READ_SR_REG_CMD;
  cmd.UseAddress      = 0;
  cmd.DataMode        = DATA_SINGLE_LINE;
  cmd.NumData         = 1;
  cmd.Address         = 0;

  QSPI_SendCommand(&cmd);
  QSPI_ReadData(&regs[0],1);

  cmd.CommandID = SPANSION_READ_CFG_REG_CMD;

  QSPI_SendCommand(&cmd);
  QSPI_ReadData(&regs[1],1);

  /* Enable write operations ---------------------------------------- */
  QSPI_Spansion_WriteEnable();

  /* Write Volatile Configuration register (with new dummy cycles) -- */  
  cmd.CommandID = SPANSION_WRITE_REG_CMD;
  cmd.NumData = 2;
  regs[1] |= 0x2;

  QSPI_SendCommand(&cmd);
  QSPI_SendData(regs,2);
  
}
/*
void QSPI_Spansion_MemoryMap()
{
QSPI_CommandTypeDef      sCommand;
QSPI_MemoryMappedTypeDef sMemMappedCfg;

  //QSPI_Spansion_Configure();
  QSPI_Spansion_AutoPollingMemReady();

  sCommand.InstructionMode   = QSPI_INSTRUCTION_1_LINE;
  sCommand.AddressSize       = QSPI_ADDRESS_24_BITS;
  sCommand.AlternateByteMode = QSPI_ALTERNATE_BYTES_NONE;
  sCommand.DdrMode           = QSPI_DDR_MODE_DISABLE;
  sCommand.DdrHoldHalfCycle  = QSPI_DDR_HHC_ANALOG_DELAY;
  sCommand.SDIOOMode         = QSPI_SDIOO_INST_EVERY_CMD;
  sCommand.Address           = 0x00040000;
  sCommand.AddressMode       = QSPI_ADDRESS_1_LINE;
  sCommand.DataMode          = QSPI_DATA_4_LINES;
  sCommand.NbData            = 0;
  sCommand.Instruction       = QUAD_OUT_FAST_READ_CMD;
  sCommand.DummyCycles       = 8;

  sMemMappedCfg.TimeOutActivation = QSPI_TIMEOUT_COUNTER_DISABLE;

  if (HAL_QSPI_MemoryMapped(driver_hqspi, &sCommand, &sMemMappedCfg) != HAL_OK)
  {
    QSPI_DriverErrorCallback();
  }
}*/

void QSPI_Spansion_WriteEnable()
{
QSPI_CommandTypeDef     cmd;
uint8_t reg;

  cmd.CommandID = WRITE_ENABLE_CMD;
  cmd.Address = 0;
  cmd.DataMode = 0;
  cmd.NumData = 0;
  cmd.UseAddress = 0;

  QSPI_SendCommand(&cmd);

  cmd.CommandID    = SPANSION_READ_SR_REG_CMD;
  cmd.DataMode     = DATA_SINGLE_LINE;
  cmd.NumData      = 1;

  do
  {
    QSPI_SendCommand(&cmd);
    QSPI_ReadData(&reg,1);
  }while((reg & 0x02) == 0);
}

void QSPI_Spansion_AutoPollingMemReady()
{
QSPI_CommandTypeDef     cmd;
uint8_t reg;

  cmd.Address      = 0;
  cmd.CommandID    = SPANSION_READ_SR_REG_CMD;
  cmd.DataMode     = DATA_SINGLE_LINE;
  cmd.NumData      = 1;
  cmd.UseAddress   = 0;

  do
  {
    QSPI_SendCommand(&cmd);
    QSPI_ReadData(&reg,1);
  }while((reg & 0x01) != 0);
}
