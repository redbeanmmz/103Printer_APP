#ifndef UART_RASTER_PRINTER_H
#define UART_RASTER_PRINTER_H

#include <stdint.h>

void UartRasterPrinter_Init(void);
void UartRasterPrinter_OnRxIrq(void);
void UartRasterPrinter_Process(void);
uint8_t UartRasterPrinter_IsBusy(void);
uint8_t UartRasterPrinter_OwnsJob(void);

#endif
