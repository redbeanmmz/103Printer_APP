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
 * @file    hal_pwm.c
 *
 * @brief    -
 *
 *****************************************************************************
*/

#include "co_types.h"
#include "hal_common.h"
#include "hal_pwm.h"
#include "register.h"
#include "core_irq_number.h"
#include "hal_irq.h"


void (*g_pwm_irq_cb)(void) = NULL;

__WEAK__ void hal_pwm_isr(void)
{
    if(g_pwm_irq_cb != NULL)
    {
        g_pwm_irq_cb();
    }
	NVIC_ClearPendingIRQ(PWM_IRQn);
}

void hal_pwm_irq_open(uint32_t int_mask, void(*pwm_out_cb)(void))
{
    g_pwm_irq_cb = pwm_out_cb;
    hwp_pwm->pwm_imr.v = int_mask;
    
    HAL_IRQ_HANDLER_SET(PWM_IRQn, (uint32_t)hal_pwm_isr);
    HAL_ENABLE_IRQ(PWM_IRQn);
}

void hal_pwm_config(pwm_clk_t *p_clk, pwm_config_t *p_cfg)
{
    //open module clock first.
    hwp_clk_rst->resetn_src0.v |= CLKRST_RESETN_SRC0_REG_PWM_PRESETN | CLKRST_RESETN_SRC0_REG_PWM_RESETN;
    hwp_clk_rst->apb0_clk_enable_cfg.v |= CLKRST_APB0_CLK_ENABLE_CFG_REG_PWM_PCLK_EN | CLKRST_APB0_CLK_ENABLE_CFG_REG_PWM_OSC_CLK_EN;

    hwp_pwm->pwm_clk_div.b.clk_sel = p_clk->clk_source;
    hwp_pwm->pwm_clk_div.b.clk_div = p_clk->clk_div;
    hwp_pwm->pwm_clk_div.b.clk_div_ld = 1;   
    
	hwp_pwm->pwm_ctrl2.b.pwm_invert &= ~((1)<<(p_cfg->pwm_ch));
	hwp_pwm->pwm_ctrl2.b.pwm_invert |= 1<<p_cfg->pwm_ch;
    
	if(p_cfg->pwm_ch == HAL_CH_PWM_0 || p_cfg->pwm_ch == HAL_CH_PWM_4)
	{
	    hwp_pwm->pwm_period_cfg[0].b.pwm_gp_period = p_cfg->pwm_period; 

	    if(p_cfg->pwm_ch == HAL_CH_PWM_0)
	    {
	        hwp_pwm->pwm_duty_cfg[0].b.pwm_duty_0 = (uint16_t)p_cfg->duty;
        }
        else
	    {
	        hwp_pwm->pwm_duty_cfg[0].b.pwm_duty_1 = (uint16_t)p_cfg->duty;
	    }
        
        hwp_pwm->pwm_ctrl1.b.pwm_gp_type &= ~((1)<<(HAL_CH_PWM_0));
        hwp_pwm->pwm_ctrl1.b.pwm_gp_type |= (p_cfg->pwm_type)<<(HAL_CH_PWM_0);
        hwp_pwm->pwm_ctrl1.b.pwm_gp_mode |= (1)<<(HAL_CH_PWM_0);
	    hwp_pwm->pwm_ctrl3.b.pwm_load = (1)<<(HAL_CH_PWM_0);
	}
	else if(p_cfg->pwm_ch == HAL_CH_PWM_1 || p_cfg->pwm_ch == HAL_CH_PWM_5)
	{
	    hwp_pwm->pwm_period_cfg[1].b.pwm_gp_period = p_cfg->pwm_period; 

	    if(p_cfg->pwm_ch == HAL_CH_PWM_1)
	    {
	        hwp_pwm->pwm_duty_cfg[1].b.pwm_duty_0 = (uint16_t)p_cfg->duty;
        }
        else
	    {
	        hwp_pwm->pwm_duty_cfg[1].b.pwm_duty_1 = (uint16_t)p_cfg->duty;
	    }
        
        hwp_pwm->pwm_ctrl1.b.pwm_gp_type &= ~((1)<<(HAL_CH_PWM_1));
        hwp_pwm->pwm_ctrl1.b.pwm_gp_type |= (p_cfg->pwm_type)<<(HAL_CH_PWM_1);
        hwp_pwm->pwm_ctrl1.b.pwm_gp_mode |= (1)<<(HAL_CH_PWM_1);
        hwp_pwm->pwm_ctrl3.b.pwm_load = (1)<<(HAL_CH_PWM_1);
	}
    else if(p_cfg->pwm_ch == HAL_CH_PWM_2 || p_cfg->pwm_ch == HAL_CH_PWM_6)
	{
	    hwp_pwm->pwm_period_cfg[2].b.pwm_gp_period = p_cfg->pwm_period; 

	    if(p_cfg->pwm_ch == HAL_CH_PWM_2)
	    {
	        hwp_pwm->pwm_duty_cfg[2].b.pwm_duty_0 = (uint16_t)p_cfg->duty;
        }
        else
	    {
	        hwp_pwm->pwm_duty_cfg[2].b.pwm_duty_1 = (uint16_t)p_cfg->duty;
	    }
			
        hwp_pwm->pwm_ctrl1.b.pwm_gp_type &= ~((1)<<(HAL_CH_PWM_2));
        hwp_pwm->pwm_ctrl1.b.pwm_gp_type |= (p_cfg->pwm_type)<<(HAL_CH_PWM_2);
        hwp_pwm->pwm_ctrl1.b.pwm_gp_mode |= ((1)<<(HAL_CH_PWM_2));
        hwp_pwm->pwm_ctrl3.b.pwm_load = (1)<<(HAL_CH_PWM_2);
	}
    else if(p_cfg->pwm_ch == HAL_CH_PWM_3 || p_cfg->pwm_ch == HAL_CH_PWM_7)
	{
	    hwp_pwm->pwm_period_cfg[3].b.pwm_gp_period = p_cfg->pwm_period; 

	    if(p_cfg->pwm_ch == HAL_CH_PWM_3)
	    {
	        hwp_pwm->pwm_duty_cfg[3].b.pwm_duty_0 = (uint16_t)p_cfg->duty;
        }
        else
	    {
	        hwp_pwm->pwm_duty_cfg[3].b.pwm_duty_1 = (uint16_t)p_cfg->duty;
	    }
        
        hwp_pwm->pwm_ctrl1.b.pwm_gp_type &= ~((1)<<(HAL_CH_PWM_3));
        hwp_pwm->pwm_ctrl1.b.pwm_gp_type |= (p_cfg->pwm_type)<<(HAL_CH_PWM_3);
        hwp_pwm->pwm_ctrl1.b.pwm_gp_mode |= (1)<<(HAL_CH_PWM_3);
        hwp_pwm->pwm_ctrl3.b.pwm_load = (1)<<(HAL_CH_PWM_3);
	}
}

void hal_pwm_set_period_duty(uint8_t ch, uint16_t period, uint16_t duty)
{
    if(ch == HAL_CH_PWM_0 || ch == HAL_CH_PWM_4)
	{
	    hwp_pwm->pwm_period_cfg[0].b.pwm_gp_period = period; 

        if(ch == HAL_CH_PWM_0)
        {
            hwp_pwm->pwm_duty_cfg[0].b.pwm_duty_0 = (uint16_t)duty;
        }
        else
        {
            hwp_pwm->pwm_duty_cfg[0].b.pwm_duty_1 = (uint16_t)duty;
        }

        hwp_pwm->pwm_ctrl3.b.pwm_load = (1)<<(HAL_CH_PWM_0);
	}	
    else if(ch == HAL_CH_PWM_1 || ch == HAL_CH_PWM_5)
	{
        hwp_pwm->pwm_period_cfg[1].b.pwm_gp_period = period; 

        if(ch == HAL_CH_PWM_1)
        {
            hwp_pwm->pwm_duty_cfg[1].b.pwm_duty_0 = (uint16_t)duty;
        }
        else
        {
            hwp_pwm->pwm_duty_cfg[1].b.pwm_duty_1 = (uint16_t)duty;
        }
	    
        hwp_pwm->pwm_ctrl3.b.pwm_load = (1)<<(HAL_CH_PWM_1);
	}	
    else if(ch == HAL_CH_PWM_2 || ch == HAL_CH_PWM_6)
	{
        hwp_pwm->pwm_period_cfg[2].b.pwm_gp_period = period; 

        if(ch == HAL_CH_PWM_2)
        {
            hwp_pwm->pwm_duty_cfg[2].b.pwm_duty_0 = (uint16_t)duty;
        }
        else
        {
            hwp_pwm->pwm_duty_cfg[2].b.pwm_duty_1 = (uint16_t)duty;
        }

		hwp_pwm->pwm_ctrl3.b.pwm_load = (1)<<(HAL_CH_PWM_2);
	}
    else if(ch == HAL_CH_PWM_3 || ch == HAL_CH_PWM_7)
    {
        hwp_pwm->pwm_period_cfg[3].b.pwm_gp_period = period; 

        if(ch == HAL_CH_PWM_3)
        {
            hwp_pwm->pwm_duty_cfg[3].b.pwm_duty_0 = (uint16_t)duty;
        }
        else
        {
            hwp_pwm->pwm_duty_cfg[3].b.pwm_duty_1 = (uint16_t)duty;
        }
	    
		hwp_pwm->pwm_ctrl3.b.pwm_load = (1)<<(HAL_CH_PWM_3);
    }
}

void hal_pwm_com_config(pwm_clk_t *p_clk, pwm_com_config_t * p_config)
{
    hwp_pwm->pwm_clk_div.b.clk_sel = p_clk->clk_source;
    hwp_pwm->pwm_clk_div.b.clk_div = p_clk->clk_div;
    
    hwp_pwm->pwm_clk_div.b.clk_div_ld = 1;   
    hwp_pwm->pwm_ctrl1.b.dead_time_width = p_config->deadtime;
	
    if(p_config->pwm_ch == HAL_CH_PWM_0 || p_config->pwm_ch == HAL_CH_PWM_4)
    {
        hwp_pwm->pwm_ctrl2.b.pwm_invert &= ~((1)<<(HAL_CH_PWM_0));
        hwp_pwm->pwm_ctrl2.b.pwm_invert |= (p_config->invert)<<HAL_CH_PWM_0;
        
        hwp_pwm->pwm_ctrl2.b.pwm_invert &= ~((1)<<(HAL_CH_PWM_4));
        hwp_pwm->pwm_ctrl2.b.pwm_invert |= (p_config->invert)<<HAL_CH_PWM_4;
        
        hwp_pwm->pwm_ctrl1.b.pwm_gp_mode &= 0x0E;
        hwp_pwm->pwm_period_cfg[0].b.pwm_gp_period = p_config->pwm_period; 

        hwp_pwm->pwm_duty_cfg[0].b.pwm_duty_0 = (uint16_t)p_config->duty;
        hwp_pwm->pwm_duty_cfg[0].b.pwm_duty_1 = (uint16_t)p_config->duty;
        
        hwp_pwm->pwm_ctrl1.b.pwm_gp_type &= ~((1)<<(HAL_CH_PWM_0));
        hwp_pwm->pwm_ctrl1.b.pwm_gp_type |= (p_config->pwm_type)<<(HAL_CH_PWM_0);
        hwp_pwm->pwm_ctrl1.b.pwm_gp_mode &= ~((1)<<(HAL_CH_PWM_0));
		//hwp_pwm->pwm_ctrl1.b.pwm_gp_mode |= (pwm_config.pwm_mode)<<(HAL_CH_PWM_0);
        hwp_pwm->pwm_ctrl3.b.pwm_load = (1)<<(HAL_CH_PWM_0);
        hwp_pwm->pwm_ctrl1.b.pwm_gp_dt_en |= 1;
    }
    else if(p_config->pwm_ch == HAL_CH_PWM_1 || p_config->pwm_ch == HAL_CH_PWM_5)
    {
        hwp_pwm->pwm_ctrl2.b.pwm_invert &= ~((1)<<(HAL_CH_PWM_1));
        hwp_pwm->pwm_ctrl2.b.pwm_invert |= (p_config->invert)<<HAL_CH_PWM_1;
        
        hwp_pwm->pwm_ctrl2.b.pwm_invert &= ~((1)<<(HAL_CH_PWM_5));
        hwp_pwm->pwm_ctrl2.b.pwm_invert |= (p_config->invert)<<HAL_CH_PWM_5;
        
        hwp_pwm->pwm_ctrl1.b.pwm_gp_mode &= 0x0D;
        hwp_pwm->pwm_period_cfg[1].b.pwm_gp_period = p_config->pwm_period; 

        hwp_pwm->pwm_duty_cfg[1].b.pwm_duty_0 = (uint16_t)p_config->duty;
        hwp_pwm->pwm_duty_cfg[1].b.pwm_duty_1 = (uint16_t)p_config->duty;
        
        hwp_pwm->pwm_ctrl1.b.pwm_gp_type &= ~((1)<<(HAL_CH_PWM_1));
        hwp_pwm->pwm_ctrl1.b.pwm_gp_type |= (p_config->pwm_type)<<(HAL_CH_PWM_1);
        
        hwp_pwm->pwm_ctrl1.b.pwm_gp_mode &= ~((1)<<(HAL_CH_PWM_1));
        //hwp_pwm->pwm_ctrl1.b.pwm_gp_mode |= (pwm_config.pwm_mode)<<(HAL_CH_PWM_1);
        hwp_pwm->pwm_ctrl3.b.pwm_load = (1)<<(HAL_CH_PWM_1);
        hwp_pwm->pwm_ctrl1.b.pwm_gp_dt_en |= 2;
    }
    else if(p_config->pwm_ch == HAL_CH_PWM_2 || p_config->pwm_ch == HAL_CH_PWM_6)
    {
        hwp_pwm->pwm_ctrl1.b.pwm_gp_mode &= 0x0B;
        hwp_pwm->pwm_period_cfg[2].b.pwm_gp_period = p_config->pwm_period; 

        hwp_pwm->pwm_duty_cfg[2].b.pwm_duty_0 = (uint16_t)p_config->duty;
        hwp_pwm->pwm_duty_cfg[2].b.pwm_duty_1 = (uint16_t)p_config->duty;
        
        hwp_pwm->pwm_ctrl1.b.pwm_gp_type &= ~((1)<<(HAL_CH_PWM_2));
        hwp_pwm->pwm_ctrl1.b.pwm_gp_type |= (p_config->pwm_type)<<(HAL_CH_PWM_2);
        
        hwp_pwm->pwm_ctrl1.b.pwm_gp_mode &= ~((1)<<(HAL_CH_PWM_2));
        //hwp_pwm->pwm_ctrl1.b.pwm_gp_mode |= (pwm_config.pwm_mode)<<(HAL_CH_PWM_2);
        hwp_pwm->pwm_ctrl3.b.pwm_load = (1)<<(HAL_CH_PWM_2);
        hwp_pwm->pwm_ctrl1.b.pwm_gp_dt_en |= 4;
    }
	else if(p_config->pwm_ch == HAL_CH_PWM_3 || p_config->pwm_ch == HAL_CH_PWM_7)
	{
        hwp_pwm->pwm_ctrl1.b.pwm_gp_mode &= 0x07;
        hwp_pwm->pwm_period_cfg[3].b.pwm_gp_period = p_config->pwm_period; 

        hwp_pwm->pwm_duty_cfg[3].b.pwm_duty_0 = (uint16_t)p_config->duty;
        hwp_pwm->pwm_duty_cfg[3].b.pwm_duty_1 = (uint16_t)p_config->duty;
        
        hwp_pwm->pwm_ctrl1.b.pwm_gp_type &= ~((1)<<(HAL_CH_PWM_3));
        hwp_pwm->pwm_ctrl1.b.pwm_gp_type |= (p_config->pwm_type)<<(HAL_CH_PWM_3);
        
        hwp_pwm->pwm_ctrl1.b.pwm_gp_mode &= ~((1)<<(HAL_CH_PWM_3));
        hwp_pwm->pwm_ctrl1.b.pwm_gp_mode |= (p_config->pwm_mode)<<(HAL_CH_PWM_3);
        
        hwp_pwm->pwm_ctrl3.b.pwm_load = (1)<<(HAL_CH_PWM_3);
        hwp_pwm->pwm_ctrl1.b.pwm_gp_dt_en |= 8;
	}
}

void hal_pwm_com_set_period_duty(uint8_t ch,uint16_t period,uint16_t duty)
{
    if(ch == HAL_CH_PWM_0 || ch == HAL_CH_PWM_4)
	{
		hwp_pwm->pwm_ctrl1.b.pwm_gp_mode &= 0x0E;
        hwp_pwm->pwm_period_cfg[0].b.pwm_gp_period = period; 

        hwp_pwm->pwm_duty_cfg[0].b.pwm_duty_0 = duty;
        hwp_pwm->pwm_duty_cfg[0].b.pwm_duty_1 = duty;
		hwp_pwm->pwm_ctrl3.b.pwm_load = (1)<<(HAL_CH_PWM_0);
	}
    else if(ch == HAL_CH_PWM_1 || ch == HAL_CH_PWM_5)
	{
        hwp_pwm->pwm_ctrl1.b.pwm_gp_mode &= 0x0D;
        hwp_pwm->pwm_period_cfg[1].b.pwm_gp_period = period; 
		
        hwp_pwm->pwm_duty_cfg[1].b.pwm_duty_0 = (uint16_t)duty;
        hwp_pwm->pwm_duty_cfg[1].b.pwm_duty_1 = (uint16_t)duty;
        hwp_pwm->pwm_ctrl3.b.pwm_load = (1)<<(HAL_CH_PWM_1);
    }
    else if(ch == HAL_CH_PWM_2 || ch == HAL_CH_PWM_6)
    {
        hwp_pwm->pwm_ctrl1.b.pwm_gp_mode &= 0x0B;
        hwp_pwm->pwm_period_cfg[2].b.pwm_gp_period = period; 
		
        hwp_pwm->pwm_duty_cfg[2].b.pwm_duty_0 = (uint16_t)duty;
        hwp_pwm->pwm_duty_cfg[2].b.pwm_duty_1 = (uint16_t)duty;
        hwp_pwm->pwm_ctrl3.b.pwm_load = (1)<<(HAL_CH_PWM_2);
    }
    else if(ch == HAL_CH_PWM_3 || ch == HAL_CH_PWM_7)
	{
        hwp_pwm->pwm_ctrl1.b.pwm_gp_mode &= 0x07;
        hwp_pwm->pwm_period_cfg[3].b.pwm_gp_period = period; 
		
        hwp_pwm->pwm_duty_cfg[3].b.pwm_duty_0 = (uint16_t)duty;
        hwp_pwm->pwm_duty_cfg[3].b.pwm_duty_1 = (uint16_t)duty;
        hwp_pwm->pwm_ctrl3.b.pwm_load = (1)<<(HAL_CH_PWM_3);
    }
}

void hal_pwm_ramp_config(uint8_t high_time,uint8_t low_time,uint8_t down_step,uint8_t up_step)
{
    hwp_pwm->pwm_ramp_cfg1.v = high_time|(low_time<<8)|(down_step<<16)|(up_step<<24);
    hwp_pwm->pwm_ramp_cfg2.b.pwm_ramp_en = 0x11;
}

void hal_pwm_oen_mode(uint8_t pwm_ch,uint8_t mode)
{
    switch(pwm_ch)
    {
        case 0:
            hwp_pwm->pwm_ctrl2.b.pwm0_oen_mode = mode ;
            break;
        case 1:
            hwp_pwm->pwm_ctrl2.b.pwm1_oen_mode = mode ;
            break;
        case 2:
            hwp_pwm->pwm_ctrl2.b.pwm2_oen_mode = mode ;
            break;
        case 3:
            hwp_pwm->pwm_ctrl2.b.pwm3_oen_mode = mode ;
            break;
        case 4:
            hwp_pwm->pwm_ctrl2.b.pwm4_oen_mode = mode ;
            break;
        case 5:
            hwp_pwm->pwm_ctrl2.b.pwm5_oen_mode = mode ;
            break;
        case 6:
            hwp_pwm->pwm_ctrl2.b.pwm6_oen_mode = mode ;
            break;
        case 7:
            hwp_pwm->pwm_ctrl2.b.pwm7_oen_mode = mode ;
            break;
        default:
            break;
    }
    
}

void hal_pwm_enable(uint8_t pwm_ch)
{
    hwp_pwm->pwm_ctrl4.b.pwm_en  |=  1<<pwm_ch;
}

void hal_pwm_disable(uint8_t pwm_ch)
{
    hwp_pwm->pwm_ctrl4.b.pwm_en  &= ~(1<<pwm_ch);
}

bool hal_pwm_get_status(uint8_t pwm_ch)
{
    return (hwp_pwm->pwm_status.v &((1<<pwm_ch)))>>(pwm_ch);
}

void hal_pwm_pin_remap(uint8_t pwm_remap_ch,uint8_t pwm_io)
{
	if((pwm_remap_ch>7) || (pwm_io>7))
		return;
	
    hwp_sys_ctrl->pwm_remap.v &= ~((7)<<(pwm_io*3));
	hwp_sys_ctrl->pwm_remap.v |= (pwm_remap_ch)<<(pwm_io*3);
}

