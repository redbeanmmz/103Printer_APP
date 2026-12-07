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
 * @file     _reg_sys_ifc.h
 *
 * @brief    -
 *
 *****************************************************************************
 */

#ifndef __REG_SYS_IFC_H__
#define __REG_SYS_IFC_H__



//MACROS of register get_ch
#define SYS_IFC_GET_CH_CH_TO_USE_MASK                                         (0xFUL)
#define SYS_IFC_GET_CH_CH_TO_USE(N)                                           (((N)<<0)&0xFUL)


//MACROS of register dma_status
#define SYS_IFC_DMA_STATUS_CH_BUSY_MASK                                       (0x7F0000UL)
#define SYS_IFC_DMA_STATUS_CH_BUSY(N)                                         (((N)<<16)&0x7F0000UL)
#define SYS_IFC_DMA_STATUS_CH_ENABLE_MASK                                     (0xFFUL)
#define SYS_IFC_DMA_STATUS_CH_ENABLE(N)                                       (((N)<<0)&0xFFUL)


//MACROS of register debug_status
#define SYS_IFC_DEBUG_STATUS_DBG_STATUS                                       (1<<0)


//MACROS of register std_ch_0_std_ch_ctrl
#define SYS_IFC_STD_CH_CTRL_FLUSH                                   (1<<16)
#define SYS_IFC_STD_CH_CTRL_REQ_SRC_MASK                            (0x1F00UL)
#define SYS_IFC_STD_CH_CTRL_REQ_SRC(N)                              (((N)<<8)&0x1F00UL)
#define SYS_IFC_STD_CH_CTRL_SIZE                                    (1<<5)
#define SYS_IFC_STD_CH_CTRL_AUTODISABLE                             (1<<4)
#define SYS_IFC_STD_CH_CTRL_CH_WR_HW_EXCH                           (1<<3)
#define SYS_IFC_STD_CH_CTRL_CH_RD_HW_EXCH                           (1<<2)
#define SYS_IFC_STD_CH_CTRL_DISABLE                                 (1<<1)
#define SYS_IFC_STD_CH_CTRL_ENABLE                                  (1<<0)


//MACROS of register std_ch_0_std_ch_status
#define SYS_IFC_STD_CH_STATUS_FIFO_EMPTY                            (1<<4)
#define SYS_IFC_STD_CH_STATUS_ENABLE                                (1<<0)


//MACROS of register std_ch_0_std_ch_start_addr
#define SYS_IFC_STD_CH_START_ADDR_START_ADDR_MASK                   (0xFFFFFFFFUL)
#define SYS_IFC_STD_CH_START_ADDR_START_ADDR(N)                     (((N)<<0)&0xFFFFFFFFUL)


//MACROS of register std_ch_0_std_ch_tc
#define SYS_IFC_STD_CH_TC_TC_MASK                                   (0x7FFFFFUL)
#define SYS_IFC_STD_CH_TC_TC(N)                                     (((N)<<0)&0x7FFFFFUL)


//MACROS of register std_ch_0_std_ch_apb_addr
#define SYS_IFC_STD_CH_APB_ADDR_APB_ADDR_MASK                       (0xFFFCUL)
#define SYS_IFC_STD_CH_APB_ADDR_APB_ADDR(N)                         (((N)<<2)&0xFFFCUL)
#define SYS_IFC_STD_CH_APB_ADDR_CH_DIR                              (1<<1)
#define SYS_IFC_STD_CH_APB_ADDR_APB_ADDR_SEL                        (1<<0)


//get_ch, offset:0x0
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  ch_to_use                               :4; /*[3:0], RO, 4'h0, This field indicates which standard channel to use. 
                                                          Before using a channel, the CPU read this register to know which channel must be used. After reading this registers, the channel is to be regarded as busy. 
                                                          After reading this register, if the CPU doesn't want to use the specified channel, the CPU must write a disable in the control register of the channel to release the channel. 
                                                          4'h0::use_ch0:   use Channel0
                                                          4'h1::use_ch1:   use Channel1
                                                          4'h2::use_ch2:   use Channel2
                                                          4'h3::use_ch3:   use Channel3
                                                          4'h4::use_ch4:   use Channel4
                                                          4'h5::use_ch5:   use Channel5
                                                          4'h6::use_ch6:   use Channel6
                                                          4'h7::use_ch7:   use Channel7
                                                          4'hf::all_busy:       all channels are busy*/
        uint32_t  reserved0                               :28; /*[31:4], RO, 28'h0, */
    }b;
}sys_ifc_get_ch_t;


//dma_status, offset:0x4
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  ch_enable                               :8; /*[7:0], RO, 8'h0, This register indicates which channel is enabled. It is a copy of the enable bit of the control register of each channel. One bit per channel, for example:: 
                                                          8'h00::all_ch_disabled:      all channel disabled
                                                          8'h01::ch0_enabled:          Ch0 enabled 
                                                          8'h02::ch1_enabled:           Ch1 enabled 
                                                          8'h04::ch2_enabled:           Ch2 enabled 
                                                          8'h05::ch_0_2_enabled:     Ch0 and Ch2 enabled 
                                                          8'h07::ch_0_1_2_enabled: Ch0, Ch1 and Ch2 enabled 
                                                          8'hff::ch_all_enabled:          all channels enabled*/
        uint32_t  reserved_15_8                           :8; /*[15:8], RO, 8'h0, */
        uint32_t  ch_busy                                 :7; /*[22:16], RO, 7'h0, This register indicates which standard channel is busy (this field doesn't include the RF_SPI channel). A standard channel is mark as busy, when a channel is enabled or a previous reading of the GET_CH register, the field CH_TO_USE indicates this channel. One bit per channel*/
        uint32_t  reserved_31_23                          :9; /*[31:23], RO, 9'h0, */
    }b;
}sys_ifc_dma_status_t;


//debug_status, offset:0x8
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  dbg_status                              :1; /*[0], RO, 1'h1, Debug Channel Status .
                                                          0:: dbg_ch_run: The debug channel is running (not idle) 
                                                          1::dbg_ch_idle: The debug channel is in idle mode*/
        uint32_t  reserved0                               :31; /*[31:1], RO, 31'h0, */
    }b;
}sys_ifc_debug_status_t;


//std_ch_ctrl, offset:0x20
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  enable                                  :1; /*[0], WRC, 1'h0, Channel Enable, write one in this bit enable the channel. 
                                                          When the channel is enabled, for a peripheral to memory transfer the DMA wait request from peripheral to start transfer.*/
        uint32_t  disable                                 :1; /*[1], WRC, 1'h0, Channel Disable, write one in this bit disable the channel. 
                                                          When writing one in this bit, the current AHB transfer and current APB transfer (if one in progress) is completed and the channel is then disabled.*/
        uint32_t  ch_rd_hw_exch                           :1; /*[2], RW, 1'h0, Read FIFO data exchange high 8-bit and low 8-bit. 
                                                          0:: Exchange   
                                                          1:: No_exchange*/
        uint32_t  ch_wr_hw_exch                           :1; /*[3], RW, 1'h0, Set Auto-disable mode
                                                          0:: auto_dis_mode0:  when TC reach zero the channel is not automatically released.
                                                          1:: auto_dis_mode1:  At the end of the transfer when TC reach zero the channel is automatically disabled. the current channel is released.*/
        uint32_t  autodisable                             :1; /*[4], RW, 1'h1, Set Auto-disable mode
                                                          0::auto_disableclose:  when TC reach zero the channel is not automatically released.
                                                          1::auto_disableopen:  At the end of the transfer when TC reach zero the channel is automatically disabled. the current channel is released.*/
        uint32_t  size                                    :1; /*[5], RW, 1'h0, Peripheral Size 
                                                          0::per_size_8:   8-bit peripheral 
                                                          1::per_size_32: 32-bit peripheral*/
        uint32_t  reserved2                               :2; /*[7:6], RO, 2'h0, */
        uint32_t  req_src                                 :5; /*[12:8], RW, 5'h1f, Select DMA Request source
                                                          0: MDU_TX  
                                                          1: MDU_RX
                                                          2: UART0_TX 
                                                          3: UART0_RX
                                                          4: IR_TX
                                                          5: IR_RX
                                                          6: SYS_ID_SPI_TX
                                                          7: SYS_ID_SPI_RX
                                                          8: SYS_ID_DEBUG_UART_TX 
                                                          9: SYS_ID_DEBUG_UART_RX
                                                          10: SYS_ID_I2C_TX
                                                          11: SYS_ID_I2C_RX
                                                          12: GPT CH0 RX 
                                                          13: GPT CH1 RX
                                                          14: GPT CH2 RX
                                                          15: GPT CH3 RX
                                                          16: GPT CH4 RX
                                                          17: GPT CH5 RX*/
        uint32_t  reserved1                               :3; /*[15:13], RO, 3'h0, */
        uint32_t  flush                                   :1; /*[16], RW, 1'h0, When set, flush the internal FIFO channel. 
                                                          This bit must be used only in case of Rx transfer. Until this bit is 1, the APB request is masked. The flush doesn't release the channel. 
                                                          Before writting back this bit to zero the interNonel fifo must empty.*/
        uint32_t  reserved0                               :15; /*[31:17], RO, 15'h0, */
    }b;
}sys_ifc_std_ch_ctrl_t;


//std_ch_status, offset:0x24
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  enable                                  :1; /*[0], RO, 1'h0, Enable bit, when '1' the channel is running*/
        uint32_t  reserved1                               :3; /*[3:1], RO, 3'h0, */
        uint32_t  fifo_empty                              :1; /*[4], RO, 1'h1, The internal channel fifo is empty*/
        uint32_t  reserved0                               :27; /*[31:5], RO, 27'h0, */
    }b;
}sys_ifc_std_ch_status_t;


//std_ch_start_addr, offset:0x28
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  start_addr                              :32; /*[31:0], RW, 32'hFFFFFFFF, AHB Address. This field represent the start address of the transfer. 
                                                          For a 32-bit peripheral, this address must be aligned 32-bit.*/
    }b;
}sys_ifc_std_ch_start_addr_t;


//std_ch_tc, offset:0x2c
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  tc                                      :23; /*[22:0], RW, 23'h7FFFFF, Transfer Count, this field indicated the transfer size_ in bytes to perform. 
                                                          During a transfer a write in this register add the new value to the current TC. 
                                                          A read of this register return the current current transfer count.*/
        uint32_t  reserved0                               :9; /*[31:23], RO, 9'h0, */
    }b;
}sys_ifc_std_ch_tc_t;


//std_ch_apb_addr, offset:0x30
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  apb_addr_sel                            :1; /*[0], RW, 1'h0, when 1, sel the config apb addr, otherwise select original style.*/
        uint32_t  ch_dir                                  :1; /*[1], RW, 1'h0, when apb_addr_sel is 1, using ch_dir for direction: 0 ahb to apb, otherwise apb to ahb.*/
        uint32_t  apb_addr                                :14; /*[15:2], RW, 14'h0, when one ID, with multiple request, use this address to replace the auto style. The really used apb address is  {apb_addr, 2'b00}.*/
        uint32_t  reserved0                               :16; /*[31:16], RO, 16'h0, */
    }b;
}sys_ifc_std_ch_apb_addr_t;


//just_align_ch_0, offset:0x34
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  reserved0                               :32; /*[31:0], RO, 32'h0, */
    }b;
}sys_ifc_just_align_ch_0_t;


//just_align_ch_1, offset:0x38
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  reserved0                               :32; /*[31:0], RO, 32'h0, */
    }b;
}sys_ifc_just_align_ch_1_t;


//just_align_ch_2, offset:0x3c
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  reserved0                               :32; /*[31:0], RO, 32'h0, */
    }b;
}sys_ifc_just_align_ch_2_t;


#define SYS_IFC_CHANNEL_NUM                             2

typedef struct
{
    volatile    sys_ifc_std_ch_ctrl_t         std_ch_ctrl;
    volatile    sys_ifc_std_ch_status_t       std_ch_status;
    volatile    sys_ifc_std_ch_start_addr_t   std_ch_start_addr;
    volatile    sys_ifc_std_ch_tc_t           std_ch_tc;
    volatile    sys_ifc_std_ch_apb_addr_t     std_ch_apb_addr;
    volatile    sys_ifc_just_align_ch_0_t     just_align_ch_0;
    volatile    sys_ifc_just_align_ch_1_t     just_align_ch_1;
    volatile    sys_ifc_just_align_ch_2_t     just_align_ch_2;
}sys_ifc_chn_config_t;

typedef struct
{
    volatile    sys_ifc_get_ch_t                        get_ch;
    volatile    sys_ifc_dma_status_t                    dma_status;
    volatile    sys_ifc_debug_status_t                  debug_status;
    volatile    reg_rsvd_space_t                        reserved0[5];
    volatile    sys_ifc_chn_config_t                    channel[SYS_IFC_CHANNEL_NUM];
}hwp_sys_ifc_t;

#endif
