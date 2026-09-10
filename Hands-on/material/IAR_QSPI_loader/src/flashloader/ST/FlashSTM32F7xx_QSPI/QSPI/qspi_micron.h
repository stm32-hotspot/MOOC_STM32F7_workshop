#ifndef __QSPI_MICRON_H
#define __QSPI_MICRON_H

#include "qspi_flash.h"

void QSPI_Micron_Configure(void);
void QSPI_Micron_WriteEnable(void);
void QSPI_Micron_AutoPollingMemReady(void);
void QSPI_Micron_MemoryMap(void);

#endif
