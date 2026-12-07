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
 * @file    register.h
 *
 * @brief    -
 *
 *****************************************************************************
*/

#ifndef __REGISTER_H__

#define __REGISTER_H__

#include "base_address.h"

typedef struct
{
    uint32_t     reserved;
}reg_rsvd_space_t;


#include "_reg_calendar.h"
#include "_reg_clkrst.h"

#include "_reg_debug_uart.h"
#include "_reg_gpio.h"
#include "_reg_gpt.h"
#include "_reg_abb_if.h"

#include "_reg_iomux.h"
#include "_reg_pmu_if.h"
#include "_reg_sys_ctrl.h"
#include "_reg_timer.h"
#include "_reg_sys_ifc.h"

#include "_reg_i2c.h"
#include "_reg_ir.h"
#include "_reg_keypad.h"
#include "_reg_pwm.h"
#include "_reg_qdec.h"
#include "_reg_spi.h"
#include "_reg_uart.h"


#include "_reg_audio_dma.h"
#include "_reg_audio_codec.h"

#define hwp_debug_uart          ((hwp_debug_uart_t*)REG_DEBUG_UART_BASE)
#define hwp_timer               ((hwp_timer_t*)REG_TIMER_BASE)
#define hwp_keypad              ((hwp_keypad_t*)REG_KEYPAD_BASE)
#define hwp_pwm                 ((hwp_pwm_t*)REG_PWM_BASE)
#define hwp_qdec                ((hwp_qdec_t*)REG_QDEC_BASE)
#define hwp_calendar            ((hwp_calendar_t*)REG_CALENDAR_BASE)
#define hwp_pmu_if              ((hwp_pmu_if_t*)REG_PMU_IF_BASE)
#define hwp_iomux               ((hwp_iomux_t*)REG_IOMUX_BASE)
#define hwp_clk_rst             ((hwp_clkrst_t*)REG_CLK_RST_BASE)
#define hwp_sys_ctrl            ((hwp_sys_ctrl_t*)REG_SYS_CTRL_BASE)
#define hwp_audio_codec         ((hwp_audio_codec_t*)REG_AUDIO_CODEC_BASE)
#define hwp_audio_dma           ((hwp_audio_dma_t*)REG_AUDIO_DMA_BASE)
#define hwp_abb_if              ((hwp_abb_if_t*)REG_AUDIO_IF_BASE)

#define hwp_sys_ifc             ((hwp_sys_ifc_t*)REG_SYS_IFC_BASE)
#define hwp_uart                ((hwp_uart_t*)REG_UART_BASE)
#define hwp_ir 	                ((hwp_ir_t*)REG_IR_BASE)
#define hwp_gpt                 ((hwp_gpt_t*)REG_GPT_BASE)
#define hwp_spi                 ((hwp_spi_t*)REG_SPI_BASE)
#define hwp_i2c                 ((hwp_i2c_t*)REG_I2C_BASE)

#define hwp_gpio                ((hwp_gpio_t*)REG_GPIO_BASE)

#endif





