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
 * @file     _reg_spi.h
 *
 * @brief    -
 *
 *****************************************************************************
 */

#ifndef __REG_SPI_H__
#define __REG_SPI_H__



//MACROS of register ctrl
#define SPI_CTRL_INPUT_SEL_MASK                                               (0xC0000000UL)
#define SPI_CTRL_INPUT_SEL(N)                                                 (((N)<<30)&0xC0000000UL)
#define SPI_CTRL_DATA_MUX_SEL                                                 (1<<29)
#define SPI_CTRL_OE_DELAY_MASK                                                (0x1F000000UL)
#define SPI_CTRL_OE_DELAY(N)                                                  (((N)<<24)&0x1F000000UL)
#define SPI_CTRL_DCX_OEN                                                      (1<<23)
#define SPI_CTRL_LCD_3_LINE                                                   (1<<22)
#define SPI_CTRL_FRAME_SIZE_MASK                                              (0x3F0000UL)
#define SPI_CTRL_FRAME_SIZE(N)                                                (((N)<<16)&0x3F0000UL)
#define SPI_CTRL_CS_PULSE_MASK                                                (0xC000UL)
#define SPI_CTRL_CS_PULSE(N)                                                  (((N)<<14)&0xC000UL)
#define SPI_CTRL_CS_DELAY_MASK                                                (0x3000UL)
#define SPI_CTRL_CS_DELAY(N)                                                  (((N)<<12)&0x3000UL)
#define SPI_CTRL_DI_DELAY_MASK                                                (0xC00UL)
#define SPI_CTRL_DI_DELAY(N)                                                  (((N)<<10)&0xC00UL)
#define SPI_CTRL_DO_DELAY_MASK                                                (0x300UL)
#define SPI_CTRL_DO_DELAY(N)                                                  (((N)<<8)&0x300UL)
#define SPI_CTRL_CLOCK_DELAY_MASK                                             (0xC0UL)
#define SPI_CTRL_CLOCK_DELAY(N)                                               (((N)<<6)&0xC0UL)
#define SPI_CTRL_CLOCK_POLARITY                                               (1<<5)
#define SPI_CTRL_INPUT_MODE                                                   (1<<4)
#define SPI_CTRL_CS_SEL_MASK                                                  (0x6UL)
#define SPI_CTRL_CS_SEL(N)                                                    (((N)<<1)&0x6UL)
#define SPI_CTRL_ENABLE                                                       (1<<0)


//MACROS of register status
#define SPI_STATUS_FIFO_FLUSH                                                 (1<<30)
#define SPI_STATUS_RX_LEVEL_MASK                                              (0x1F000000UL)
#define SPI_STATUS_RX_LEVEL(N)                                                (((N)<<24)&0x1F000000UL)
#define SPI_STATUS_TX_SPACE_MASK                                              (0x1F0000UL)
#define SPI_STATUS_TX_SPACE(N)                                                (((N)<<16)&0x1F0000UL)
#define SPI_STATUS_RX_DMA_DONE                                                (1<<15)
#define SPI_STATUS_RX_TH                                                      (1<<14)
#define SPI_STATUS_TX_DMA_DONE                                                (1<<13)
#define SPI_STATUS_TX_TH                                                      (1<<12)
#define SPI_STATUS_RX_OVF                                                     (1<<11)
#define SPI_STATUS_RX_UDF                                                     (1<<10)
#define SPI_STATUS_TX_OVF                                                     (1<<9)
#define SPI_STATUS_CAUSE_RX_DMA_IRQ                                           (1<<7)
#define SPI_STATUS_CAUSE_RX_TH_IRQ                                            (1<<6)
#define SPI_STATUS_CAUSE_TX_DMA_IRQ                                           (1<<5)
#define SPI_STATUS_CAUSE_TX_TH_IRQ                                            (1<<4)
#define SPI_STATUS_CAUSE_RX_OVF_IRQ                                           (1<<3)
#define SPI_ACTIVE_STATUS                                                     (1<<0)


//MACROS of register rxtx_buffer
#define SPI_RXTX_BUFFER_INPUT_DATA                                            (1<<31)
#define SPI_RXTX_BUFFER_CS_MASK                                               (0x60000000UL)
#define SPI_RXTX_BUFFER_CS(N)                                                 (((N)<<29)&0x60000000UL)
#define SPI_RXTX_BUFFER_DATA_MASK                                             (0x1FFFFFFFUL)
#define SPI_RXTX_BUFFER_DATA(N)                                               (((N)<<0)&0x1FFFFFFFUL)


//MACROS of register cfg
#define SPI_CFG_CLOCK_LIMITER                                                 (1<<28)
#define SPI_CFG_CLOCK_DIVIDER_MASK                                            (0x3FF0000UL)
#define SPI_CFG_CLOCK_DIVIDER(N)                                              (((N)<<16)&0x3FF0000UL)
#define SPI_CFG_CS_POLARITY_3                                                 (1<<3)
#define SPI_CFG_CS_POLARITY_2                                                 (1<<2)
#define SPI_CFG_CS_POLARITY_1                                                 (1<<1)
#define SPI_CFG_CS_POLARITY_0                                                 (1<<0)


//MACROS of register pattern
#define SPI_PATTERN_SELECTOR                                                  (1<<9)
#define SPI_PATTERN_MODE                                                      (1<<8)
#define SPI_PATTERN_MASK                                                      (0xFFUL)
#define SPI_PATTERN(N)                                                        (((N)<<0)&0xFFUL)


//MACROS of register stream
#define TX_STREAM_STOP_WITH_RX_DMA_DONE                                       (1<<16)
#define SPI_TX_STREAM_MODE                                                    (1<<8)
#define SPI_TX_STREAM_BIT                                                     (1<<0)


//MACROS of register pin_control
#define SPI_PIN_CONTROL_CS3_CTRL_MASK                                         (0xC00UL)
#define SPI_PIN_CONTROL_CS3_CTRL(N)                                           (((N)<<10)&0xC00UL)
#define SPI_PIN_CONTROL_CS2_CTRL_MASK                                         (0x300UL)
#define SPI_PIN_CONTROL_CS2_CTRL(N)                                           (((N)<<8)&0x300UL)
#define SPI_PIN_CONTROL_CS1_CTRL_MASK                                         (0xC0UL)
#define SPI_PIN_CONTROL_CS1_CTRL(N)                                           (((N)<<6)&0xC0UL)
#define SPI_PIN_CONTROL_CS0_CTRL_MASK                                         (0x30UL)
#define SPI_PIN_CONTROL_CS0_CTRL(N)                                           (((N)<<4)&0x30UL)
#define SPI_PIN_CONTROL_DO_CTRL_MASK                                          (0xCUL)
#define SPI_PIN_CONTROL_DO_CTRL(N)                                            (((N)<<2)&0xCUL)
#define SPI_PIN_CONTROL_CLK_CTRL_MASK                                         (0x3UL)
#define SPI_PIN_CONTROL_CLK_CTRL(N)                                           (((N)<<0)&0x3UL)


//MACROS of register irq
#define SPI_IRQ_RX_THRESHOLD_MASK                                             (0x180UL)
#define SPI_IRQ_RX_THRESHOLD(N)                                               (((N)<<7)&0x180UL)
#define SPI_IRQ_TX_THRESHOLD_MASK                                             (0x60UL)
#define SPI_IRQ_TX_THRESHOLD(N)                                               (((N)<<5)&0x60UL)
#define SPI_MASK_RX_DMA_IRQ                                                   (1<<4)
#define SPI_MASK_RX_TH_IRQ                                                    (1<<3)
#define SPI_MASK_TX_DMA_IRQ                                                   (1<<2)
#define SPI_MASK_TX_TH_IRQ                                                    (1<<1)
#define SPI_MASK_RX_OVF_IRQ                                                   (1<<0)



//ctrl, offset:0x0
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  enable                                  :1; /*[0], RW, 1'b0, Enable the module and activate the chip select selected by CS_sel field.*/
        uint32_t  cs_sel                                  :2; /*[2:1], RW, 2'b0, Selects the active CS.
                                                          0:: CS0
                                                          1:: CS1
                                                          2:: CS2
                                                          3:: CS3
                                                          */
        uint32_t  reserved0                               :1; /*[3], RO, 1'b0, */
        uint32_t  input_mode                              :1; /*[4], RW, 1'b1, When set to 1 the inputs are activated, else only the output is driven and no data are stored in the receive FIFO. */
        uint32_t  clock_polarity                          :1; /*[5], RW, 1'b1, The spi clock polarity 
                                                          when '0' the clock disabled level is low, and the first edge is a rising edge. 
                                                          When '1' the clock disabled level is high, and the first edge is a falling edge.*/
        uint32_t  clock_delay                             :2; /*[7:6], RW, 2'b11, Transfer start to first edge delay value from 0 to 2 is the number of spi clock half period between the CS activation and the first clock edge.*/
        uint32_t  do_delay                                :2; /*[9:8], RW, 2'b11, Transfer start to first data out delay value from 0 to 2 is the number of spi clock half period between the CS activation and the first data out*/
        uint32_t  di_delay                                :2; /*[11:10], RW, 2'b11, Transfer start to first data in sample delay value from 0 to 3 is the number of spi clock half period between the CS activation and the first data in sampled. 
                                                          NOTE: DI_Delay must be less or equal to DO_Delay + CS_Delay + 2. 
                                                          In other words DI_Delay can be 3 only if DO_Delay and CS_Delay are not both equal to 0.*/
        uint32_t  cs_delay                                :2; /*[13:12], RW, 2'b11, Transfer end to chip select deactivation delay value from 0 to 3 is the number of spi clock half period between the end of transfer and CS deactivation*/
        uint32_t  cs_pulse                                :2; /*[15:14], RW, 2'b11, Chip select deactivation to reactivation minimum delay value from 0 to 3 is the number of spi clock half period between the CS deactivation and a new CS activation (CS will activate only if more data are available in the transmit FIFO)*/
        uint32_t  frame_size                              :6; /*[21:16], RW, 6'b111111, Frame Size 
                                                          The frame size is the binary value of this register + 1 valid value are 3 to 31 (frame size 4 to 32bits)*/
        uint32_t  lcd_3_line                              :1; /*[22], RW, 1'b1, 0:: spi lcd 4-lines mode
                                                          1:: spi lcd 3-lines mode*/
        uint32_t  dcx_oen                                 :1; /*[23], RW, 1'b0, 0:: output valid*/
        uint32_t  oe_delay                                :5; /*[28:24], RW, 5'b11111, OE delay 
                                                          When 0: regular mode, SPI_DO pin as output only. 
                                                          Value from 1 to 31 is the number of data out to transfert before the SPI_DO pin switch to input.*/
        uint32_t  ctrl_data_mux_sel                       :1; /*[29], RW, 1'b0, Selects the active CS and Input_reg either from the ctrl or rxtx_buffer register. 
                                                          If SPI FIFO 8b or 32b, when set to "0": CS from CS_sel and INPUT from Input_mode in the register ctrl. 
                                                          Only if SPI FIFO 32b, when set to "1": CS and INPUT from SPI DATA.(Do not work for FIFO8b)
                                                          0:: Ctrl_reg_sel
                                                          1:: Data_reg_sel
                                                          */
        uint32_t  input_sel                               :2; /*[31:30], RW, 2'b00, Selects the input line to be used as SPI data in.(Not used for SPI3) 
                                                          2'b00:: SPI_DI_0  when "00" the SPI_DI_0 is used. 
                                                          2'b01:: SPI_DI_1  When "01" the SPI_DI_1 is used. 
                                                          2'b10:: SPI_DI_2  When "10" the SPI_DI_2 is used. 
                                                          2'b11:: SPI_DI_3  When "10" the SPI_DI_3 is used.*/
    }b;
}spi_ctrl_t;


//status, offset:0x4
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  active_status                           :1; /*[0], RO, 1'b0, 0:: NO_TRANS 
                                                          1:: TRANS when a transfer is in progress.*/
        uint32_t  reserved4                               :2; /*[2:1], RO, 2'b0, */
        uint32_t  cause_rx_ovf_irq                        :1; /*[3], RO, 1'b0, The receive FIFO overflow irq cause. 
                                                          Writing a '1' clear the receive overflow status and cause.*/
        uint32_t  cause_tx_th_irq                         :1; /*[4], RO, 1'b0, The transmit FIFO overflow threshold irq cause.*/
        uint32_t  cause_tx_dma_irq                        :1; /*[5], RO, 1'b0, The transmit Dma Done irq cause. 
                                                          Writing a '1' clear the transmit Dma Done status and cause.*/
        uint32_t  cause_rx_th_irq                         :1; /*[6], RO, 1'b0, The receive FIFO threshold irq cause.*/
        uint32_t  cause_rx_dma_irq                        :1; /*[7], RO, 1'b0, The receive Dma Done irq cause. 
                                                          Writing a '1' clear the receive Dma Done status and cause.*/
        uint32_t  reserved3                               :1; /*[8], RO, 1'b0, */
        uint32_t  tx_ovf                                  :1; /*[9], RO, 1'b0, The transmit FIFO overflow status. 
                                                          Writing a '1' clear the transmit overflow status and cause.*/
        uint32_t  rx_udf                                  :1; /*[10], RO, 1'b0, The receive FIFO underflow status. 
                                                          Writing a '1' clear the receive underflow status and cause.*/
        uint32_t  rx_ovf                                  :1; /*[11], RO, 1'b0, The receive FIFO overflow status. 
                                                          Writing a '1' clear the receive overflow status and cause.*/
        uint32_t  tx_th                                   :1; /*[12], RO, 1'b1, The transmit FIFO threshold status.*/
        uint32_t  tx_dma_done                             :1; /*[13], RO, 1'b0, The transmit Dma Done status. 
                                                          Writing a '1' clear the transmit Dma Done status and cause.*/
        uint32_t  rx_th                                   :1; /*[14], RO, 1'b0, The receive FIFO threshold status.*/
        uint32_t  rx_dma_done                             :1; /*[15], RO, 1'b0, The receive Dma Done status. 
                                                          Writing a '1' clear the receive Dma Done status and cause.*/
        uint32_t  tx_space                                :5; /*[20:16], RO, 5'b00100, Transmit FIFO Space 
                                                          Number of empty spot in the FIFO*/
        uint32_t  reserved2                               :3; /*[23:21], RO, 3'b000, */
        uint32_t  rx_level                                :5; /*[28:24], RO, 5'h00, Receive FIFO level 
                                                          Number of DATA in the FIFO*/
        uint32_t  reserved1                               :1; /*[29], RO, 1'b0, */
        uint32_t  fifo_flush                              :1; /*[30], WO, 1'b0, write 1 to flush fifo */
        uint32_t  reserved0                               :1; /*[31], RO, 1'b0, */
    }b;
}spi_status_t;


//rxtx_buffer, offset:0x8
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  data                                    :29; /*[28:0], RW, 29'h0, Write to the transmit FIFO or read in the receive fifo.*/
        uint32_t  cs                                      :2; /*[30:29], WO, 2'b0, Chip Select on which write the data written in the Fifo.*/
        uint32_t  input_data                              :1; /*[31], WO, 1'h1, Set this bit to one when the data received while sending this peculiar data are expected to be kept in the FIFO, otherwise no data is recorded in the FIFO.*/
    }b;
}spi_rxtx_buffer_t;


//cfg, offset:0xc
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  cs_polarity_0                           :1; /*[0], RW, 1'b1, Chip select polarity
                                                          0:: active_high
                                                               chip select is active high
                                                          1:: active_low
                                                               chip select is active low
                                                          */
        uint32_t  cs_polarity_1                           :1; /*[1], RW, 1'b1, Chip select polarity
                                                          0:: active_high
                                                               chip select is active high
                                                          1:: active_low
                                                               chip select is active low
                                                          */
        uint32_t  cs_polarity_2                           :1; /*[2], RW, 1'b1, Chip select polarity
                                                          0:: active_high
                                                               chip select is active high
                                                          1:: active_low
                                                               chip select is active low
                                                          */
        uint32_t  cs_polarity_3                           :1; /*[3], RW, 1'b1, Chip select polarity
                                                          0:: active_high
                                                               chip select is active high
                                                          1:: active_low
                                                               chip select is active low
                                                          */
        uint32_t  reserved2                               :12; /*[15:4], RO, 12'h0, */
        uint32_t  clock_divider                           :10; /*[25:16], RW, 10'h3ff, Clock Divider 
                                                          The state machine clock is generated by dividing the system clock by the value of this register + 1. 
                                                          So the output clock is divided by (register + 1)*2*/
        uint32_t  reserved1                               :2; /*[27:26], RO, 2'b00, */
        uint32_t  clock_limiter                           :1; /*[28], RW, 1'b1, clock limiter function is disabled, so this bit's value hasn't any effect on spi function.*/
        uint32_t  reserved0                               :3; /*[31:29], RO, 3'b000, */
    }b;
}spi_cfg_t;


//pattern, offset:0x10
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  pattern                                 :8; /*[7:0], RW, 8'b0, MMC Pattern value for RX pattern match mode.*/
        uint32_t  pattern_mode                            :1; /*[8], RW, 1'b0, Enable the pattern mode.
                                                          0:: disabled
                                                               Spi Behaviour.
                                                          1:: enabled
                                                               Pattern matching.
                                                          */
        uint32_t  pattern_selector                        :1; /*[9], RW, 1'b0, Select the RX pattern matching mode when the pattern_mode is enabled( set 1). Used for SD/MMC SPI mode.
                                                          0:: UNTIL
                                                               No datas are written into the RX FIFO UNTIL the received data is equal to the pattern.
                                                          1:: WHILE
                                                               No datas are written into the RX FIFO WHILE the received data is equal to the pattern.
                                                          */
        uint32_t  reserved0                               :22; /*[31:10], RO, 22'h000000, */
    }b;
}spi_pattern_t;


//stream, offset:0x14
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  tx_stream_bit                           :1; /*[0], RW, 1'b0, When TX stream mode is enabled, once the TX fifo is empty, all new bits send have the value of this bit.
                                                          0:: zero
                                                          1:: one*/
        uint32_t  reserved2                               :7; /*[7:1], RO, 7'h00, */
        uint32_t  tx_stream_mode                          :1; /*[8], RW, 1'b0, Enable the TX stream mode. Used for SD/MMC SPI mode. 
                                                          When enabled, this mode provide infinite bit stream for sending, after fifo is empty the extra bits generated all have the same value. The value is in tx_stream_bit.
                                                          0:: disabled
                                                          1:: enabled*/
        uint32_t  reserved1                               :7; /*[15:9], RO, 7'h00, */
        uint32_t  tx_stream_stop_with_rx_dma_done         :1; /*[16], RW, 1'b0, Allow to automatically clear the tx_stream_mode when Rx_Dma_Done is set.
                                                          0:: disabled
                                                          1:: enabled*/
        uint32_t  reserved0                               :15; /*[31:17], RO, 15'h0000, */
    }b;
}spi_stream_t;


//pin_control, offset:0x18
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  clk_ctrl                                :2; /*[1:0], RW, 2'b00, 0:: Spi_Ctrl
                                                               The Spi_Clk pin is set OUTPUT(Basic SPI Behaviour).
                                                          1:: Input_Ctrl
                                                               The Spi_Clk pin is set INPUT (High Impedance).
                                                          2:: Force_0_Ctrl
                                                               The Spi_Clk pin is set OUTPUT and forced to 0.
                                                          3:: Force_1_Ctrl
                                                               The Spi_Clk pin is set OUTPUT and forced to 1.*/
        uint32_t  do_ctrl                                 :2; /*[3:2], RW, 2'b00, 0:: Spi_Ctrl
                                                               The Spi_DO pin is set OUTPUT(Basic SPI Behaviour).
                                                          1:: Input_Ctrl
                                                               The Spi_DO pin is set INPUT (High Impedance).
                                                          2:: Force_0_Ctrl
                                                               The Spi_DO pin is set OUTPUT and forced to 0.
                                                          3:: Force_1_Ctrl
                                                               The Spi_DO pin is set OUTPUT and forced to 1.*/
        uint32_t  cs0_ctrl                                :2; /*[5:4], RW, 2'b0, 0:: Spi_Ctrl
                                                               The Spi_CS0 pin is set OUTPUT(Basic SPI Behaviour).
                                                          1:: Input_Ctrl
                                                               The Spi_CS0 pin is set INPUT (High Impedance).
                                                          2:: Force_0_Ctrl
                                                               The Spi_CS0 pin is set OUTPUT and forced to 0.
                                                          3:: Force_1_Ctrl
                                                              The Spi_CS0 pin is set OUTPUT and forced to 1.*/
        uint32_t  cs1_ctrl                                :2; /*[7:6], RW, 2'b0,  0:: Spi_Ctrl
                                                                 The Spi_CS1 pin is set OUTPUT(Basic SPI Behaviour).
                                                           1:: Input_Ctrl
                                                                 The Spi_CS1 pin is set INPUT (High Impedance).
                                                           2:: Force_0_Ctrl
                                                                 The Spi_CS1 pin is set OUTPUT and forced to 0.
                                                           3:: Force_1_Ctrl
                                                                The Spi_CS1 pin is set OUTPUT and forced to 1.*/
        uint32_t  cs2_ctrl                                :2; /*[9:8], RW, 2'b0,  0:: Spi_Ctrl
                                                                 The Spi_CS2 pin is set OUTPUT(Basic SPI Behaviour).
                                                           1:: Input_Ctrl
                                                                 The Spi_CS2 pin is set INPUT (High Impedance).
                                                           2:: Force_0_Ctrl
                                                                 The Spi_CS2 pin is set OUTPUT and forced to 0.
                                                           3:: Force_1_Ctrl
                                                                The Spi_CS2 pin is set OUTPUT and forced to 1.*/
        uint32_t  cs3_ctrl                                :2; /*[11:10], RW, 2'b0,  0:: Spi_Ctrl
                                                                 The Spi_CS3 pin is set OUTPUT(Basic SPI Behaviour).
                                                           1:: Input_Ctrl
                                                                 The Spi_CS3 pin is set INPUT (High Impedance).
                                                           2:: Force_0_Ctrl
                                                                 The Spi_CS3 pin is set OUTPUT and forced to 0.
                                                           3:: Force_1_Ctrl
                                                                The Spi_CS3 pin is set OUTPUT and forced to 1.*/
        uint32_t  reserved0                               :20; /*[31:12], RO, 20'h000000, */
    }b;
}spi_pin_control_t;


//irq, offset:0x1c
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  mask_rx_ovf_irq                         :1; /*[0], RW, 1'b0, Mask the receive FIFO overflow irq
                                                          */
        uint32_t  mask_tx_th_irq                          :1; /*[1], RW, 1'b0, Mask the transmit FIFO threshold irq*/
        uint32_t  mask_tx_dma_irq                         :1; /*[2], RW, 1'b0, Mask the transmit Dma Done irq*/
        uint32_t  mask_rx_th_irq                          :1; /*[3], RW, 1'b0, Mask the receive FIFO threshold irq*/
        uint32_t  mask_rx_dma_irq                         :1; /*[4], RW, 1'b0, Mask the receive DMA Done irq*/
        uint32_t  tx_threshold                            :2; /*[6:5], RW, 2'b11, Transmit FIFO threshold this threshold is used to generate the irq.
                                                          0:: 1_Empty_Slot
                                                          1:: 2_Empty_Slots
                                                          2:: 3_Empty_Slots
                                                          3:: 4_Empty_Slots*/
        uint32_t  rx_threshold                            :2; /*[8:7], RW, 2'b11, Receive FIFO threshold this threshold is used to generate the irq.
                                                          0:: 1_Valid_Data
                                                          1:: 2_Valid_Data
                                                          2:: 3_Valid_Data
                                                          3:: 4_Valid_Data*/
        uint32_t  reserved0                               :23; /*[31:9], RO, 23'h000000, */
    }b;
}spi_irq_t;

typedef struct
{
    volatile    spi_ctrl_t                              ctrl;
    volatile    spi_status_t                            status;
    volatile    spi_rxtx_buffer_t                       rxtx_buffer;
    volatile    spi_cfg_t                               cfg;
    volatile    spi_pattern_t                           pattern;
    volatile    spi_stream_t                            stream;
    volatile    spi_pin_control_t                       pin_control;
    volatile    spi_irq_t                               irq;
}hwp_spi_t;

#endif
