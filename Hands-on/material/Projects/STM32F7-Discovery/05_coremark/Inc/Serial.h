#ifndef __SERIAL_H
#define __SERIAL_H
#include <stdio.h>

void SER_Init (void);
int SER_PutChar (int c, FILE *port);
int SER_GetChar (void);
#endif

