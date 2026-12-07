#ifndef __USB_TEXT_PRINTER_H
#define __USB_TEXT_PRINTER_H

#include <stdint.h>

// USB字符打印应用返回状态
typedef enum
{
  USB_TEXT_PRINTER_STATUS_OK = 0,
  USB_TEXT_PRINTER_STATUS_NOT_READY,
  USB_TEXT_PRINTER_STATUS_INVALID_ARGUMENT,
  USB_TEXT_PRINTER_STATUS_UNSUPPORTED_CHARACTER,
  USB_TEXT_PRINTER_STATUS_FONT_ERROR,
  USB_TEXT_PRINTER_STATUS_PRINTER_ERROR,
  USB_TEXT_PRINTER_STATUS_ABORTED
} UsbTextPrinter_Status;

void UsbTextPrinter_Init(void);
void UsbTextPrinter_Process(void);
uint8_t UsbTextPrinter_IsBusy(void);
void UsbTextPrinter_RequestReset(void);
UsbTextPrinter_Status UsbTextPrinter_BeginJob(void);
UsbTextPrinter_Status UsbTextPrinter_ConsumeData(const uint8_t *data, uint16_t length);
UsbTextPrinter_Status UsbTextPrinter_EndJob(void);
void UsbTextPrinter_AbortJob(void);

#endif /* __USB_TEXT_PRINTER_H */
