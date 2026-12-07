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
 * @file    hal_uart.c
 *
 * @brief    -
 *
 *****************************************************************************
*/

#include "hal_common.h"
#include "hal_irq.h"
#include "hal_dma.h"
#include "hal_uart.h"
#include "hal_pmu.h"

#include "sys_trace.h"

#define HAL_UART_TX_FIFO_DPTH       16

#define HAL_UART0_TX_DMA_CH         0
#define HAL_UART0_RX_DMA_CH         1

typedef struct
{
    uint8_t         rx_end_char;
    uint8_t         rx_dma_ch;
    uint8_t*        rx_buf;
    uint8_t*        tx_buf;
    uint16_t        rx_buf_len;
    uint16_t        rx_data_len;
    uint16_t        tx_buf_len;
    uint16_t        tx_data_len;
    void(*rx_done_cb)(uint16_t data_len);
    void(*tx_done_cb)(uint16_t status);
}hal_uart_ctrl_t;

typedef struct
{
    uint32_t        cmd;
    uint32_t        ctrl;
    uint32_t        clk;
    uint32_t        clr;
}hal_uart_fast_t;


/****************************************************************
Baudrate\Crystal	32M	        24M	        16M	        12M	
9600	            625/3/1	    625/4/1	    625/6/1	    625/8/1
19200	            625/6/1	    625/8/1	    625/12/1	625/16/1
38400	            625/12/1	625/16/1	625/24/1	625/32/1
57600	            625/18/1	625/24/1	625/36/1	625/48/1
115200	            625/36/1	625/48/1	625/72/1	625/96/1
460800	            625/144/1	625/192/1	625/288/1	625/384/1
921600	            625/288/1	625/384/1	625/576/1	625/192/0
1843200	            625/576/1	625/192/0	625/288/0	625/384/0
******************************************************************/

typedef struct
{
    uint16_t        uart_num;
    uint16_t        uart_denom;
}hal_uart_clk_map_t;


/*bit 15 was divisor mode, other bits was numerator*/
const uint16_t g_hal_uart_clk_map[4][8] = {
    { (1<<15)|3,   (1<<15)|6,    (1<<15)|12,   (1<<15)|18,   (1<<15)|36,  (1<<15)|144,  (1<<15)|288,  (1<<15)|576 },
    { (1<<15)|4,   (1<<15)|8,    (1<<15)|16,   (1<<15)|24,   (1<<15)|48,  (1<<15)|192,  (1<<15)|384,  (0<<15)|192 },
    { (1<<15)|6,   (1<<15)|12,   (1<<15)|24,   (1<<15)|36,   (1<<15)|72,  (1<<15)|288,  (1<<15)|576,  (0<<15)|288 },
    { (1<<15)|8,   (1<<15)|16,   (1<<15)|32,   (1<<15)|48,   (1<<15)|96,  (1<<15)|384,  (0<<15)|192,  (0<<15)|384 },
   
};

const hal_uart_clk_map_t g_hal_uart_clk_map2[4][3] = 
{            /*2M baudrate*/    /*3M baudrate*/   /*4M baudrate*/
    /*32M*/{    1, 4,               3, 8,           1, 2    },
    /*24M*/{    1, 3,               1, 2,           2, 3    },
    /*16M*/{    1, 2,               3, 4,           1, 1    },
    /*12M*/{    2, 3,               1, 1,           0, 0    }
};

hwp_uart_t *g_hwp_uart[HAL_UART_ID_MAX] = 
{
    ((hwp_uart_t*)REG_UART_BASE),
    ((hwp_uart_t*)REG_DEBUG_UART_BASE),
};

hal_uart_ctrl_t g_uart_ctrl[HAL_UART_ID_MAX];
hal_uart_fast_t g_uart_fast[HAL_UART_ID_MAX];


void hal_uart0_isr(void)
{
    bool   end = false;
    uint32_t status;
    
    status = hwp_uart->int_cause.v;

    hal_uart_ctrl_t *uart = &g_uart_ctrl[HAL_UART_0];
    
    if( status & UART_INT_CAUSE_RX_LINE_ERR )
    {
        void(*rx_done_cb)(uint16_t) = uart->rx_done_cb;
        hwp_uart->status.v = 0;
        hwp_uart->int_cause.v |= UART_INT_CAUSE_RX_LINE_ERR;

        uart->rx_buf = NULL;
        uart->rx_done_cb = NULL;
        
        if( rx_done_cb )
        {
            rx_done_cb(0);
        }
    }

    if( status & (UART_INT_CAUSE_RX_DATA_AVAILABLE | UART_INT_CAUSE_RX_TIMEOUT) )
    {
        if( uart->rx_buf != NULL )
        {
            uint8_t * ptemp = uart->rx_buf;

            while(uart->rx_buf_len > 0 && ((hwp_uart->status.b.rx_fifo_level > 1)||(status & UART_INT_CAUSE_RX_TIMEOUT)))
            {
                *ptemp = hwp_uart->rxtx_buffer.b.data;
                uart->rx_buf_len--;
                uart->rx_data_len++;
                
                if(uart->rx_end_char && *ptemp == uart->rx_end_char)
                {
                    end = true;
                }
                ptemp++;
                
                if((status & UART_INT_CAUSE_RX_TIMEOUT) && hwp_uart->status.b.rx_fifo_level == 0)
                {
                    break;
                }
            }

            if( (uart->rx_buf_len == 0) || end || (status & UART_INT_CAUSE_RX_TIMEOUT))
            {
                uint16_t    rx_data_len;
                void(*rx_done_cb)(uint16_t) = uart->rx_done_cb;
                
                hwp_uart->int_mask.b.rx_data_available = 0;
                hwp_uart->int_mask.b.rx_timeout = 0;
                
                rx_data_len       = uart->rx_data_len;
                uart->rx_buf      = NULL;
                uart->rx_done_cb  = 0;
                uart->rx_buf_len  = 0;
                uart->rx_data_len = 0;
                rx_done_cb(rx_data_len);
            }
            else
            {
                // w4 the left data.
                uart->rx_buf = ptemp;
            }
        }
    }

    if(status & (UART_INT_CAUSE_RX_DMA_TIMEOUT | UART_INT_CAUSE_RX_DMA_DONE))
    {
        uint32_t size;
        void(*rx_done_cb)(uint16_t) = uart->rx_done_cb;
        
        if( !hwp_sys_ifc->channel[HAL_UART0_RX_DMA_CH].std_ch_status.b.fifo_empty )
        {
            hwp_sys_ifc->channel[HAL_UART0_RX_DMA_CH].std_ch_ctrl.b.flush = 1;
            while(!hwp_sys_ifc->channel[HAL_UART0_RX_DMA_CH].std_ch_status.b.fifo_empty);
            hwp_sys_ifc->channel[HAL_UART0_RX_DMA_CH].std_ch_ctrl.b.flush = 0;
        }
        size = hwp_sys_ifc->channel[HAL_UART0_RX_DMA_CH].std_ch_start_addr.v - (uint32_t)uart->rx_buf;
        
        hwp_uart->int_mask.v &= ~(UART_INT_MASK_RX_DMA_DONE | UART_INT_MASK_RX_DMA_TIMEOUT);
        hwp_uart->int_cause.v |= UART_INT_CAUSE_RX_DMA_TIMEOUT | UART_INT_CAUSE_RX_DMA_DONE;
        
        uart->rx_buf = NULL;
        uart->rx_done_cb = NULL;
        
        if( rx_done_cb )
        {
            rx_done_cb(size);
        }
    }
    
    if( status & UART_INT_CAUSE_TX_DMA_DONE )
    {
        void(*tx_done_cb)(uint16_t) = uart->tx_done_cb;

        uart->tx_buf     = NULL;
        uart->tx_done_cb = NULL;
        
        hwp_uart->int_mask.v &= ~(UART_INT_MASK_TX_DMA_DONE);
        hwp_uart->int_cause.v |= UART_INT_CAUSE_TX_DMA_DONE;
        
        if(tx_done_cb)
        {
            tx_done_cb(0);
        }
    }

    NVIC_ClearPendingIRQ(UART_IRQn);
}

void hal_uart1_isr(void)
{
    bool   end = false;
    uint32_t status;
    
    status = hwp_debug_uart->int_cause.v;
    hal_uart_ctrl_t *uart = &g_uart_ctrl[HAL_UART_1];

    if( status & (DEBUG_UART_INT_CAUSE_RX_DATA_AVAILABLE | DEBUG_UART_INT_CAUSE_RX_TIMEOUT) )
    {
        if( uart->rx_buf != NULL )
        {
            uint8_t * ptemp = uart->rx_buf;

            while(uart->rx_buf_len > 0 && ((hwp_debug_uart->status.b.rx_fifo_level > 1)||(status & DEBUG_UART_INT_CAUSE_RX_TIMEOUT)))
            {
                *ptemp = hwp_debug_uart->rxtx_buffer.b.data_buffer;
                uart->rx_buf_len--;
                uart->rx_data_len++;
                
                if(uart->rx_end_char && *ptemp == uart->rx_end_char)
                {
                    end = true;
                }
                ptemp++;
                if( (status & DEBUG_UART_INT_CAUSE_RX_TIMEOUT) && hwp_debug_uart->status.b.rx_fifo_level == 0)
                {
                    break;
                }
            }

            if( (uart->rx_buf_len == 0) || end || (status & DEBUG_UART_INT_CAUSE_RX_TIMEOUT))
            {
                void(*rx_done_cb)(uint16_t) = uart->rx_done_cb;
                hwp_debug_uart->int_mask.b.rx_data_available = 0;
                hwp_debug_uart->int_mask.b.rx_timeout = 0;

                uart->rx_buf = NULL;
                uart->rx_done_cb  = 0;
                uart->rx_buf_len  = 0;
                
                if(rx_done_cb != NULL)
                {
                    rx_done_cb(uart->rx_data_len);
                }
                uart->rx_data_len = 0;
            }
            else
            {
                // w4 the left data.
                uart->rx_buf = ptemp;
            }
        }
    }

    if(status & DEBUG_UART_INT_CAUSE_TX_DATA_NEEDED)
    {
        void(*tx_done_cb)(uint16_t) = uart->tx_done_cb;

        while(uart->tx_data_len != 0)
        {
            hwp_debug_uart->rxtx_buffer.v = *(uart->tx_buf);

            uart->tx_buf++;
            uart->tx_data_len--;
            if(hwp_debug_uart->status.b.tx_fifo_level==HAL_UART_TX_FIFO_DPTH)
            {
                return;
            }
        }

        hwp_debug_uart->int_mask.b.tx_data_needed = 0;
        uart->tx_buf = NULL;
        if(tx_done_cb)
        {
            tx_done_cb(0);
        }
    }

    NVIC_ClearPendingIRQ(UART1_IRQn);
}


uint8_t hal_uart_open(uint8_t id, const hal_uart_cfg_t* uart_cfg_p)
{
    //check validity of parameters.
    if( (uart_cfg_p->data_bits > HAL_UART_8_DATA_BITS) || (uart_cfg_p->stop_bits > HAL_UART_2_STOP_BITS) 
        || (uart_cfg_p->parity > HAL_UART_MARK_PARITY) || (uart_cfg_p->baudrate > HAL_UART_BAUD_RATE_RESERVED)
        || (id >= HAL_UART_ID_MAX) )
    {
        return CO_ERR_INVALID_PARAM;
    }

    if(id == HAL_UART_0)
    {
        if(hwp_uart->ctrl.b.enable)
        {
            return CO_ERR_SUCCESS;
        }
        
        HAL_DISABLE_IRQ(UART_IRQn);
        hwp_uart->cmd_set.v |= UART_CMD_SET_RX_FIFO_RESET | UART_CMD_SET_TX_FIFO_RESET;
        memset(&g_uart_ctrl[0], 0, sizeof(hal_uart_ctrl_t));
    }
    else
    {
        if(hwp_debug_uart->ctrl.b.enable)
        {
            return CO_ERR_SUCCESS;
        }
        HAL_DISABLE_IRQ(UART1_IRQn);
        memset(&g_uart_ctrl[1], 0, sizeof(hal_uart_ctrl_t));
        hwp_clk_rst->apb0_clk_enable_cfg.b.reg_dbg_hst_pclk_always_en = 1;
        hwp_clk_rst->apb0_clk_enable_cfg.b.reg_dbg_hst_pclk_en = 1;
        hwp_clk_rst->resetn_src0.v |= CLKRST_RESETN_SRC0_REG_DBG_HST_HW_RSTB | CLKRST_RESETN_SRC0_REG_DBG_HST_PRESETN | \
                                      CLKRST_RESETN_SRC0_REG_DBG_HST_REG_RSTB | CLKRST_RESETN_SRC0_REG_DBG_HST_UART_RSTB;
    }

    g_hwp_uart[id]->int_mask.v = 0;
    g_hwp_uart[id]->ctrl.v = 0xF0000000;

    if(uart_cfg_p->parity != HAL_UART_NO_PARITY)
    {
        g_hwp_uart[id]->ctrl.b.parity_enable = 1;
        g_hwp_uart[id]->ctrl.b.parity_select = uart_cfg_p->parity - 1;
    }
    else
    {
        g_hwp_uart[id]->ctrl.b.parity_select = HAL_UART_NO_PARITY;
    }
    g_hwp_uart[id]->ctrl.b.tx_stop_bits = uart_cfg_p->stop_bits;
    g_hwp_uart[id]->ctrl.b.data_bits    = uart_cfg_p->data_bits;

    if(uart_cfg_p->baudrate != HAL_UART_BAUD_RATE_USER_DEFINE)
    {
        hal_uart_set_baudrate(id, uart_cfg_p->baudrate);
    }

    if( id == HAL_UART_0 )
    {
        hwp_uart->cmd_clr.v = 0xff;
        hwp_uart->cmd_set.b.rx_rts  = 1;
    }
    else
    {
        hwp_debug_uart->ctrl.b.rx_rts = 1;
    }
    
    g_hwp_uart[id]->triggers.b.rx_trigger = 1;
    g_hwp_uart[id]->ctrl.b.enable = 1;

    if(id == HAL_UART_0)
    {
        HAL_IRQ_HANDLER_SET(UART_IRQn, (uint32_t)hal_uart0_isr);
        g_uart_fast[HAL_UART_0].cmd = hwp_uart->cmd_set.v;
        g_uart_fast[HAL_UART_0].clr = hwp_uart->cmd_clr.v;
        g_uart_fast[HAL_UART_0].clk = hwp_clk_rst->uart0_root_cfg.v | CLKRST_UART0_ROOT_CFG_REG_UART0_ROOT_CLK_CFG;
        g_uart_fast[HAL_UART_0].ctrl = hwp_uart->ctrl.v;
    }
    else
    {
        g_uart_fast[HAL_UART_1].clk = hwp_clk_rst->dbg_hst_clk_cfg.v | CLKRST_DBG_HST_CLK_CFG_REG_DBG_HST_UART_CLK_CFG;
        g_uart_fast[HAL_UART_1].ctrl = hwp_debug_uart->ctrl.v;
        HAL_IRQ_HANDLER_SET(UART1_IRQn, (uint32_t)hal_uart1_isr);
    }
    return CO_ERR_SUCCESS;
}

void hal_uart_close(uint8_t id)
{
    if(id >= HAL_UART_ID_MAX)
    {
        return ;
    }
    
    g_hwp_uart[id]->ctrl.v = 0;
    g_hwp_uart[id]->int_mask.v = 0;
    g_hwp_uart[id]->int_cause.v = 0xffff;

    if(id == HAL_UART_0)
    {
        hwp_clk_rst->uart0_root_cfg.b.reg_uart0_root_clk_en = 0;
    }
    else
    {
        hwp_clk_rst->apb0_clk_enable_cfg.b.reg_dbg_hst_pclk_always_en = 0;
        hwp_clk_rst->apb0_clk_enable_cfg.b.reg_dbg_hst_pclk_en = 0;
        hwp_clk_rst->dbg_hst_clk_cfg.b.reg_dbg_hst_en = 0;
    }
    memset(&g_uart_ctrl[id], 0, sizeof(hal_uart_ctrl_t));
}


uint8_t hal_uart_set_baudrate(uint8_t id, uint8_t baud_type)
{
    uint8_t     i = 0;
    uint8_t     xtype;
    uint16_t    num;
    uint16_t    denom;
    
    if((baud_type >= HAL_UART_BAUD_RATE_RESERVED) || (id >= HAL_UART_ID_MAX))
    {
        return CO_ERR_INVALID_PARAM;
    }

    xtype   = hal_pmu_get_xtal_type();
    
    if( baud_type >= HAL_UART_BAUD_RATE_2000000)
    {
        baud_type = baud_type - HAL_UART_BAUD_RATE_2000000;
        num   = g_hal_uart_clk_map2[xtype][baud_type].uart_num;
        denom = g_hal_uart_clk_map2[xtype][baud_type].uart_denom;

        if(denom == 0)
        {
            return CO_ERR_INVALID_PARAM;
        }
    }
    else
    {
        num   = g_hal_uart_clk_map[xtype][baud_type];
        denom = 625;
    }

    if(id == HAL_UART_0)
    {
        hwp_clk_rst->uart0_root_cfg.v = CLKRST_UART0_ROOT_CFG_REG_UART0_ROOT_CLK_DENOM(denom) | CLKRST_UART0_ROOT_CFG_REG_UART0_ROOT_CLK_NUM((num & 0x7FF)) \
                                        | CLKRST_UART0_ROOT_CFG_REG_UART0_ROOT_CLK_EN;
    
        hwp_clk_rst->uart0_root_cfg.v |= CLKRST_UART0_ROOT_CFG_REG_UART0_ROOT_CLK_CFG;
    }
    else
    {
        hwp_clk_rst->dbg_hst_clk_cfg.v = CLKRST_DBG_HST_CLK_CFG_REG_DBG_HST_UART_CLK_DENOM(denom) | CLKRST_DBG_HST_CLK_CFG_REG_DBG_HST_UART_CLK_NUM((num & 0x7FF)) \
                                        | CLKRST_DBG_HST_CLK_CFG_REG_DBG_HST_EN;
        
        hwp_clk_rst->dbg_hst_clk_cfg.v |= CLKRST_DBG_HST_CLK_CFG_REG_DBG_HST_UART_CLK_CFG;
    }
    
    while(i<10)i++;

    if(num & BIT15)
    {
        g_hwp_uart[id]->ctrl.b.divisor_mode = 1;
    }
    else
    {
        g_hwp_uart[id]->ctrl.b.divisor_mode = 0;
    }
    
    return CO_ERR_SUCCESS;
}

uint8_t hal_uart_set_baudrate_ex(uint8_t id, uint16_t denom, uint16_t num, uint8_t divisor_mode)
{
    uint8_t     i = 0;
    
    if( (denom == 0) || (denom < num) || (id >= HAL_UART_ID_MAX) )
    {
        return CO_ERR_INVALID_PARAM;
    }
    
    if(id == HAL_UART_0)
    {
        hwp_clk_rst->uart0_root_cfg.v = CLKRST_UART0_ROOT_CFG_REG_UART0_ROOT_CLK_DENOM(denom) | CLKRST_UART0_ROOT_CFG_REG_UART0_ROOT_CLK_NUM(num) \
                                        | CLKRST_UART0_ROOT_CFG_REG_UART0_ROOT_CLK_EN;
    
        hwp_clk_rst->uart0_root_cfg.v |= CLKRST_UART0_ROOT_CFG_REG_UART0_ROOT_CLK_CFG;
    }
    else
    {
        hwp_clk_rst->dbg_hst_clk_cfg.v = CLKRST_DBG_HST_CLK_CFG_REG_DBG_HST_UART_CLK_DENOM(denom) | CLKRST_DBG_HST_CLK_CFG_REG_DBG_HST_UART_CLK_NUM((num & 0x7FF)) \
                                        | CLKRST_DBG_HST_CLK_CFG_REG_DBG_HST_EN;
        
        hwp_clk_rst->dbg_hst_clk_cfg.v |= CLKRST_DBG_HST_CLK_CFG_REG_DBG_HST_UART_CLK_CFG;
    }

    
    while(i<10)i++;

    g_hwp_uart[id]->ctrl.b.divisor_mode = divisor_mode;

    return CO_ERR_SUCCESS;
}


uint32_t hal_uart_send(uint8_t id, const uint8_t* data, uint32_t length)
{
    uint16_t i;

    if( (data == NULL) || (length == 0) || (id >= HAL_UART_ID_MAX))
    {
        return 0;
    }

    if(id == HAL_UART_0)
    {
        for (i = 0; i < length; i++)
        {
            while(hwp_uart->status.b.tx_fifo_space == 0);
            hwp_uart->rxtx_buffer.v = data[i];
        }
    }
    else
    {
        for (i = 0; i < length; i++)
        {
            while(hwp_debug_uart->status.b.tx_fifo_level==HAL_UART_TX_FIFO_DPTH);
            hwp_debug_uart->rxtx_buffer.v = data[i];
        }
    }
    return i;
}

uint8_t hal_uart_write(uint8_t id,uint8_t *data, uint32_t size, void (*tx_done_cb) (uint16_t length))
{
    hal_uart_ctrl_t *uart;

    if(id != HAL_UART_1)
    {
        return CO_ERR_INVALID_PARAM;
    }

    uart = &g_uart_ctrl[id];
    uart->tx_buf = data;
    uart->tx_data_len = size;
    uart->tx_done_cb = tx_done_cb;
    hwp_debug_uart->triggers.b.tx_trigger = (HAL_UART_TX_FIFO_DPTH/2)-1;
    hwp_debug_uart->int_mask.b.tx_data_needed = 1;
    HAL_ENABLE_IRQ(UART1_IRQn);
    
    return CO_ERR_SUCCESS;
}


uint8_t hal_uart_recv(uint8_t id, uint8_t *buf, uint16_t buf_len, uint8_t end_char, void(*rx_done_cb)(uint16_t length))
{
    hal_uart_ctrl_t *uart;

    if(id >= HAL_UART_ID_MAX)
    {
        return CO_ERR_INVALID_PARAM;
    }

    uart = &g_uart_ctrl[id];
    if( uart->rx_buf != NULL)
    {
        sys_log_print(LOG_LEVEL_ERR, LOG_MOD_HAL, "uart recv is busy\n\r");
        return CO_ERR_INVALID_STATE;
    }

    uart->rx_end_char = end_char; 
    uart->rx_dma_ch   = HAL_DMA_INVALID_CHANNEL;
    uart->rx_buf      = buf;
    uart->rx_buf_len  = buf_len;
    uart->rx_done_cb  = rx_done_cb;

    if(id == HAL_UART_0)
    {
        hwp_uart->int_mask.v = UART_INT_CAUSE_RX_DATA_AVAILABLE | UART_INT_CAUSE_RX_TIMEOUT;
        HAL_ENABLE_IRQ(UART_IRQn);
    }
    else
    {
        hwp_debug_uart->int_mask.v = DEBUG_UART_INT_MASK_RX_DATA_AVAILABLE | DEBUG_UART_INT_MASK_RX_TIMEOUT;
        HAL_ENABLE_IRQ(UART1_IRQn);
    }

    return CO_ERR_SUCCESS;
}

uint8_t hal_uart_dma_send(uint8_t id, uint8_t *buf, uint16_t buf_len, void(*tx_done_cb)(uint16_t status))
{
    hal_uart_ctrl_t *uart;

    if(id >= HAL_UART_1 || buf == NULL || buf_len == 0)
    {
        sys_log_print(LOG_LEVEL_ERR, LOG_MOD_HAL, "uart dma tx invalid param\n\r");
        return CO_ERR_INVALID_PARAM;
    }

    HAL_SYS_DISABLE_IRQ();
    uart = &g_uart_ctrl[id];
    if( uart->tx_buf != NULL )
    {
        HAL_SYS_ENABLE_IRQ();
        // tx busy...
        sys_log_print(LOG_LEVEL_ERR, LOG_MOD_HAL, "uart dma tx is busy\n\r");
        return CO_ERR_INVALID_STATE;
    }

    uart->tx_buf     = buf;
    uart->tx_done_cb = tx_done_cb;
    g_hwp_uart[id]->ctrl.b.dma_mode = 1;

    hal_dma_start_transfer(HAL_UART0_TX_DMA_CH, DMA_SRC_UART0_TX , DMA_WIDTH_8_BITS, buf_len, buf);

    hwp_uart->int_mask.v |= UART_INT_MASK_TX_DMA_DONE;
    HAL_ENABLE_IRQ(UART_IRQn);
    HAL_SYS_ENABLE_IRQ();

    return CO_ERR_SUCCESS;
}

uint8_t hal_uart_dma_recv(uint8_t id, uint8_t *buf, uint16_t buf_len, void(*rx_done_cb)(uint16_t length))
{
    hal_uart_ctrl_t *uart;

    if(id >= HAL_UART_1 || buf == NULL || buf_len == 0)
    {
        sys_log_print(LOG_LEVEL_ERR, LOG_MOD_HAL, "uart dma rx invalid param\n\r");
        return CO_ERR_INVALID_PARAM;
    }
    
    HAL_SYS_DISABLE_IRQ();
    uart = &g_uart_ctrl[id];
    if( uart->rx_buf != NULL)
    {
        HAL_SYS_ENABLE_IRQ();
        sys_log_print(LOG_LEVEL_ERR, LOG_MOD_HAL, "uart dma rx is busy\n\r");
        return CO_ERR_INVALID_STATE;
    }

    g_hwp_uart[id]->ctrl.b.dma_mode = 1;
    
    uart->rx_buf      = buf;
    uart->rx_done_cb  = rx_done_cb;

    hal_dma_start_transfer(HAL_UART0_RX_DMA_CH, DMA_SRC_UART0_RX , DMA_WIDTH_8_BITS, buf_len, buf);

    hwp_uart->int_mask.v |= UART_INT_CAUSE_RX_DMA_TIMEOUT | UART_INT_CAUSE_RX_DMA_DONE | UART_INT_CAUSE_RX_LINE_ERR;
    HAL_ENABLE_IRQ(UART_IRQn);
    HAL_SYS_ENABLE_IRQ();

    return CO_ERR_SUCCESS;
}


uint8_t hal_uart_get_fifo_level(void)
{
    return hwp_uart->status.b.rx_fifo_level;
}

void hal_uart_set_rts(uint8_t id, bool ready)
{   
    //  Control the RTS. 
    if (ready)
    {
		    //hwp_uart->cmd_set.v = UART_RX_RTS;
    }
    else
    {
		    //hwp_uart->cmd_clr.v = UART_RX_RTS;
    }
}

char hal_uart_putc(uint8_t id, char ch)
{
    if(id == HAL_UART_0)
    {
        while(hwp_uart->status.b.tx_fifo_space == 0);
        hwp_uart->rxtx_buffer.v = (uint8_t)ch;
    }
    else
    {
        while(hwp_debug_uart->status.b.tx_fifo_level==HAL_UART_TX_FIFO_DPTH);
        hwp_debug_uart->rxtx_buffer.v = (uint8_t)ch;
    }
    return ch;
}

void hal_uart_puts(uint8_t id, const char *s)
{
    while(*s)hal_uart_putc(id, *s++);
}

bool hal_uart_is_sending(uint8_t id)
{
    if( id == HAL_UART_0 )
    {
        if( hwp_uart->status.b.tx_fifo_space < HAL_UART_TX_FIFO_DPTH || hwp_uart->status.b.tx_active)
        {
            return true;
        }
    }
    else
    {
        if(hwp_debug_uart->status.b.tx_fifo_level > 0 || hwp_debug_uart->status.b.tx_active)
        {
            return true;
        }
    }
    
    return false;
}

bool hal_uart_is_open(uint8_t id)
{
    if(id == HAL_UART_0)
    {
        if(hwp_clk_rst->uart0_root_cfg.v & CLKRST_UART0_ROOT_CFG_REG_UART0_ROOT_CLK_EN)
        {
            return true;
        }
        else
        {
            return false;
        }
    }
    else
    {
        if(hwp_clk_rst->dbg_hst_clk_cfg.v & CLKRST_DBG_HST_CLK_CFG_REG_DBG_HST_EN)
        {
            return true;
        }
        else
        {
            return false;
        }
    }
}

void hal_uart_fast_reopen(uint8_t id)
{
    if(id >= HAL_UART_ID_MAX)
    {
        return ;
    }
    
    memset(&g_uart_ctrl[id], 0, sizeof(hal_uart_ctrl_t));
    if(id == HAL_UART_0)
    {
        hwp_uart->cmd_set.v = g_uart_fast[HAL_UART_0].cmd;
        hwp_uart->cmd_clr.v = g_uart_fast[HAL_UART_0].clr;
        hwp_clk_rst->uart0_root_cfg.v = g_uart_fast[HAL_UART_0].clk;
        hwp_uart->ctrl.v = g_uart_fast[HAL_UART_0].ctrl;
    }
    else
    {
        hwp_debug_uart->ctrl.v = g_uart_fast[HAL_UART_1].ctrl;
        hwp_clk_rst->dbg_hst_clk_cfg.v = g_uart_fast[HAL_UART_1].clk;
        hwp_clk_rst->apb0_clk_enable_cfg.v |= CLKRST_APB0_CLK_ENABLE_CFG_REG_DBG_HST_PCLK_ALWAYS_EN | CLKRST_APB0_CLK_ENABLE_CFG_REG_DBG_HST_PCLK_EN;
    }
}


bool hal_uart_is_recv(uint8_t id)
{
    if(id == HAL_UART_0)
    {
        if(g_uart_ctrl[0].rx_buf != NULL)
        {
            if(g_hwp_uart[0]->ctrl.b.dma_mode)
            {
                return (hwp_sys_ifc->channel[HAL_UART0_RX_DMA_CH].std_ch_start_addr.v - (uint32_t)g_uart_ctrl[0].rx_buf);
            }
            else
            {
                return g_uart_ctrl[0].rx_data_len;
            }
        }
        return false;
    }
    return false;
}

