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
 * @file    hal_gpt.c
 *
 * @brief    -
 *
 *****************************************************************************
*/

#include "co_types.h"
#include "register.h"
#include "core_irq_number.h"
#include "hal_irq.h"
#include "hal_pmu.h"
#include "hal_timers.h"

uint16_t g_gpt_pre_div = 0;
void (*g_gpt_timer_irq_cb)(void);

void hal_gpt_timer_irq(void)
{
    hwp_clk_rst->resetn_src1.b.reg_gpt_rstb = 0;

    hwp_gpt->icr.b.cnt_underflow = 1;
    
    hwp_gpt->cnt_en.b.stop = 1;
    
    hwp_clk_rst->resetn_src1.b.reg_gpt_rstb = 1;
    
    if(g_gpt_timer_irq_cb != NULL)
    {
        g_gpt_timer_irq_cb();
    }
}


void hal_gpt_timer_open(void(*timer_out_cb)(void))
{
    hwp_clk_rst->gpt_clk_cfg.b.reg_gpt_clk_t0_sel = 0;
    hwp_clk_rst->gpt_clk_cfg.b.reg_gpt_clk_t0_sel_en = 1;

    g_gpt_timer_irq_cb = timer_out_cb;

    // to use 1Hz, (xtal freq) / (2^2*g_gpt_pre_div)
    switch(hal_pmu_get_xtal_type())
    {
        case 0:
            g_gpt_pre_div = 8000;
            break;
        case 1:
            g_gpt_pre_div = 6000;
            break;
        case 2:
            g_gpt_pre_div = 4000;
            break;
        case 3:
            g_gpt_pre_div = 2000;
            break; 
    }

    HAL_IRQ_HANDLER_SET(GPT_IRQn, (uint32_t)hal_gpt_timer_irq);
    HAL_ENABLE_IRQ(GPT_IRQn);
}

void hal_gpt_timer_reload(uint32_t ms)
{
    if( ms > 3 && ms < 1000)
    {
        ms -= 2;
    }
    
    hwp_gpt->clk_ctrl.v = GPT_CLK_CTRL_PREDIV(g_gpt_pre_div)|GPT_CLK_CTRL_DIV(2)|GPT_CLK_CTRL_SEL(2) | GPT_CLK_CTRL_GATE;
    hwp_gpt->clk_ctrl.v |= GPT_CLK_CTRL_PREDIV_LD|GPT_CLK_CTRL_DIV_LD;
    
    hwp_gpt->cnt_ctrl.v &= ~(GPT_CNT_CTRL_CNT_MODE_MASK | GPT_CNT_CTRL_RUN_MODE_MASK);
	hwp_gpt->cnt_ctrl.v |= GPT_CNT_CTRL_CNT_MODE(1) | GPT_CNT_CTRL_RUN_MODE(0);
    
    hwp_gpt->reload_up.v    = ms;
    hwp_gpt->shadow_load.v |= 0x40;
    hwp_gpt->cnt_en.b.start = 1;
}

void hal_gpt_timer_start(uint32_t ms)
{
    if( ms > 3 && ms < 1000)
    {
        ms -= 2;
    }

    hwp_gpt->imr.b.cnt_underflow = 0;
    hwp_gpt->cnt_en.b.reset = 1;
    
    /*reset first or else reload_up can't be set.*/
    hwp_clk_rst->resetn_src1.b.reg_gpt_rstb = 0;
    hwp_clk_rst->resetn_src1.b.reg_gpt_rstb = 1;

    hwp_gpt->clk_ctrl.v = GPT_CLK_CTRL_PREDIV(g_gpt_pre_div)|GPT_CLK_CTRL_DIV(2)|GPT_CLK_CTRL_SEL(2) | GPT_CLK_CTRL_GATE;
    hwp_gpt->clk_ctrl.v |= GPT_CLK_CTRL_PREDIV_LD|GPT_CLK_CTRL_DIV_LD;
    
    hwp_gpt->cnt_ctrl.v &= ~(GPT_CNT_CTRL_CNT_MODE_MASK | GPT_CNT_CTRL_RUN_MODE_MASK);
	hwp_gpt->cnt_ctrl.v |= GPT_CNT_CTRL_CNT_MODE(1) | GPT_CNT_CTRL_RUN_MODE(0);
    
    hwp_gpt->imr.b.cnt_underflow = 1;

    hwp_gpt->reload_up.v    = ms;
    hwp_gpt->shadow_load.v |= 0x40;
    hwp_gpt->shadow_sync.v |= 0x40;
    
    hwp_gpt->cnt_en.b.start = 1;
}


uint32_t hal_gpt_timer_get_current(void)
{
    return hwp_gpt->current.v;
}

void hal_gpt_timer_stop(void)
{
    hwp_gpt->cnt_en.b.stop = 1;
}

void hal_gpt_timer_wakeup(void)
{
    hwp_clk_rst->gpt_clk_cfg.b.reg_gpt_clk_t0_sel = 0;
    hwp_clk_rst->gpt_clk_cfg.b.reg_gpt_clk_t0_sel_en = 1;
    hwp_clk_rst->apb1_clk_enable_cfg.b.reg_gpt_pclk_en = 1;
    HAL_ENABLE_IRQ(GPT_IRQn);
}

void  hal_gpt_init(uint8_t  div, uint16_t  prediv, uint8_t clk_sel)
{
    // freq = clk / (fpre/2^div) / (pre + 1)
    // div = 3'h0, 0,1,.. 6,7
    // pre = 16'h7, 0,1,... (2^16 - 1)
    // clk_sel: 0x01: set outside clk as clk input; 0x02:select pclk
    hwp_gpt->clk_ctrl.b.invert = 0;         // invert = 0
    hwp_gpt->clk_ctrl.b.gate = 1;           // counter clock enable
    hwp_gpt->clk_ctrl.b.sel = clk_sel;         // 0x01: set outside clk as clk input; 0x02:select pclk
    hwp_gpt->clk_ctrl.b.div = div;            // div = 0
    hwp_gpt->clk_ctrl.b.prediv = prediv;         // pre divider, 0:no devider
    hwp_gpt->clk_ctrl.b.prediv_ld = 1;      // prediv_ld = 1  
    hwp_gpt->clk_ctrl.b.prediv_ld = 0;      // prediv_ld = 0    
    hwp_gpt->clk_ctrl.b.div_ld = 1;         // div_ld = 0
    hwp_gpt->clk_ctrl.b.div_ld = 0;         // div_ld = 0
    
    hwp_gpt->cnt_ctrl.b.chtrig_reset_cnt_en = 0;    // Enable counter;
    hwp_gpt->cnt_ctrl.b.run_mode = 2;   // 1:repeat; 2:Free run
    hwp_gpt->cnt_ctrl.b.cnt_mode = 0;   // 0:count up
    hwp_gpt->reload_up.b.cfg = 0;       // Clear counter;
//    hwp_gpt->cnt_en.b.start = 1;        // Counter Start
}
///
void  hal_gpt_reset_cnt(void)
{
        hwp_gpt->cnt_en.b.reset = 1;
        hwp_gpt->cnt_en.b.reset = 0;
}

void  hal_gpt_stop_cnt(void)
{
    hwp_gpt->cnt_en.b.stop = 1;        // Counter Stop
}

void  hal_gpt_start_cnt(void)
{
    hwp_gpt->cnt_en.b.start = 1;        // Counter Start
}

