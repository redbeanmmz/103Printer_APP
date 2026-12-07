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
 * @file     _reg_ir.h
 *
 * @brief    -
 *
 *****************************************************************************
 */

#ifndef __REG_IR_H__
#define __REG_IR_H__



//MACROS of register ir_ctrl
#define IR_IR_CTRL_SW_HW_MODE                                                 (1<<31)
#define IR_CTRL_IR_BIT_CYCLE_MASK                                             (0xFFFC00UL)
#define IR_CTRL_IR_BIT_CYCLE(N)                                               (((N)<<10)&0xFFFC00UL)
#define IR_IR_CTRL_TXRX_MODE                                                  (1<<9)
#define IR_IR_CTRL_TX_REPEAT_MODE                                             (1<<8)
#define IR_CTRL_IR_DATACODE_VERIFY                                            (1<<7)
#define IR_CTRL_IR_USERCODE_VERIFY                                            (1<<6)
#define IR_CTRL_IR_INT_VERIFY_EN                                              (1<<5)
#define IR_CTRL_IR_INT_EN                                                     (1<<4)
#define IR_CTRL_IR_END_DETECT_EN                                              (1<<3)
#define IR_CTRL_IR_MODE_MASK                                                  (0x6UL)
#define IR_CTRL_IR_MODE(N)                                                    (((N)<<1)&0x6UL)
#define IR_CTRL_IR_EN                                                         (1<<0)


//MACROS of register ir_tx_config
#define IR_IR_TX_CONFIG_BIT_TIME_2_MASK                                       (0xFFFC0000UL)
#define IR_IR_TX_CONFIG_BIT_TIME_2(N)                                         (((N)<<18)&0xFFFC0000UL)
#define IR_IR_TX_CONFIG_BIT_TIME_1_MASK                                       (0x3FFF0UL)
#define IR_IR_TX_CONFIG_BIT_TIME_1(N)                                         (((N)<<4)&0x3FFF0UL)
#define IR_IR_TX_CONFIG_CARRIER_CNT_CLR                                       (1<<3)
#define IR_TX_CONFIG_IR_DEBUG_SEL                                             (1<<2)
#define IR_TX_CONFIG_IR_TX_POL                                                (1<<1)
#define IR_IR_TX_CONFIG_TX_START                                              (1<<0)


//MACROS of register ir_carry_config
#define IR_CARRY_CONFIG_IR_CARRY_HIGH_MASK                                    (0xFFC00UL)
#define IR_CARRY_CONFIG_IR_CARRY_HIGH(N)                                      (((N)<<10)&0xFFC00UL)
#define IR_CARRY_CONFIG_IR_CARRY_LOW_MASK                                     (0x3FFUL)
#define IR_CARRY_CONFIG_IR_CARRY_LOW(N)                                       (((N)<<0)&0x3FFUL)


//MACROS of register ir_time_1
#define IR_TIME_1_IR_TIME_S1_MASK                                             (0xFFFFFUL)
#define IR_TIME_1_IR_TIME_S1(N)                                               (((N)<<0)&0xFFFFFUL)


//MACROS of register ir_time_2
#define IR_TIME_2_IR_TIME_S2_MASK                                             (0xFFFFFUL)
#define IR_TIME_2_IR_TIME_S2(N)                                               (((N)<<0)&0xFFFFFUL)


//MACROS of register ir_time_3
#define IR_TIME_3_IR_TIME_S3_MASK                                             (0xFFFFFUL)
#define IR_TIME_3_IR_TIME_S3(N)                                               (((N)<<0)&0xFFFFFUL)


//MACROS of register ir_time_4
#define IR_TIME_4_IR_TIME_S4_MASK                                             (0xFFFFFUL)
#define IR_TIME_4_IR_TIME_S4(N)                                               (((N)<<0)&0xFFFFFUL)


//MACROS of register ir_time_5
#define IR_TIME_5_IR_TIME_S5_MASK                                             (0xFFFFFUL)
#define IR_TIME_5_IR_TIME_S5(N)                                               (((N)<<0)&0xFFFFFUL)


//MACROS of register ir_rx_code
#define IR_RX_CODE_IR_RX_DATACODE_MASK                                        (0xFFFF0000UL)
#define IR_RX_CODE_IR_RX_DATACODE(N)                                          (((N)<<16)&0xFFFF0000UL)
#define IR_RX_CODE_IR_RX_USERCODE_MASK                                        (0xFFFFUL)
#define IR_RX_CODE_IR_RX_USERCODE(N)                                          (((N)<<0)&0xFFFFUL)


//MACROS of register ir_tx_code
#define IR_TX_CODE_IR_TX_DATACODE_MASK                                        (0xFFFF0000UL)
#define IR_TX_CODE_IR_TX_DATACODE(N)                                          (((N)<<16)&0xFFFF0000UL)
#define IR_TX_CODE_IR_TX_USERCODE_MASK                                        (0xFFFFUL)
#define IR_TX_CODE_IR_TX_USERCODE(N)                                          (((N)<<0)&0xFFFFUL)


//MACROS of register ir_fsm
#define IR_FSM_R_IR_RX_FIFO_WRCLR_DONE                                        (1<<21)
#define IR_FSM_R_IR_TX_FIFO_RDCLR_DONE                                        (1<<20)
#define IR_FSM_R_IR_RX_DMA_DONE                                               (1<<19)
#define IR_FSM_R_IR_TX_DMA_DONE                                               (1<<18)
#define IR_FSM_R_IR_RX_FIFO_USEDW_MASK                                        (0x3C000UL)
#define IR_FSM_R_IR_RX_FIFO_USEDW(N)                                          (((N)<<14)&0x3C000UL)
#define IR_FSM_R_IR_RX_FIFO_FULL                                              (1<<13)
#define IR_FSM_R_IR_RX_FIFO_EMPTY                                             (1<<12)
#define IR_FSM_R_IR_TX_FIFO_USEDW_MASK                                        (0xF00UL)
#define IR_FSM_R_IR_TX_FIFO_USEDW(N)                                          (((N)<<8)&0xF00UL)
#define IR_FSM_R_IR_TX_FIFO_FULL                                              (1<<7)
#define IR_FSM_R_IR_TX_FIFO_EMPTY                                             (1<<6)
#define IR_FSM_R_IR_TX_REPEAT                                                 (1<<5)
#define IR_FSM_R_IR_TRANSMIT_OK                                               (1<<4)
#define IR_FSM_R_IR_REPEAT                                                    (1<<3)
#define IR_FSM_R_IR_DATACODE_VERIFY                                           (1<<2)
#define IR_FSM_R_IR_USERCODE_VERIFY                                           (1<<1)
#define IR_FSM_R_IR_RECEIVED_OK                                               (1<<0)


//MACROS of register ir_tx_fifo
#define IR_IR_TX_FIFO_TXDATA_HI_LO                                            (1<<31)
#define IR_IR_TX_FIFO_TX_DATA_LEN_MASK                                        (0x7FFFFFFFUL)
#define IR_IR_TX_FIFO_TX_DATA_LEN(N)                                          (((N)<<0)&0x7FFFFFFFUL)


//MACROS of register ir_rx_fifo
#define IR_IR_RX_FIFO_RXDATA_HI_LO                                            (1<<31)
#define IR_IR_RX_FIFO_RX_DATA_LEN_MASK                                        (0x7FFFFFFFUL)
#define IR_IR_RX_FIFO_RX_DATA_LEN(N)                                          (((N)<<0)&0x7FFFFFFFUL)


//MACROS of register ir_dma_config
#define IR_IR_DMA_CONFIG_RX_DMA_REQ_CONDITION                                 (1<<3)
#define IR_IR_DMA_CONFIG_TX_DMA_REQ_CONDITION                                 (1<<2)
#define IR_IR_DMA_CONFIG_RX_DMA_ENABLE                                        (1<<1)
#define IR_IR_DMA_CONFIG_TX_DMA_ENABLE                                        (1<<0)


//MACROS of register ir_fifo_config
#define IR_IR_FIFO_CONFIG_RX_FIFO_WR_CLR                                      (1<<3)
#define IR_IR_FIFO_CONFIG_RX_FIFO_RD_CLR                                      (1<<2)
#define IR_IR_FIFO_CONFIG_TX_FIFO_WR_CLR                                      (1<<1)
#define IR_IR_FIFO_CONFIG_TX_FIFO_RD_CLR                                      (1<<0)


//MACROS of register ir_clear_status
#define IR_CLEAR_STATUS_IR_INT_CLR                                            (1<<6)
#define IR_CLEAR_STATUS_IR_RX_DMA_DONE_CLR                                    (1<<5)
#define IR_CLEAR_STATUS_IR_TX_DMA_DONE_CLR                                    (1<<4)
#define IR_CLEAR_STATUS_IR_TX_REPEAT_CLR                                      (1<<3)
#define IR_CLEAR_STATUS_IR_TRANSMIT_OK_CLR                                    (1<<2)
#define IR_CLEAR_STATUS_IR_REPEAT_CLR                                         (1<<1)
#define IR_CLEAR_STATUS_IR_RECEIVED_OK_CLR                                    (1<<0)


//MACROS of register ir_idle_thres
#define IR_IR_IDLE_THRES_THRES_MASK                                           (0x7FFFFFFFUL)
#define IR_IR_IDLE_THRES_THRES(N)                                             (((N)<<0)&0x7FFFFFFFUL)



//ir_ctrl, offset:0x0
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  ir_en                                   :1; /*[0], RW, 1'b1, 0:: Disable: Disable IR function
                                                          1:: Enable: Enable IR function*/
        uint32_t  ir_mode                                 :2; /*[2:1], RW, 2'b0, This field is only valid when ir is in hardware receive/transmit
                                                          0:: NEC: NEC mode
                                                          1:: 9012: Toshiba 9012 mode
                                                          2:: RC5: Philips RC5*/
        uint32_t  ir_end_detect_en                        :1; /*[3], RW, 1'b0, 0:: Disalbe: Disable detect end bit
                                                          1:: Enable: Enable detect end bit*/
        uint32_t  ir_int_en                               :1; /*[4], RW, 1'b1, 0:: Disable: Disable ir interrupt generation
                                                          1:: Enable: Enable ir interrupt generation*/
        uint32_t  ir_int_verify_en                        :1; /*[5], RW, 1'b0, 0:: Diable: Disable ir interrupt generation by verify
                                                          1:: Enable: Enable ir interrupt generation by verify*/
        uint32_t  ir_usercode_verify                      :1; /*[6], RW, 1'b0, 0:: Disable: Disable verify usercode
                                                          1:: Enable: Enable verify usercode*/
        uint32_t  ir_datacode_verify                      :1; /*[7], RW, 1'h0, 0:: Disable: Disable verify datacode
                                                          1:: Enable: Enable verify datacode*/
        uint32_t  tx_repeat_mode                          :1; /*[8], RW, 1'b0, control if ir stay in hardware repeat mode
                                                          0::Disable: Not in tx repeat mode
                                                          1::Enable: In tx repeat mode*/
        uint32_t  txrx_mode                               :1; /*[9], RW, 1'b0, control ir work in transmit or receive mode
                                                          0::Rx: in receive mode
                                                          1::Tx: In tx mode*/
        uint32_t  ir_bit_cycle                            :14; /*[23:10], RW, 14'h49, bit cycle
                                                          in nec/9012 tx mode, it represents 0.56ms in bit sending (low/high parts in one bit transmitting)
                                                          in rc5 tx mode, it represents 0.9ms, that is half cycle of one bit*/
        uint32_t  reserved0                               :7; /*[30:24], RO, 7'h0, */
        uint32_t  sw_hw_mode                              :1; /*[31], RW, 1'b0, control ir in hardware/software mode
                                                          0: hardware mode
                                                          1: software mode*/
    }b;
}ir_ctrl_t;


//ir_tx_config, offset:0x4
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  tx_start                                :1; /*[0], W1S, 1'b0, in ir hardware mode, write 1 to this bit will start ir transmit, in hardware repeat mode, once write 1 to this bit will start a repeat
                                                          in ir software mode, no need to set this bit*/
        uint32_t  ir_tx_pol                               :1; /*[1], RW, 1'b1, control polarity of ir transmit output
                                                          1'b1: default 
                                                          1'b0: change polarity*/
        uint32_t  ir_debug_sel                            :1; /*[2], RW, 1'b0, ir debug mux sel signal
                                                          1'b0: {5'h0, ir_tx_out, ir_tx_cst}
                                                          1'b1: {14'h0, ir_tx_out_sync1, ir_tx_carry}*/
        uint32_t  carrier_cnt_clr                         :1; /*[3], W1C, 1'b0, write 1 clear carrier counter to 0*/
        uint32_t  bit_time_1                              :14; /*[17:4], RW, 14'ha, bit time 1
                                                          in nec/9012 tx mode, it represents cycle numbers in transmitting logic 0*/
        uint32_t  bit_time_2                              :14; /*[31:18], RW, 14'h26, bit time 2
                                                          in nec/9012 tx mode, it represents cycle numbers in transmitting logic 1
                                                          in rc5 tx mode, it represents cycle numbers in transmitting one bit, either logic 0 or logic 1*/
    }b;
}ir_tx_config_t;


//ir_carry_config, offset:0x8
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  ir_carry_low                            :10; /*[9:0], RW, 10'd114, config num of ir tx clock cycles of low level of carrier. The real low level time = (ir_carry_low) ir tx clock cycles*/
        uint32_t  ir_carry_high                           :10; /*[19:10], RW, 10'd228, config num of ir tx clock cycles of high level of carrier. The real high level time = (ir_carry_high) ir tx clock cycles*/
        uint32_t  reserved0                               :12; /*[31:20], RO, 12'd0, */
    }b;
}ir_carry_config_t;


//ir_time_1, offset:0xc
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  ir_time_s1                              :20; /*[19:0], RW, 20'd255, 9ms high time                 
                                                          in nec/9012 tx mode, it represents cycle numbers in state s1
                                                          in rc5 tx mode, it represets cycle numbers sending a bit, which also represents cycle numbers in state s1*/
        uint32_t  reserved0                               :12; /*[31:20], RO, 12'h0, */
    }b;
}ir_time_1_t;


//ir_time_2, offset:0x10
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  ir_time_s2                              :20; /*[19:0], RW, 20'd319, 2.25ms low time*/
        uint32_t  reserved0                               :12; /*[31:20], RO, 12'h0, */
    }b;
}ir_time_2_t;


//ir_time_3, offset:0x14
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  ir_time_s3                              :20; /*[19:0], RW, 20'd415, 4.5ms low time
                                                          in nec/9012 tx mode, it represents cycle numbers in state s2
                                                          */
        uint32_t  reserved0                               :12; /*[31:20], RO, 12'h0, */
    }b;
}ir_time_3_t;


//ir_time_4, offset:0x18
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  ir_time_s4                              :20; /*[19:0], RW, 20'd447, s3 max value*/
        uint32_t  reserved0                               :12; /*[31:20], RO, 12'h0, */
    }b;
}ir_time_4_t;


//ir_time_5, offset:0x1c
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  ir_time_s5                              :20; /*[19:0], RW, 20'd3199, one frame time*/
        uint32_t  reserved0                               :12; /*[31:20], RO, 12'h0, */
    }b;
}ir_time_5_t;


//ir_rx_code, offset:0x20
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  ir_rx_usercode                          :16; /*[15:0], RO, 16'h0, ir rx user code*/
        uint32_t  ir_rx_datacode                          :16; /*[31:16], RO, 16'h0, ir rx data code*/
    }b;
}ir_rx_code_t;


//ir_tx_code, offset:0x24
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  ir_tx_usercode                          :16; /*[15:0], RW, 16'h0, ir tx user code*/
        uint32_t  ir_tx_datacode                          :16; /*[31:16], RW, 16'h0, ir tx data code*/
    }b;
}ir_tx_code_t;


//ir_fsm, offset:0x28
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  r_ir_received_ok                        :1; /*[0], RO, 1'b0, indicate if ir received ok*/
        uint32_t  r_ir_usercode_verify                    :1; /*[1], RO, 1'b0, indicate if ir usercode is verified*/
        uint32_t  r_ir_datacode_verify                    :1; /*[2], RO, 1'b0, indicate if ir datacode is verified*/
        uint32_t  r_ir_repeat                             :1; /*[3], RO, 1'b0, indicate if ir in hardware receive repeat mode*/
        uint32_t  r_ir_transmit_ok                        :1; /*[4], RO, 1'b0, indicate if ir transmits ok*/
        uint32_t  r_ir_tx_repeat                          :1; /*[5], RO, 1'b0, indicate if in hardware transmit repeat mode*/
        uint32_t  r_ir_tx_fifo_empty                      :1; /*[6], RO, 1'b1, indicate if write fifo is empty*/
        uint32_t  r_ir_tx_fifo_full                       :1; /*[7], RO, 1'b0, indicate if write fifo is full*/
        uint32_t  r_ir_tx_fifo_usedw                      :4; /*[11:8], RO, 4'h0, indicate write fifo used data*/
        uint32_t  r_ir_rx_fifo_empty                      :1; /*[12], RO, 1'b1, indicate if write fifo is empty*/
        uint32_t  r_ir_rx_fifo_full                       :1; /*[13], RO, 1'b0, indicate if write fifo is full*/
        uint32_t  r_ir_rx_fifo_usedw                      :4; /*[17:14], RO, 4'h0, indicate write fifo used data*/
        uint32_t  r_ir_tx_dma_done                        :1; /*[18], RO, 1'b0, indicate if tx dma transfer is done*/
        uint32_t  r_ir_rx_dma_done                        :1; /*[19], RO, 1'b0, indicate if rx dma transfer is done*/
        uint32_t  r_ir_tx_fifo_rdclr_done                 :1; /*[20], RO, 1'b0, set tx_fifo_rd_clr will sync txfifo rdclr signal to ir clk domain, when rdclr signal done, sync back to pclk domain, and set this field*/
        uint32_t  r_ir_rx_fifo_wrclr_done                 :1; /*[21], RO, 1'b0, set rx_fifo_wr_clr will sync rxfifo wrclr signal to ir clk domain, when wrclr signal done, sync back to pclk domain, and set this field*/
        uint32_t  reserved0                               :10; /*[31:22], RO, 10'h0, */
    }b;
}ir_fsm_t;


//ir_tx_fifo, offset:0x2c
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  tx_data_len                             :31; /*[30:0], WO, 31'h0, (tx_data_len+1) * ir_clock_cycle = actual data length, i.e. the unit of this field is the period of ir_clock.*/
        uint32_t  txdata_hi_lo                            :1; /*[31], WO, 1'b0, indicate high or low of transmit trans*/
    }b;
}ir_tx_fifo_t;


//ir_rx_fifo, offset:0x30
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  rx_data_len                             :31; /*[30:0], RO, 31'h0, (rx_data_len+1) * ir_clock_cycle = actual data length, i.e. the unit of this field is the period of ir_clock.*/
        uint32_t  rxdata_hi_lo                            :1; /*[31], RO, 1'b0, indicate high or low of received trans*/
    }b;
}ir_rx_fifo_t;


//ir_dma_config, offset:0x34
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  tx_dma_enable                           :1; /*[0], RW, 1'b0, 1'b0: inidicate dma transfer mode is disable
                                                          1'b1: inidicate dma transfer mode is enable, ir tx is enable, and controlled by software*/
        uint32_t  rx_dma_enable                           :1; /*[1], RW, 1'b0, 1'b0: inidicate dma receive mode is disable
                                                          1'b1: inidicate dma receive mode is enable, ir rx is enable, and controlled by software*/
        uint32_t  tx_dma_req_condition                    :1; /*[2], RW, 1'b0, 1'b0: inidicate dma req is asserted when tx fifo is half-empty
                                                          1'b1: inidicate dma req is asserted when tx fifo is unfull*/
        uint32_t  rx_dma_req_condition                    :1; /*[3], RW, 1'b0, 1'b0: inidicate dma req is asserted when rx fifo is half-full
                                                          1'b1: inidicate dma req is asserted when rx fifo is unempty*/
        uint32_t  reserved0                               :28; /*[31:4], RO, 28'h0, */
    }b;
}ir_dma_config_t;


//ir_fifo_config, offset:0x38
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  tx_fifo_rd_clr                          :1; /*[0], W1S, 1'b0, set 1 clear tx fifo read pointer(clear to 0)*/
        uint32_t  tx_fifo_wr_clr                          :1; /*[1], W1S, 1'b0, set 1 clear tx fifo write pointer(clear to 0)*/
        uint32_t  rx_fifo_rd_clr                          :1; /*[2], W1S, 1'b0, set 1 clear rx fifo read pointer(clear to 0)*/
        uint32_t  rx_fifo_wr_clr                          :1; /*[3], W1S, 1'b0, set 1 clear rx fifo write pointer(clear to 0)*/
        uint32_t  reserved0                               :28; /*[31:4], RO, 28'h0, */
    }b;
}ir_fifo_config_t;


//ir_clear_status, offset:0x3c
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  ir_received_ok_clr                      :1; /*[0], W1S, 1'b0, set 1 clear ir received ok status*/
        uint32_t  ir_repeat_clr                           :1; /*[1], W1S, 1'b0, set 1 clear ir rx repeat status*/
        uint32_t  ir_transmit_ok_clr                      :1; /*[2], W1S, 1'b0, set 1 clear ir transmit ok status*/
        uint32_t  ir_tx_repeat_clr                        :1; /*[3], W1S, 1'b0, set 1 clear ir tx repeat status*/
        uint32_t  ir_tx_dma_done_clr                      :1; /*[4], W1S, 1'b0, set 1 clear ir tx dma done*/
        uint32_t  ir_rx_dma_done_clr                      :1; /*[5], W1S, 1'b0, set 1 clear ir rx dma done*/
        uint32_t  ir_int_clr                              :1; /*[6], W1S, 1'b0, set 1 clear ir interrupt*/
        uint32_t  reserved0                               :25; /*[31:7], RO, 25'h0, */
    }b;
}ir_clear_status_t;


//ir_idle_thres, offset:0x40
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  thres                                   :31; /*[30:0], RW, 31'h500, config this threshold to identify the cycles of idle/end state during software transmiting or  receiving*/
        uint32_t  reserved0                               :1; /*[31], RO, 1'b0, */
    }b;
}ir_idle_thres_t;

typedef struct
{
    volatile    ir_ctrl_t                               ir_ctrl;
    volatile    ir_tx_config_t                          ir_tx_config;
    volatile    ir_carry_config_t                       ir_carry_config;
    volatile    ir_time_1_t                             ir_time_1;
    volatile    ir_time_2_t                             ir_time_2;
    volatile    ir_time_3_t                             ir_time_3;
    volatile    ir_time_4_t                             ir_time_4;
    volatile    ir_time_5_t                             ir_time_5;
    volatile    ir_rx_code_t                            ir_rx_code;
    volatile    ir_tx_code_t                            ir_tx_code;
    volatile    ir_fsm_t                                ir_fsm;
    volatile    ir_tx_fifo_t                            ir_tx_fifo;
    volatile    ir_rx_fifo_t                            ir_rx_fifo;
    volatile    ir_dma_config_t                         ir_dma_config;
    volatile    ir_fifo_config_t                        ir_fifo_config;
    volatile    ir_clear_status_t                       ir_clear_status;
    volatile    ir_idle_thres_t                         ir_idle_thres;
}hwp_ir_t;

#endif
