#include "qspi_micron.h"

#define MICRON_READ_VOL_CFG_REG_CMD          0x85
#define MICRON_WRITE_VOL_CFG_REG_CMD         0x81
#define MICRON_DUMMY_CLOCK_CYCLES_READ_QUAD  10
#define MICRON_READ_STATUS_REG_CMD           0x05
#define MICRON_WRITE_STATUS_REG_CMD          0x01

void QSPI_Micron_Configure()
{
QSPI_CommandTypeDef cmd;
uint8_t reg;

  /* Read Volatile Configuration register --------------------------- */
  cmd.CommandID       = MICRON_READ_VOL_CFG_REG_CMD;
  cmd.UseAddress      = 0;
  cmd.DataMode        = DATA_SINGLE_LINE;
  cmd.NumData         = 1;
  cmd.Address         = 0;

  QSPI_SendCommand(&cmd);
  QSPI_ReadData(&reg,1);

  reg &= 0x0F;
  reg |= (MICRON_DUMMY_CLOCK_CYCLES_READ_QUAD << 4);

  /* Enable write operations ---------------------------------------- */
  QSPI_Micron_WriteEnable();

  /* Write Volatile Configuration register (with new dummy cycles) -- */
  cmd.CommandID = MICRON_WRITE_VOL_CFG_REG_CMD;
  cmd.NumData = 1;

  QSPI_SendCommand(&cmd);
  QSPI_SendData(&reg,1);
}

/*void QSPI_Micron_MemoryMap()
{
QSPI_CommandTypeDef      sCommand;
QSPI_MemoryMappedTypeDef sMemMappedCfg;

  QSPI_Micron_AutoPollingMemReady();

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
  sCommand.DummyCycles       = MICRON_DUMMY_CLOCK_CYCLES_READ_QUAD;

  sMemMappedCfg.TimeOutActivation = QSPI_TIMEOUT_COUNTER_DISABLE;

  if (HAL_QSPI_MemoryMapped(driver_hqspi, &sCommand, &sMemMappedCfg) != HAL_OK)
  {
    QSPI_DriverErrorCallback();
  }
}*/

void QSPI_Micron_WriteEnable()
{
QSPI_CommandTypeDef     cmd;
uint8_t reg;

  cmd.CommandID = WRITE_ENABLE_CMD;
  cmd.Address = 0;
  cmd.DataMode = 0;
  cmd.NumData = 0;
  cmd.UseAddress = 0;

  QSPI_SendCommand(&cmd);

  cmd.CommandID    = MICRON_READ_STATUS_REG_CMD;
  cmd.DataMode     = DATA_SINGLE_LINE;
  cmd.NumData      = 1;

  do
  {
    QSPI_SendCommand(&cmd);
    QSPI_ReadData(&reg,1);
  }while((reg & 0x02) == 0);
}

void QSPI_Micron_AutoPollingMemReady()
{
QSPI_CommandTypeDef     cmd;
uint8_t reg;

  cmd.Address      = 0;
  cmd.CommandID    = MICRON_READ_STATUS_REG_CMD;
  cmd.DataMode     = DATA_SINGLE_LINE;
  cmd.NumData      = 1;
  cmd.UseAddress   = 0;

  do
  {
    QSPI_SendCommand(&cmd);
    QSPI_ReadData(&reg,1);
  }while((reg & 0x01) != 0);
}
