#ifndef __LOCAL_PRINT_DEMO_H
#define __LOCAL_PRINT_DEMO_H

#include <stdint.h>

// 分阶段调试模式：修改该宏后重新编译，禁止跳过前一阶段的实机确认
#define LOCAL_PRINT_DEMO_MODE_FONT_CHECK 0U
#define LOCAL_PRINT_DEMO_MODE_MOTOR_TEST 1U
#define LOCAL_PRINT_DEMO_MODE_PATTERN    2U
#define LOCAL_PRINT_DEMO_MODE_TEXT       3U
#define LOCAL_PRINT_DEMO_MODE_IMAGE      4U

#ifndef LOCAL_PRINT_DEMO_MODE
#define LOCAL_PRINT_DEMO_MODE LOCAL_PRINT_DEMO_MODE_IMAGE
#endif

void LocalPrintDemo_Init(void);
void LocalPrintDemo_Process(uint8_t print_allowed);

#endif /* __LOCAL_PRINT_DEMO_H */
