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
 * @file    hal_i2c_master.c
 *
 * @brief    -
 *
 *****************************************************************************
*/

#include "hal_common.h"
#include "hal_i2c_master.h"
#include "sys_trace.h"
#include "hal_irq.h"

void (*g_i2c_irq_cb)(void)=NULL;


/**
* @brief  I2C interrupt handler,__RAM_CODE__ means can run in RAM for speed
* @param  
* @return none
*/
__WEAK__ void hal_i2c_mst_isr(void)
{
	volatile uint32_t status;

	status = hwp_i2c->int_status.v;

	co_printf("I2C status %d\r\n",status);
    
    if(g_i2c_irq_cb != NULL)
    {
        g_i2c_irq_cb();
    }
    
	NVIC_ClearPendingIRQ(I2C_IRQn);
}

void hal_i2c_mst_irq_open(uint32_t int_mask, void(*i2c_out_cb)(void))
{
    g_i2c_irq_cb = i2c_out_cb;
    hwp_i2c->int_msk.v = int_mask;
    
    HAL_IRQ_HANDLER_SET(I2C_IRQn, (uint32_t)hal_i2c_mst_isr);
    HAL_ENABLE_IRQ(I2C_IRQn);
}

uint8_t hal_i2c_master_init(uint8_t speed, uint32_t slave_addr)
{
    hal_i2c_disable();
	
    hwp_clk_rst->apb1_clk_enable_cfg.b.reg_dw_i2c_pclk_en = 1;
    hwp_clk_rst->apb1_clk_enable_cfg.b.reg_dw_i2c_ic_clk_en = 1;

    hwp_clk_rst->resetn_src0.b.reg_dw_i2c_ic_rst_n = 0;
    hwp_clk_rst->resetn_src0.b.reg_dw_i2c_presetn = 0;
    hwp_clk_rst->resetn_src0.b.reg_dw_i2c_ic_rst_n = 1;
    hwp_clk_rst->resetn_src0.b.reg_dw_i2c_presetn = 1;

    hwp_clk_rst->i2c_root_clk_cfg.b.reg_i2c_root_clk_div = 1;
	hwp_clk_rst->i2c_root_clk_cfg.b.reg_i2c_root_clk_en = 1;
    hwp_clk_rst->i2c_root_clk_cfg.b.reg_i2c_root_clk_cfg = 1;

    if(speed == HAL_I2C_BPS_100K)
    {
        /*100K*/
        hwp_i2c->ctrl.b.speed = 1;   //standard mode
        hwp_i2c->scl_clk_hi.b.ic_ss_scl_hcnt  = 160;
		hwp_i2c->scl_clk_low.b.ic_ss_scl_lcnt = 160;
    }
    else 
    {
        /*400K*/
        hwp_i2c->ctrl.b.speed = 2;   //Fast mode
        hwp_i2c->scl_clk_hi.b.ic_ss_scl_hcnt  = 35;
		hwp_i2c->scl_clk_low.b.ic_ss_scl_lcnt = 35;
    }
    
	hwp_i2c->ctrl.b.ic_10bitaddr_slave = 0;  //0:7-bit addressing,not support 10-bit addressing
	hwp_i2c->ctrl.b.master_mode = 1;
	hwp_i2c->ctrl.b.ic_slave_disable = 1;
	hwp_i2c->ctrl.b.ic_10bitaddr_master = 0;	
	hwp_i2c->tgt_addr.b.ic_tar = slave_addr;       // target address
	hwp_i2c->tx_fifo_thres.v = 0;
    hwp_i2c->ctrl.v |= 1<<7;

	return CO_ERR_SUCCESS;
}

void hal_i2c_master_restart(uint8_t data)
{
	hwp_i2c->data_cmd.v = data|I2C_RESART; 
}

void hal_i2c_enable(void)
{
	hwp_i2c->enable.b.enable = 1;
}

void hal_i2c_disable(void)
{
	hwp_i2c->enable.b.enable = 0;
}

uint8_t hal_i2c_master_read(uint32_t mem_addr, uint8_t len, uint16_t timeout)
{
    uint8_t*p = (uint8_t*)mem_addr;
    uint8_t offset = len;
    uint32_t time = 0;
 
    if(len>=1)
    {
        for(uint8_t i = 0; i < offset; i++)
        {
            time = 0;
            
            if(i==(offset-1))
            {
                hwp_i2c->data_cmd.v = I2C_READ|I2C_STOP;
            }
            else
            {
                hwp_i2c->data_cmd.v = I2C_READ;
            }
            
		    while(!hwp_i2c->status.b.rfne)
		    {
			    time++;
			    if(time>timeout)
			    {
			        return CO_ERR_TIMEOUT;
			    }
		    }
		    p[i]= hwp_i2c->data_cmd.b.dat;
        }
    }

    time = 0;
    while(hwp_i2c->status.b.mst_activity || hwp_i2c->status.b.activity)
    {
        time++;
        if(time > timeout)
        {
            return CO_ERR_TIMEOUT;
        }                
    }	

    return CO_ERR_SUCCESS;
}

uint8_t hal_i2c_master_write(uint32_t mem_addr, uint8_t len ,uint16_t timeout)
{
    uint8_t*p = (uint8_t*)mem_addr;
    uint8_t offset = len;
    uint16_t time = 0;
    uint8_t txState = 0;
 
    if(len >= 1)
	{	
        for(uint8_t i = 0; i < offset; i++)
    	{
			time = 0;
            if(i==(offset-1))
            {
                hwp_i2c->data_cmd.v = p[i]|I2C_STOP;  //write
            }
            else
    		{
    		    hwp_i2c->data_cmd.v = p[i];  //write
            }
            
    		while(hwp_i2c->status.b.mst_hold_tx_fifo_empty)
    		{
    		    time++;
    		    if(time > timeout)
    		    {
    		        return TX_TIME_OUT;
    		    }
    		}
    	}
	}
    
	time = 0;

	while(hwp_i2c->status.b.mst_activity || hwp_i2c->status.b.activity)
	{
		time++;
		if(time > timeout)
		{
			return TX_TIME_OUT;
		}
	}	

	if(hwp_i2c->tx_abrt_source.v)
	{
		txState = hwp_i2c->tx_abrt_source.v;

		if(txState & ABRT_7B_ADDR_NOACK)
		{
            time = hwp_i2c->clr_tx_abrt.v;
			return ABRT_7B_ADDR_NOACK;
		}
        else if(txState & ABRT_7B_ADDR_NOACK)
		{
            time = hwp_i2c->clr_tx_abrt.v;
			return ABRT_TXDATA_NOACK;
		}	
	}
	return TX_NO_ERROR;
}

bool i2c_activity(void)
{
	if(hwp_i2c->status.b.activity)
	{
	    return true;
	}
    return false;
}

