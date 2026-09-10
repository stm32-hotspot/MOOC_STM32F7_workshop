#include "qspi_flash.h"
#include "qspi_spansion.h"
#include "qspi_micron.h"

QSPI_DrvTypeDef *current_qspi_driver;
static uint32_t QSPI_Common_ReadID(void);
static void QSPI_Common_Setup(void);

void QSPI_InitDriver(QSPI_DrvTypeDef *driver)
{
//uint32_t hwId;

  current_qspi_driver = driver;
  QSPI_Common_Setup();

  //hwId = QSPI_Common_ReadID();
  driver->ReadID = QSPI_Common_ReadID;

  /* Load Spansion driver */
  /*
  driver->Configure = QSPI_Spansion_Configure;
  driver->WriteEnable = QSPI_Spansion_WriteEnable;
  driver->AutoPollingMemReady = QSPI_Spansion_AutoPollingMemReady;
  driver->EraseChipTimeout = 1000 * 480; // 8 minutes
  */

  driver->Configure = QSPI_Micron_Configure;
  driver->WriteEnable = QSPI_Micron_WriteEnable;
  driver->AutoPollingMemReady = QSPI_Micron_AutoPollingMemReady;
  driver->EraseChipTimeout = 1000 * 480; // 8 minutes

  driver->EraseSector = QSPI_Common_EraseSector;
  driver->Program = QSPI_Common_Program;
  driver->EraseChip = QSPI_Common_EraseChip;
  driver->Configure();
}

static void QSPI_Common_Setup()
{
  QSPI_Init();
}

static uint32_t QSPI_Common_ReadID()
{
uint32_t reg = 0;
QSPI_CommandTypeDef cmd;

  cmd.Address = 0;
  cmd.CommandID = READ_ID_CMD;
  cmd.DataMode = DATA_SINGLE_LINE;
  cmd.NumData = 3;
  cmd.UseAddress = 0;

  QSPI_SendCommand(&cmd);
  QSPI_ReadData((uint8_t*)&reg,1);

  return reg;
}

void QSPI_Common_Program(uint32_t address, uint8_t* data,uint32_t size)
{
QSPI_CommandTypeDef cmd;

  current_qspi_driver->AutoPollingMemReady();
  current_qspi_driver->WriteEnable();

  cmd.Address = address;
  cmd.CommandID = QUAD_IN_FAST_PROG_CMD;
  cmd.DataMode = DATA_FOUR_LINES;
  cmd.NumData = size;
  cmd.UseAddress = 1;

  QSPI_SendCommand(&cmd);
  QSPI_SendData(data,size);

  current_qspi_driver->AutoPollingMemReady();
}

void QSPI_Common_EraseSector(uint32_t address)
{
QSPI_CommandTypeDef cmd;

  current_qspi_driver->AutoPollingMemReady();
  current_qspi_driver->WriteEnable();

  cmd.Address = address;
  cmd.CommandID = SECTOR_ERASE_CMD;
  cmd.DataMode = 0;
  cmd.NumData = 0;
  cmd.UseAddress = 1;

  QSPI_SendCommand(&cmd);

  current_qspi_driver->AutoPollingMemReady();
}

void QSPI_Common_EraseChip(void)
{
QSPI_CommandTypeDef cmd;

  current_qspi_driver->AutoPollingMemReady();
  current_qspi_driver->WriteEnable();

  cmd.Address = 0;
  cmd.CommandID = BULK_ERASE_CMD;
  cmd.DataMode = 0;
  cmd.NumData = 0;
  cmd.UseAddress = 0;

  QSPI_SendCommand(&cmd);

  current_qspi_driver->AutoPollingMemReady();
}

__weak void QSPI_DriverErrorCallback()
{
}
