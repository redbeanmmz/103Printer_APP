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
 * @file    hal_gpio.c
 *
 * @brief    -
 *
 *****************************************************************************
*/

#include "co_types.h"
#include "chip_defs.h"
#include "core_irq_number.h"
#include "hal_irq.h"
#include "hal_gpio.h"
#include "register.h"


typedef void(*gpio_irq_cb_t)(uint8_t gpio_num);

extern gpio_irq_cb_t gpio_callback[GPIO_NUM_RESERVED];

void hal_gpio_open(const hal_gpio_cfg_t* cfg)
{
    ///input/output selection
    if(cfg->gpio_num >= GPIO_NUM_RESERVED)
    {
        return ;
    }

    if(cfg->input)
    {
        hwp_gpio->outenclr_cfg.b.outenclr = (1U << cfg->gpio_num);
    }
    else
    {
        if(cfg->out_value)
        {
            hwp_gpio->dataout_cfg.v |= (uint32_t)(1U << cfg->gpio_num);
        }
        else
        {
            hwp_gpio->dataout_cfg.v &= ~(uint32_t)(1U << cfg->gpio_num);
        }
        
        hwp_gpio->outenset_cfg.b.outenset = (1U << cfg->gpio_num);
    }

    if(cfg->int_cfg & HAL_GPIO_INT_DFT_EN)
    {
        if(cfg->int_cfg & HAL_GPIO_INT_LEVEL)      ///true:level detect mode; false:edge detect mode  
        {
            hwp_gpio->inttypeclr_cfg.v = (1U << cfg->gpio_num); 

            if(cfg->int_cfg & HAL_GPIO_INT_RISING) /// true:gpio in high or rising active; false:in low or falling active
            {
                hwp_gpio->intpolset_cfg.v = (1U << cfg->gpio_num);
            }
            else 
            {
                hwp_gpio->intpolclr_cfg.v = (1U << cfg->gpio_num);
            }
        }
        else
        {
            hwp_gpio->inttypeset_cfg.v = (1U << cfg->gpio_num); 
           
            if(cfg->int_cfg & HAL_GPIO_INT_RISING) ///true: gpio in high or rising active;   false:in low or falling active
            {
                hwp_gpio->intpolset_cfg.v = (1U << cfg->gpio_num);
            }
            else 
            {
                hwp_gpio->intpolclr_cfg.v = (1U << cfg->gpio_num);
            }
        }
        
        hwp_gpio->intenset_cfg.v = (1U << cfg->gpio_num);
    }
    else
    {
        hwp_gpio->intenclr_cfg.v = (1U << cfg->gpio_num);
    }
    
    if(cfg->callback != NULL)
    {
        gpio_callback[cfg->gpio_num] = cfg->callback;
    }
    else
    {
        gpio_callback[cfg->gpio_num] = NULL;
    }

    hal_gpio_function_select(cfg->gpio_num);
}

void hal_gpio_open_v2(const hal_gpio_cfg_t* cfg, bool wakeup)
{
    ///input/output selection
    if(cfg->gpio_num >= GPIO_NUM_RESERVED)
    {
        return ;
    }

    if(cfg->input)
    {
        hwp_gpio->outenclr_cfg.b.outenclr = (1U << cfg->gpio_num);
    }
    else
    {
    	if(!wakeup)
        {
	        if(cfg->out_value)
	        {
	            hwp_gpio->dataout_cfg.v |= (uint32_t)(1U << cfg->gpio_num);
	        }
	        else
	        {
	            hwp_gpio->dataout_cfg.v &= ~(uint32_t)(1U << cfg->gpio_num);
	        }
	        
	        hwp_gpio->outenset_cfg.b.outenset = (1U << cfg->gpio_num);
    	}
    }

    if(cfg->int_cfg & HAL_GPIO_INT_DFT_EN)
    {
        if(cfg->int_cfg & HAL_GPIO_INT_LEVEL)      ///true:level detect mode; false:edge detect mode  
        {
            hwp_gpio->inttypeclr_cfg.v = (1U << cfg->gpio_num); 

            if(cfg->int_cfg & HAL_GPIO_INT_RISING) /// true:gpio in high or rising active; false:in low or falling active
            {
                hwp_gpio->intpolset_cfg.v = (1U << cfg->gpio_num);
            }
            else 
            {
                hwp_gpio->intpolclr_cfg.v = (1U << cfg->gpio_num);
            }
        }
        else
        {
            hwp_gpio->inttypeset_cfg.v = (1U << cfg->gpio_num); 
           
            if(cfg->int_cfg & HAL_GPIO_INT_RISING) ///true: gpio in high or rising active;   false:in low or falling active
            {
                hwp_gpio->intpolset_cfg.v = (1U << cfg->gpio_num);
            }
            else 
            {
                hwp_gpio->intpolclr_cfg.v = (1U << cfg->gpio_num);
            }
        }
        
        hwp_gpio->intenset_cfg.v = (1U << cfg->gpio_num);
    }
    else
    {
        hwp_gpio->intenclr_cfg.v = (1U << cfg->gpio_num);
    }
    
    if(cfg->callback != NULL)
    {
        gpio_callback[cfg->gpio_num] = cfg->callback;
    }
    else
    {
        gpio_callback[cfg->gpio_num] = NULL;
    }
}


void hal_gpio_interrupt_init(uint8_t gpio_num, hal_gpio_irq_cfg_t* gpio_cfg)
{
    if (gpio_num < GPIO_NUM_RESERVED)
    {              
        if(gpio_cfg->level)      ///true:level detect mode; false:edge detect mode  
        {
            hwp_gpio->inttypeclr_cfg.v = (1U << gpio_num); 

            if(gpio_cfg->rising) /// true:gpio in high or rising active; false:in low or falling active
            {
               hwp_gpio->intpolset_cfg.v = (1U << gpio_num);
            }
            else 
            {
               hwp_gpio->intpolclr_cfg.v = (1U << gpio_num);
            }
        }
        else
        {
            hwp_gpio->inttypeset_cfg.v = (1U << gpio_num); 
           
           if(gpio_cfg->rising) ///true: gpio in high or rising active;   false:in low or falling active
           {
              hwp_gpio->intpolset_cfg.v = (1U << gpio_num);
           }
           else 
           {
              hwp_gpio->intpolclr_cfg.v = (1U << gpio_num);
           }
        }
        
        if(gpio_cfg->int_en)
        {
            hwp_gpio->intenset_cfg.v = (1U << gpio_num);
        }
        else
        {
            hwp_gpio->intenclr_cfg.v = (1U << gpio_num);
        }
    }
}

void hal_gpio_enable_irq(uint8_t gpio_num, uint8_t enable)
{
    if(enable)
    {
        hwp_gpio->intenset_cfg.v = (1U << gpio_num);
    }
    else
    {
        hwp_gpio->intenclr_cfg.v = (1U << gpio_num);
    }
}



