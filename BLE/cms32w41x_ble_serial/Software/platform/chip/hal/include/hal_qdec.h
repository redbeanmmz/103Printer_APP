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
 * @file    hal_qdec.h
 *
 * @brief    -
 *
 *****************************************************************************
*/

#ifndef __HAL_QDEC_H__
#define __HAL_QDEC_H__

#define HAL_QDEC_AXIS_NUM       3

enum QDEC
{
	HAL_QDEC_X = 1<<0,
	HAL_QDEC_Y = 1<<1,
	HAL_QDEC_Z = 1<<2,
};

enum QDEC_INT_CFG
{
    HAL_QDEC_X_CNT_OF_MASK      = (1<<0),
    HAL_QDEC_X_CNT_UF_MASK      = (1<<1),
    HAL_QDEC_X_EVENT_MASK       = (1<<2),
    HAL_QDEC_Y_CNT_OF_MASK      = (1<<3),
    HAL_QDEC_Y_CNT_UF_MASK      = (1<<4),
    HAL_QDEC_Y_EVENT_MASK       = (1<<5),
    HAL_QDEC_Z_CNT_OF_MASK      = (1<<6),
    HAL_QDEC_Z_CNT_UF_MASK      = (1<<7),
    HAL_QDEC_Z_EVENT_MASK       = (1<<8),
};

typedef struct
{
	uint8_t  qdec_a;
	uint8_t  qdec_b;
	uint8_t  qdec_mode;   
}qdec_port_t;

typedef struct
{
	uint8_t qdec_events_count_x;
	uint8_t qdec_events_count_y;
	uint8_t qdec_events_count_z;
}qdec_events_count_trigger_interrupt_t;

typedef struct
{
	bool clock_en;
	bool clock_div_en;
	bool clock_div;
}qdec_clock_t;

/// Quad decoder initialization struct
typedef struct
{

    /// Channel X port selection
    qdec_port_t chx_sel;

    /// Channel Y port selection
    qdec_port_t chy_sel;

    /// Channel Z port selection
    qdec_port_t chz_sel;

    /// Clock divider
    qdec_clock_t qdec_clockdiv;
	
	qdec_clock_t debounce_clockdiv;

    /// Number of events before interrupt
    qdec_events_count_trigger_interrupt_t qdec_events_count_to_trigger_interrupt;
} qdec_dec_init_params_t;

void hal_qdec_isr(void);
/**
**************************************************************************************
* @brief  Initial qdec module
* @param  qdec_init_params: qdec parameters
					qdec:x,y,z
* @return none
**************************************************************************************
*/
uint8_t hal_qdec_init(const qdec_dec_init_params_t*qdec_init_params,uint8_t qdec);

/**
**************************************************************************************
* @brief  start QDEC 
* @param  qdec:qdec channle select
* @return none
**************************************************************************************
*/
void hal_qdec_start(uint8_t qdec);

/**
**************************************************************************************
* @brief  stop QDEC 
* @param  qdec:qdec channle select
* @return 0 success, others error
**************************************************************************************
*/
void hal_qdec_stop(uint8_t qdec);

/**
**************************************************************************************
* @brief  get QDEC cnt value
* @param  qdec:qdec channle select
* @return value
**************************************************************************************
*/
uint16_t hal_qdec_get_cnt_value(uint8_t qdec);

/**
**************************************************************************************
* @brief  enable QDEC irq
* @param  qdec_int_mask: interrupt mask
					qdec_handler: interrupt handler
* @return none
**************************************************************************************
*/
void hal_qdec_irq_open(uint32_t int_mask, void(*qdec_out_cb)(void));
#endif






