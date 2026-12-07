/**
 * Copyright (c) 2019 - 2023, Cmsemicon
 *
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without modification,
 * are permitted provided that the following conditions are met:
 *
 * 1. Redistributions of source code must retain the above copyright notice, this
 *    list of conditions and the following disclaimer.
 *
 * 2. Redistributions in binary form, except as embedded into a Cmsemicon
 *    integrated circuit in a product or a software update for such product,
 *    must reproduce the above copyright notice, this list of conditions and the
 *    following disclaimer in the documentation and/or other materials provided
 *    with the distribution.
 *
 * 3. Neither the name of the copyright holder nor the names of its
 *    contributors may be used to endorse or promote products derived from this
 *    software without specific prior written permission.
 *
 * 4. Any software provided in binary form under this license must not be reverse
 *    engineered, decompiled, modified and/or disassembled.
 *
 * Third party software included in this distribution is subject to the
 * additional license terms as defined in the /docs/licenses directory.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS" AND
 * ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED WARRANTIES
 * OF MERCHANTABILITY, NONINFRINGEMENT, AND FITNESS FOR A PARTICULAR PURPOSE ARE
 * DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE
 * LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR
 * CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE
 * GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION)
 * HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT
 * LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT
 * OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */

/**
 *****************************************************************************
 * @file    core_irq_number.h
 *
 * @brief    -
 *
 *****************************************************************************
*/

#ifndef __CORE_IRQ_NUMBERS_H__
#define __CORE_IRQ_NUMBERS_H__

#ifdef __cplusplus
extern "C" {
#endif


/* -------------------------  Interrupt Number Definition  ------------------------ */

typedef enum IRQn
{
/* -------------------  Processor Exceptions Numbers  ----------------------------- */
    NonMaskableInt_IRQn             = -14,     /*  2 Non Maskable Interrupt */
    HardFault_IRQn                  = -13,     /*  3 HardFault Interrupt */



    SVCall_IRQn                     =  -5,     /* 11 SV Call Interrupt */

    PendSV_IRQn                     =  -2,     /* 14 Pend SV Interrupt */
    SysTick_IRQn                    =  -1,     /* 15 System Tick Interrupt */

/* -------------------  Processor Interrupt Numbers  ------------------------------ */
    AHB_Cache_IRQn               	=   0,
  	BLE_IRQn			           	=   1,
  	DBM_IRQn			           	=   2,
  	HW_Timer_IRQn	               	=   3,
  	UART_IRQn		               	=   4,
  	SPI_Mst_IRQn	               	=   5,
  	UART1_IRQn               		=   6,
  	I2C_IRQn           				=   7,
  	IR_IRQn               			=   8,
  	GPT_IRQn               			=   9,
	AON_Timer_IRQn               	=   10,
  	PWM_IRQn               			=   11,
  	DMA_IRQn               			=   12,
  	CALENDAR_IRQn               	=   13,
  	GPIO_IRQn               		=   14,
  	MM_PATTERN_MDU_IRQn 	        =   15,
  	PMU_initf_IRQn               	=   16,
  	QDEC_IRQn               		=   17,
  	KEYBOARD_IRQn               	=   18,
  	AUDIO_IRQn               	    =   19,
	TX_RX_ON_OFF_IRQn             	=   20,
  	BT_Wakeup_IRQn               	=   21,
	RTC_Wakeup_IRQn               	=   22,
  	GPIO_Wakeup_IRQn              	=   23,
  	KEYPAD_Wakeup_IRQn            	=   24,
  	AON_Timer_Wakeup_IRQn         	=   25,
  	AONWDT_Wakeup_IRQn            	=   26,
  	LPCOMP_Wakeup_IRQn            	=   27,
  	FREE_Timer_Wakeup_IRQn        	=   28,
  	RTC_calib_done_IRQn           	=   29,
  	FREE_Timer_calib_done_IRQn    	=   30,
	AON_PWM_Vio_IRQn      	        =   31,
} IRQn_Type;


/* ================================================================================ */
/* ================      Processor and Core Peripheral Section     ================ */
/* ================================================================================ */

/* -------  Start of section using anonymous unions and disabling warnings  ------- */
#if   defined (__CC_ARM)
  #pragma push
  #pragma anon_unions
#elif defined (__ICCARM__)
  #pragma language=extended
#elif defined(__ARMCC_VERSION) && (__ARMCC_VERSION >= 6010050)
  #pragma clang diagnostic push
  #pragma clang diagnostic ignored "-Wc11-extensions"
  #pragma clang diagnostic ignored "-Wreserved-id-macro"
#elif defined (__GNUC__)
  /* anonymous unions are enabled by default */
#elif defined (__TMS470__)
  /* anonymous unions are enabled by default */
#elif defined (__TASKING__)
  #pragma warning 586
#elif defined (__CSMC__)
  /* anonymous unions are enabled by default */
#else
  #warning Not supported compiler type
#endif


/* --------  Configuration of Core Peripherals  ----------------------------------- */
#define __CM0PLUS_REV             0x0001U   /* Core revision r0p1 */
#define __MPU_PRESENT             0U        /* no MPU present */
#define __VTOR_PRESENT            1U        /* no VTOR present */
#define __NVIC_PRIO_BITS          2U        /* Number of Bits used for Priority Levels */
#define __Vendor_SysTickConfig    0U        /* Set to 1 if different SysTick Config is used */

#include "cmsis_armcc.h"
#include "core_cm0plus.h"                   /* Processor and core peripherals */
#include "system_ARMCM0plus.h"              /* System Header */


/* --------  End of section using anonymous unions and disabling warnings  -------- */
#if   defined (__CC_ARM)
  #pragma pop
#elif defined (__ICCARM__)
  /* leave anonymous unions enabled */
#elif (defined(__ARMCC_VERSION) && (__ARMCC_VERSION >= 6010050))
  #pragma clang diagnostic pop
#elif defined (__GNUC__)
  /* anonymous unions are enabled by default */
#elif defined (__TMS470__)
  /* anonymous unions are enabled by default */
#elif defined (__TASKING__)
  #pragma warning restore
#elif defined (__CSMC__)
  /* anonymous unions are enabled by default */
#else
  #warning Not supported compiler type
#endif


#ifdef __cplusplus
}
#endif

#endif  /* __CORE_IRQ_NUMBERS_H__ */
