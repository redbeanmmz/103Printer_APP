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
 * @file    hal_spi_master.c
 *
 * @brief    -
 *
 *****************************************************************************
*/

#include "hal_common.h"
#include "hal_spi_master.h"
#include "core_irq_number.h"
#include "hal_irq.h"
#include "hal_dma.h"

void (*g_spi_mst_irq_cb)(void);

__WEAK__ void hal_spi_mst_isr(void)
{
	uint32_t status = 0;
	status = hwp_spi->status.v;

    if(g_spi_mst_irq_cb != NULL)
    {
        g_spi_mst_irq_cb();
    }
    hwp_spi->status.v = status;
	NVIC_ClearPendingIRQ(SPI_Mst_IRQn);
}

void hal_spi_mst_irq_open(uint32_t int_mask,void(*spi_mst_out_cb)(void))
{
    g_spi_mst_irq_cb = spi_mst_out_cb;
    hwp_spi->irq.b.rx_threshold = 1;
    hwp_spi->irq.b.tx_threshold = 1;
    hwp_spi->irq.b.mask_rx_th_irq = 1;
    hwp_spi->irq.b.mask_tx_th_irq = 0;

    HAL_IRQ_HANDLER_SET(SPI_Mst_IRQn, (uint32_t)hal_spi_mst_isr);
    HAL_ENABLE_IRQ(SPI_Mst_IRQn);
}

void hal_spi_master_cfg(hal_spi_master_cfg_t *cfg)
{
    hwp_clk_rst->apb1_clk_enable_cfg.b.reg_spi_pclk_en = 1;
    hwp_clk_rst->resetn_src0.b.reg_spi_presetn  = 1;

    hwp_spi->ctrl.b.lcd_3_line = cfg->spi_lines;
	//the SPI_DI_1 is used.
	hwp_spi->ctrl.b.input_sel = cfg->spi_input_sel;
    //active CS0
	hwp_spi->ctrl.b.cs_sel = cfg->spi_input_sel;

    //spi clock
    hwp_spi->cfg.b.clock_divider = cfg->spi_clk_freq;

    hwp_spi->ctrl.b.frame_size = cfg->spi_frame_sizes;

	hwp_spi->ctrl.b.cs_pulse = cfg->spi_cs_pulse;
    hwp_spi->ctrl.b.oe_delay = 0;
    hwp_spi->ctrl.b.cs_delay = cfg->spi_cs_delay;
//	hwp_spi->ctrl.b.clock_delay = 1; //spiclk need delay
    hwp_spi->ctrl.b.clock_delay = cfg->spi_clock_delay;


	if((cfg->spi_mode == CPOL_CPHA_0_0) || (cfg->spi_mode == CPOL_CPHA_0_1))
	{
		hwp_spi->ctrl.b.clock_polarity = 0;
	}
    else
	{
		hwp_spi->ctrl.b.clock_polarity = 1;
	}
    if((cfg->spi_mode ==CPOL_CPHA_1_1) || (cfg->spi_mode == CPOL_CPHA_0_1))
	{
		hwp_spi->ctrl.b.do_delay = cfg->spi_clock_delay;
        hwp_spi->ctrl.b.di_delay = cfg->spi_clock_delay+1;
	}
    else
	{
		hwp_spi->ctrl.b.do_delay = cfg->spi_clock_delay-1;
        hwp_spi->ctrl.b.di_delay = cfg->spi_clock_delay+1;
	}
	hwp_spi->pin_control.b.do_ctrl = 0;

	//spi enable
	hwp_spi->ctrl.b.enable = 1;
}

void hal_spi_master_init( uint8_t transfer_mode, uint8_t spi_mode, uint16_t clk_freq)
{
    hwp_clk_rst->apb1_clk_enable_cfg.b.reg_spi_pclk_en = 1;
    hwp_clk_rst->resetn_src0.b.reg_spi_presetn  = 1;

    hwp_spi->ctrl.b.lcd_3_line = 0;
    //the SPI_DI_1 is used.
    hwp_spi->ctrl.b.input_sel = 1;

    //spi clock
    hwp_spi->cfg.b.clock_divider = clk_freq;

    //active CS0
    hwp_spi->ctrl.b.cs_sel = 1;

    hwp_spi->ctrl.b.frame_size = 7;

    hwp_spi->ctrl.b.do_delay = 0;
    hwp_spi->ctrl.b.di_delay = 1;
    hwp_spi->ctrl.b.oe_delay = 0;
    hwp_spi->ctrl.b.cs_delay = 0;
    hwp_spi->ctrl.b.clock_delay = 1; //spiclk need delay

    if(spi_mode ==CPOL_CPHA_0_0 || spi_mode ==CPOL_CPHA_0_1)
    {
        hwp_spi->ctrl.b.clock_polarity = 0;
    }
    else
    {
        hwp_spi->ctrl.b.clock_polarity = 1;
    }

    hwp_spi->pin_control.b.do_ctrl = 0;

    //spi enable
    hwp_spi->ctrl.b.enable = 1;
}

void hal_spi_master_trx_cfg(hal_spi_master_cfg_t *cfg)
{
    hwp_spi->ctrl.b.frame_size = cfg->spi_frame_sizes;

	if(cfg->spi_before_tx_bit_num == 0)
    {
        hwp_spi->ctrl.b.oe_delay   = 0;
    	hwp_spi->ctrl.b.input_mode = 0;
	}
	else
	{
        hwp_spi->ctrl.b.oe_delay   = cfg->spi_before_tx_bit_num+(hwp_spi->ctrl.b.do_delay&0x01);
		hwp_spi->ctrl.b.input_mode = 1;
	}
    hwp_spi->ctrl.b.cs_sel = cfg->spi_ch;
    hwp_spi->ctrl.b.input_sel = cfg->spi_ch;
    hwp_spi->ctrl.b.enable = 1;
}

uint8_t hal_spi_master_tx(uint8_t datatype, uint8_t* p_tx_buf, uint16_t length, uint8_t spi_ch, uint16_t timeout)
{
    uint16_t offset;
    uint16_t time;
    uint32_t temp = 0;

    hwp_spi->ctrl.b.input_sel = spi_ch;
    hwp_spi->ctrl.b.cs_sel = spi_ch;
    hwp_spi->ctrl.b.frame_size = 7;
    hwp_spi->ctrl.b.input_mode = 0;
    hwp_spi->ctrl.b.enable = 1;

    for(offset = 0; offset < length; offset++)
    {
        time = 0;
        while(!hwp_spi->status.b.tx_space)
        {
            time++;
			if(time > timeout)
                return CO_ERR_TIMEOUT;
		}

        temp = p_tx_buf[offset];
		if(datatype == DCX_DATA  )
        {
            temp |= (1<<(hwp_spi->ctrl.b.frame_size+1));
        }
        hwp_spi->rxtx_buffer.b.data = (p_tx_buf!=NULL)? temp : 0xFF;
        while(hwp_spi->status.b.active_status);

	}
    return CO_ERR_SUCCESS;
}

uint8_t hal_spi_master_tx_16_bit(uint8_t datatype, uint16_t tx_data, uint16_t length, uint8_t spi_ch, uint16_t timeout)
{
	uint16_t offset;
	uint16_t time;
	uint32_t temp = 0;

    hwp_spi->ctrl.b.input_sel = spi_ch;
    hwp_spi->ctrl.b.cs_sel = spi_ch;
    hwp_spi->ctrl.b.frame_size = 15;
	hwp_spi->ctrl.b.input_mode = 0;
    hwp_spi->ctrl.b.enable = 1;

    for(offset = 0; offset < length; offset++)
	{
		time = 0;
		while(!hwp_spi->status.b.tx_space)
		{
			time++;
			if(time > timeout) return CO_ERR_TIMEOUT;
		}
        temp = tx_data;
        if(datatype == DCX_DATA  )
        {
            temp |= (1 << (hwp_spi->ctrl.b.frame_size+1));
        }
        hwp_spi->rxtx_buffer.b.data = temp;
        while(hwp_spi->status.b.active_status);

    }
    return CO_ERR_SUCCESS;
}
uint8_t hal_spi_master_rx(uint8_t datatype, uint8_t spi_ch, uint16_t timeout)
{
	uint16_t time;
	uint8_t data;

	hwp_spi->ctrl.b.input_sel = spi_ch;
    hwp_spi->ctrl.b.cs_sel = spi_ch;
    hwp_spi->ctrl.b.frame_size = 7;
	hwp_spi->ctrl.b.input_mode = 1;
    hwp_spi->ctrl.b.enable = 1;
	time = 0;

	while(!hwp_spi->status.b.tx_space)
	{
		time++;
		if(time >timeout) return CO_ERR_TIMEOUT;
	}

    hwp_spi->rxtx_buffer.b.data = 0xFF;

	while(hwp_spi->status.b.active_status);

	while(hal_spi_rfifo_is_empty())
	{
		time++;
		if(time > timeout)
        {
            hwp_spi->ctrl.b.frame_size = 7;
            hwp_spi->ctrl.b.input_mode = 0;
            return 0;
        }
	}

	data = hwp_spi->rxtx_buffer.b.data;
    //while(hwp_spi->status.b.active_status);
    hwp_spi->ctrl.b.frame_size = 7;
    hwp_spi->ctrl.b.input_mode = 0;
	return data;
}


uint16_t hal_spi_master_rx_16bit(uint8_t datatype, uint8_t spi_ch, uint16_t timeout)
{
    uint16_t time;
    uint16_t data;

    hwp_spi->ctrl.b.input_sel  = spi_ch;
    hwp_spi->ctrl.b.cs_sel     = spi_ch;
    hwp_spi->ctrl.b.frame_size = 15;
    hwp_spi->ctrl.b.input_mode = 1;
    hwp_spi->ctrl.b.enable = 1;
    time = 0;

    while(!hwp_spi->status.b.tx_space)
    {
        time++;
        if(time > timeout) return CO_ERR_TIMEOUT;
    }

    hwp_spi->rxtx_buffer.b.data = 0xFFFF;

    while(hwp_spi->status.b.active_status);

	while(hal_spi_rfifo_is_empty())
    {
        time++;
        if(time > timeout)
        {
            hwp_spi->ctrl.b.frame_size = 7;
            hwp_spi->ctrl.b.input_mode = 0;
            return 0;
        }
    }

    data = hwp_spi->rxtx_buffer.b.data;
    while(hwp_spi->status.b.active_status);
    hwp_spi->ctrl.b.frame_size = 7;
    hwp_spi->ctrl.b.input_mode = 0;
    return data;
}

uint8_t hal_spi_master_trx(uint8_t* p_tx_buf, uint8_t* p_rx_buf, uint16_t length, uint16_t timeout)
{
    uint16_t offset;
    uint16_t time;
	uint32_t fifo_data = 0;

    for(offset = 0; offset < length; offset++)
    {
        time = 0;
        while(!hwp_spi->status.b.tx_space)
        {
            time++;
            if(time > timeout) return CO_ERR_TIMEOUT;
        }
        if(hwp_spi->ctrl.b.oe_delay != 0)
        {
            fifo_data = p_tx_buf[offset] << (hwp_spi->ctrl.b.oe_delay-(hwp_spi->ctrl.b.do_delay&0x01));
            hwp_spi->rxtx_buffer.b.data = (p_tx_buf!=NULL)? fifo_data : 0xFF;
        }
		else
        {
            hwp_spi->rxtx_buffer.b.data = (p_tx_buf!=NULL)? p_tx_buf[offset] : 0xFF;
        }

        while(hwp_spi->status.b.active_status);

        time = 0;

		while(hal_spi_rfifo_is_empty())
        {
            time++;
            if(time > timeout)
            {
                return CO_ERR_TIMEOUT;
            }
        }

        if(p_rx_buf)
        {
            p_rx_buf[offset] = hwp_spi->rxtx_buffer.b.data;
        }
        else
        {
            return CO_ERR_OUT_OF_MEMORY;
        }
    }
    return CO_ERR_SUCCESS;
}

bool hal_spi_rfifo_is_empty( void )
{
	if(hwp_spi->status.b.rx_level)
	{
		return FALSE;
	}
    return TRUE;
}

bool hal_spi_tfifo_is_full( void )
{
	if(hwp_spi->status.b.tx_space)
	{
		return FALSE;
	}
    return TRUE;
}

void hal_spi_master_rx_threshold_IT(uint8_t rx_threshold)
{
	hwp_spi->irq.b.mask_tx_th_irq = 1;
	hwp_spi->irq.b.rx_threshold = rx_threshold;
}

void hal_spi_master_tx_threshold_IT(uint8_t tx_threshold)
{
	hwp_spi->irq.b.mask_tx_th_irq = 1;
	hwp_spi->irq.b.rx_threshold = tx_threshold;
}

void hal_spi_master_tx_dma_IT(void)
{
	hwp_spi->irq.b.mask_tx_dma_irq = 1;
}

void hal_spi_master_rx_dma_IT(void)
{
	hwp_spi->irq.b.mask_rx_dma_irq = 1;
}

void hal_spi_dma_init(uint32_t int_mask,hal_spi_master_cfg_t *cfg,void(*spi_mst_out_cb)(void))
{
    hwp_clk_rst->apb1_clk_enable_cfg.b.reg_spi_pclk_en = 1;

    hwp_clk_rst->resetn_src0.b.reg_spi_presetn  = 1;

    hwp_spi->ctrl.b.lcd_3_line = cfg->spi_lines;
	//the SPI_DI_1 is used.
	hwp_spi->ctrl.b.input_sel = cfg->spi_input_sel;
    //active CS0
	hwp_spi->ctrl.b.cs_sel = cfg->spi_input_sel;
    //spi clock
    hwp_spi->cfg.b.clock_divider = cfg->spi_clk_freq;

    hwp_spi->ctrl.b.frame_size = cfg->spi_frame_sizes;

	hwp_spi->ctrl.b.cs_pulse = cfg->spi_cs_pulse;
    hwp_spi->ctrl.b.oe_delay = 0;
    hwp_spi->ctrl.b.cs_delay = cfg->spi_cs_delay;
	hwp_spi->ctrl.b.di_delay = 1; //spiclk need delay
    hwp_spi->ctrl.b.clock_delay = cfg->spi_clock_delay;


	if((cfg->spi_mode == CPOL_CPHA_0_0) || (cfg->spi_mode == CPOL_CPHA_0_1))
	{
		hwp_spi->ctrl.b.clock_polarity = 0;
	}
    else
	{
		hwp_spi->ctrl.b.clock_polarity = 1;
	}
    if((cfg->spi_mode ==CPOL_CPHA_1_1) || (cfg->spi_mode == CPOL_CPHA_0_1))
	{
		hwp_spi->ctrl.b.do_delay = cfg->spi_clock_delay;
        hwp_spi->ctrl.b.di_delay = cfg->spi_clock_delay+1;
	}
    else
	{
		hwp_spi->ctrl.b.do_delay = cfg->spi_clock_delay-1;
        hwp_spi->ctrl.b.di_delay = cfg->spi_clock_delay+1;
	}
	hwp_spi->pin_control.b.do_ctrl = 0;

	//spi enable
	hwp_spi->ctrl.b.enable = 1;

    hwp_spi->irq.b.mask_tx_dma_irq = 1;
    //hwp_spi->irq.b.mask_rx_dma_irq = 1;
    g_spi_mst_irq_cb = spi_mst_out_cb;
    HAL_IRQ_HANDLER_SET(SPI_Mst_IRQn, (uint32_t)hal_spi_mst_isr);
    HAL_ENABLE_IRQ(SPI_Mst_IRQn);
}

uint8_t hal_spi_dma_rx_clk(uint8_t datatype, uint16_t length, uint16_t timeout)
{
    uint16_t offset;
    uint16_t time;
    uint32_t temp = 0;

    hwp_spi->ctrl.b.enable = 1;

    for(offset = 0; offset < length; offset++)
    {
        time = 0;
        while(!hwp_spi->status.b.tx_space)
        {
            time++;
			if(time > timeout)
                return CO_ERR_TIMEOUT;
		}

		if(datatype == DCX_DATA  )
        {
            temp |= (1<<(hwp_spi->ctrl.b.frame_size+1));
        }
        hwp_spi->rxtx_buffer.b.data = 0xFF;
        while(hwp_spi->status.b.active_status);
	}
    return CO_ERR_SUCCESS;
}

void hal_spi_rx_with_dma(uint8_t chnNum, uint8_t *bufptr, uint32_t size)
{
    __disable_irq();
    hwp_spi->ctrl.b.input_mode = 1;
    hal_dma_start_transfer(chnNum, DMA_SRC_SYS_ID_SPI_RX , DMA_WIDTH_8_BITS, size, bufptr);
		hal_spi_dma_rx_clk(0,size,1000);
    hwp_spi->irq.b.mask_rx_dma_irq = 1;
    __enable_irq();
}

void hal_spi_tx_with_dma(uint8_t chnNum, uint8_t *bufptr, uint32_t size)
{
    __disable_irq();
    hwp_spi->ctrl.b.input_mode = 0;
    hal_dma_start_transfer(chnNum, DMA_SRC_SYS_ID_SPI_TX , DMA_WIDTH_8_BITS, size, bufptr);
    hwp_spi->irq.b.mask_tx_dma_irq = 1;
    __enable_irq();
}

