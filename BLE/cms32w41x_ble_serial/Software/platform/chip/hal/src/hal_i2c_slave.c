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
 * @file    hal_i2c_slave.c
 *
 * @brief    -
 *
 *****************************************************************************
*/

#include "hal_common.h"
#include "co_types.h"
#include "register.h"
#include "hal_i2c_slave.h"
#include "hal_irq.h"

#define i2c_slave_debug_en 0 

/**
* @brief  initialize IIC module work in slave mode and config some parameter
* @param  mode 7BIT mode or 10BIT mode, see I2C_DEV_MODE
* @param  addr slave device address
* @param  int_mask interrupt mask
* @return none
*/

void i2c0_slave_init(/*I2C_DEV_MODE dev_mode,*/ uint16_t dev_addr, uint32_t int_mask)
{
    hal_clk_i2c_dw_cfg(0, 100, 1);
    
	hwp_i2c->ctrl.b.ic_10bitaddr_slave  = 0;            //0:7-bit addressing,not support 10-bit addressing
	hwp_i2c->ctrl.b.master_mode         = 0;
	hwp_i2c->ctrl.b.ic_slave_disable    = 0;
    hwp_i2c->slave_addr.b.ic_sar        = dev_addr;     // target address
    hwp_i2c->dma_ctrl.b.rdmae           = 1;
    hwp_i2c->dma_ctrl.b.tdmae           = 1;
    hwp_i2c->rx_fifo_thres.b.rx_tl      = 0xff;
    hwp_i2c->tx_fifo_thres.b.tx_tl      = 0xff;
    hwp_i2c->dma_tx_dl.b.dmatdl         = 0x00;
    hwp_i2c->dma_rx_dl.b.dmardl         = 0x01;
    hwp_i2c->int_msk.b.m_rd_req         = 1;
    hwp_i2c->int_msk.b.m_stop_det       = 1;
    hwp_i2c->int_msk.b.m_start_det      = 1;
    hal_i2c_enable();
    
    hwp_i2c->int_msk.v = 0x0622;                        //enable start stop rdreq int
    NVIC_ClearPendingIRQ(I2C_IRQn);
    HAL_IRQ_HANDLER_SET(I2C_IRQn, (uint32_t)hal_i2c_slave_isr);
    HAL_ENABLE_IRQ(I2C_IRQn);
}

/**
* @brief  config IIC module work with dma module
* @param  none
* @return none
*/
void i2c0_dma_init(void)
{
 
}

void (*g_i2c_slave_irq_cb)(void)=NULL;
#if i2c_slave_debug_en ==1
uint8_t buf[10];
#endif
uint8_t slave_tx_count = 0;

void hal_i2c_slave_isr(void)
{
	volatile uint32_t status;
    uint32_t temp = 0x0;

	temp = hwp_i2c->int_status.v;
//	co_printf("I2C status %x\r\n",temp);
    if(hwp_i2c->int_status.v == 0x600)
    {
        status = hwp_i2c->clr_stop_det.b.clr_stop_det;
        status = hwp_i2c->clr_start_det.b.clr_start_det;
    }
    
    if(hwp_i2c->int_status.v == 0x602)
    {
        status = hwp_i2c->clr_rx_over.b.clr_rx_over;
    }
    
    if(temp == 0x200) 
    {
        status = hwp_i2c->clr_stop_det.b.clr_stop_det;
    }
    
    if((hwp_i2c->int_status.v&0x20)== 0x20)         //handle rd req int
    {
        slave_tx_count++;
        hwp_i2c->data_cmd.b.dat = slave_tx_count;   //slave transmit data
        
        status = hwp_i2c->clr_start_det.b.clr_start_det;
        status = hwp_i2c->clr_rd_req.b.clr_rd_req;

    }
#if i2c_slave_debug_en ==1   
    if(status & (1<<5))
    {
         temp = hwp_i2c->ic_data_cmd.v;
         temp |=0xffffee4;
        hwp_i2c->ic_data_cmd.v = temp;
//        hwp_i2c->ic_data_cmd.b.cmd = 0;
//        hwp_i2c->ic_data_cmd.b.dat =0xa6;  

//      hwp_i2c->ic_data_cmd.v = temp+1;
        temp = hwp_i2c->ic_clr_rd_req.b.clr_rd_req;
    }
    if(status &(1<<2))
    {
        buf[0] = hwp_i2c->ic_data_cmd.b.dat;
//        buf[1] = hwp_i2c->ic_data_cmd.b.dat;
//        buf[2] = hwp_i2c->ic_data_cmd.b.dat;

        //temp = hwp_i2c->
    }
    //#else
    //#endif
#else  
#endif  
    if(g_i2c_slave_irq_cb != NULL)
    {
        g_i2c_slave_irq_cb();
    }
    
	NVIC_ClearPendingIRQ(I2C_IRQn);
}
void hal_i2c_slave_irq_open(uint32_t int_mask,void(*i2c_slave_out_cb)(void))
{
    g_i2c_slave_irq_cb = i2c_slave_out_cb;
    
    hwp_i2c->int_msk.v = int_mask;
    HAL_IRQ_HANDLER_SET(I2C_IRQn, (uint32_t)hal_i2c_slave_isr);
    HAL_ENABLE_IRQ(I2C_IRQn);
    
}

