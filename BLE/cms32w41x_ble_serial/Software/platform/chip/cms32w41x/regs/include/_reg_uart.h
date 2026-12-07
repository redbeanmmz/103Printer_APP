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
 * @file     _reg_uart.h
 *
 * @brief    -
 *
 *****************************************************************************
 */

#ifndef __REG_UART_H__
#define __REG_UART_H__



//MACROS of register ctrl
#define UART_CTRL_RX_BREAK_LENGTH_MASK                                        (0xF0000000UL)
#define UART_CTRL_RX_BREAK_LENGTH(N)                                          (((N)<<28)&0xF0000000UL)
#define UART_CTRL_RX_LOCK_ERR                                                 (1<<25)
#define UART_CTRL_LOOP_BACK_MODE                                              (1<<24)
#define UART_CTRL_AUTO_FLOW_CONTROL                                           (1<<23)
#define UART_CTRL_DMA_MODE                                                    (1<<22)
#define UART_CTRL_IRDA_ENABLE                                                 (1<<21)
#define UART_CTRL_DIVISOR_MODE                                                (1<<20)
#define UART_CTRL_PARITY_SELECT_MASK                                          (0x30UL)
#define UART_CTRL_PARITY_SELECT(N)                                            (((N)<<4)&0x30UL)
#define UART_CTRL_PARITY_ENABLE                                               (1<<3)
#define UART_CTRL_TX_STOP_BITS                                                (1<<2)
#define UART_CTRL_DATA_BITS                                                   (1<<1)
#define UART_CTRL_ENABLE                                                      (1<<0)


//MACROS of register status
#define UART_STATUS_CLK_ENABLED                                               (1<<31)
#define UART_STATUS_DTR                                                       (1<<28)
#define UART_STATUS_CTS                                                       (1<<25)
#define UART_STATUS_DCTS                                                      (1<<24)
#define UART_STATUS_RX_BREAK_INT                                              (1<<20)
#define UART_STATUS_RX_FRAMING_ERR                                            (1<<19)
#define UART_STATUS_RX_PARITY_ERR                                             (1<<18)
#define UART_STATUS_TX_OVERFLOW_ERR                                           (1<<17)
#define UART_STATUS_RX_OVERFLOW_ERR                                           (1<<16)
#define UART_STATUS_RX_ACTIVE                                                 (1<<15)
#define UART_STATUS_TX_ACTIVE                                                 (1<<14)
#define UART_STATUS_TX_FIFO_SPACE_MASK                                        (0x1F00UL)
#define UART_STATUS_TX_FIFO_SPACE(N)                                          (((N)<<8)&0x1F00UL)
#define UART_STATUS_RX_FIFO_LEVEL_MASK                                        (0x7FUL)
#define UART_STATUS_RX_FIFO_LEVEL(N)                                          (((N)<<0)&0x7FUL)


//MACROS of register rxtx_buffer
#define UART_RXTX_BUFFER_DATA_MASK                                            (0xFFUL)
#define UART_RXTX_BUFFER_DATA(N)                                              (((N)<<0)&0xFFUL)


//MACROS of register int_mask
#define UART_INT_MASK_DTR_FALL                                                (1<<9)
#define UART_INT_MASK_DTR_RISE                                                (1<<8)
#define UART_INT_MASK_RX_DMA_TIMEOUT                                          (1<<7)
#define UART_INT_MASK_RX_DMA_DONE                                             (1<<6)
#define UART_INT_MASK_TX_DMA_DONE                                             (1<<5)
#define UART_INT_MASK_RX_LINE_ERR                                             (1<<4)
#define UART_INT_MASK_RX_TIMEOUT                                              (1<<3)
#define UART_INT_MASK_TX_DATA_NEEDED                                          (1<<2)
#define UART_INT_MASK_RX_DATA_AVAILABLE                                       (1<<1)
#define UART_INT_MASK_TX_MODEM_STATUS                                         (1<<0)


//MACROS of register int_cause
#define UART_INT_CAUSE_DTR_FALL_U                                             (1<<25)
#define UART_INT_CAUSE_DTR_RISE_U                                             (1<<24)
#define UART_INT_CAUSE_RX_DMA_TIMEOUT_U                                       (1<<23)
#define UART_INT_CAUSE_RX_DMA_DONE_U                                          (1<<22)
#define UART_INT_CAUSE_TX_DMA_DONE_U                                          (1<<21)
#define UART_INT_CAUSE_RX_LINE_ERR_U                                          (1<<20)
#define UART_INT_CAUSE_RX_TIMEOUT_U                                           (1<<19)
#define UART_INT_CAUSE_TX_DATA_NEEDED_U                                       (1<<18)
#define UART_INT_CAUSE_RX_DATA_AVAILABLE_U                                    (1<<17)
#define UART_INT_CAUSE_TX_MODEM_STATUS_U                                      (1<<16)
#define UART_INT_CAUSE_DTR_FALL                                               (1<<9)
#define UART_INT_CAUSE_DTR_RISE                                               (1<<8)
#define UART_INT_CAUSE_RX_DMA_TIMEOUT                                         (1<<7)
#define UART_INT_CAUSE_RX_DMA_DONE                                            (1<<6)
#define UART_INT_CAUSE_TX_DMA_DONE                                            (1<<5)
#define UART_INT_CAUSE_RX_LINE_ERR                                            (1<<4)
#define UART_INT_CAUSE_RX_TIMEOUT                                             (1<<3)
#define UART_INT_CAUSE_TX_DATA_NEEDED                                         (1<<2)
#define UART_INT_CAUSE_RX_DATA_AVAILABLE                                      (1<<1)
#define UART_INT_CAUSE_TX_MODEM_STATUS                                        (1<<0)


//MACROS of register triggers
#define UART_TRIGGERS_AFC_LEVEL_MASK                                          (0x3F0000UL)
#define UART_TRIGGERS_AFC_LEVEL(N)                                            (((N)<<16)&0x3F0000UL)
#define UART_TRIGGERS_TX_TRIGGER_MASK                                         (0xF00UL)
#define UART_TRIGGERS_TX_TRIGGER(N)                                           (((N)<<8)&0xF00UL)
#define UART_TRIGGERS_RX_TRIGGER_MASK                                         (0x3FUL)
#define UART_TRIGGERS_RX_TRIGGER(N)                                           (((N)<<0)&0x3FUL)


//MACROS of register cmd_set
#define UART_CMD_SET_TX_FIFO_RESET                                            (1<<7)
#define UART_CMD_SET_RX_FIFO_RESET                                            (1<<6)
#define UART_CMD_SET_RX_RTS                                                   (1<<5)
#define UART_CMD_SET_TX_FINISH_N_WAIT                                         (1<<4)
#define UART_CMD_SET_TX_BREAK_CONTROL                                         (1<<3)
#define UART_CMD_SET_DSR                                                      (1<<2)
#define UART_CMD_SET_DCD                                                      (1<<1)
#define UART_CMD_SET_RI                                                       (1<<0)


//MACROS of register cmd_clr
#define UART_CMD_CLR_RX_CPU_RTS                                               (1<<5)
#define UART_CMD_CLR_TX_FINISH_N_WAIT                                         (1<<4)
#define UART_CMD_CLR_TX_BREAK_CONTROL                                         (1<<3)
#define UART_CMD_CLR_DSR                                                      (1<<2)
#define UART_CMD_CLR_DCR                                                      (1<<1)
#define UART_CMD_CLR_RI                                                       (1<<0)


//MACROS of register auto_baud
#define UART_AUTO_BAUD_VERIFY_CHAR1_MASK                                      (0xFF0000UL)
#define UART_AUTO_BAUD_VERIFY_CHAR1(N)                                        (((N)<<16)&0xFF0000UL)
#define UART_AUTO_BAUD_VERIFY_CHAR0_MASK                                      (0xFF00UL)
#define UART_AUTO_BAUD_VERIFY_CHAR0(N)                                        (((N)<<8)&0xFF00UL)
#define UART_AUTO_BAUD_VERIFY_2BYTE                                           (1<<2)
#define UART_AUTO_BAUD_AUTO_TRACKING                                          (1<<1)
#define UART_AUTO_BAUD_AUTO_ENABLE                                            (1<<0)



//ctrl, offset:0x0
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  enable                                  :1; /*[0], RW, 1'b0, Allows to turn off the UART:
                                                          0:: Disable
                                                          1::Enable*/
        uint32_t  data_bits                               :1; /*[1], RW, 1'b0, Number of data bits per character (least significant bit first):
                                                          0::7_bits
                                                          1::8_bits*/
        uint32_t  tx_stop_bits                            :1; /*[2], RW, 1'b0, Stop bits controls the number of stop bits transmitted. Can receive with one stop bit (more inaccuracy can be compensated with two stop bits when divisor mode is set to 0).
                                                          0::1_bit :one stop bit is transmitted in the serial data.
                                                          1:: 2_bits:two stop bits are generated and transmitted in the serial data out.*/
        uint32_t  parity_enable                           :1; /*[3], RW, 1'b0, Parity is enabled when this bit is set.
                                                          0::NO
                                                          1:: YES
                                                          */
        uint32_t  parity_select                           :2; /*[5:4], RW, 2'b0, Controls the parity format when parity is enabled:
                                                          0::odd: an odd number of received 1 bits is checked, or transmitted (the parity bit is included).
                                                          1::even: an even number of received 1 bits is checked or transmitted (the parity bit is included).
                                                          2::space: space a space is generated and received as parity bit.
                                                          3::mark: a mark is generated and received as parity bit.*/
        uint32_t  reserved1                               :14; /*[19:6], RO, 14'h0000, */
        uint32_t  divisor_mode                            :1; /*[20], RW, 1'b0, Selects the divisor value used to generate the baud rate frequency (BCLK) from the SCLK (see UART Operation for details). If IrDA is enable, this bit is ignored and the divisor used will be 16.
                                                          0 = (BCLK = SCLK / 4)
                                                          1 = (BCLK = SCLK / 16)
                                                          0:div_4
                                                          1:div_16*/
        uint32_t  irda_enable                             :1; /*[21], RW, 1'b0, When set, the UART is in IrDA mode and the baud rate divisor used is 16 (see UART Operation for details).*/
        uint32_t  dma_mode                                :1; /*[22], RW, 1'b0, Enables the DMA signaling for the Uart_Dma_Tx_Req_H and Uart_Dma_Rx_Req_H to the IFC.
                                                          0:: DISABLE
                                                          1::ENABLE
                                                          */
        uint32_t  auto_flow_control                       :1; /*[23], RW, 1'b0, Enables the auto flow control. Uart_RTS is controlled by the Rx RTS bit and the UART Auto Control Flow System. If Uart_CTS become inactive high, the Tx data flow is stopped.
                                                          1::ENABLE
                                                          0:: DISABLE
                                                          */
        uint32_t  loop_back_mode                          :1; /*[24], RW, 1'b0, When set, data on the Uart_Tx line is held high, while the serial output is looped back to the serial input line, internally. In this mode all the interrupts are fully functional. This feature is used for diagnostic purposes. Also, in loop back mode, the modem control input Uart_CTS is disconnected and the modem control output Uart_RTS are looped back to the inputs, internally. In IrDA mode, Uart_Tx signal is inverted (see IrDA SIR Mode Support).*/
        uint32_t  rx_lock_err                             :1; /*[25], RW, 1'b0, Allow to stop the data receiving when an error is detected (framing, parity or break). The data in the fifo are kept.*/
        uint32_t  reserved0                               :2; /*[27:26], RO, 2'b00, */
        uint32_t  rx_break_length                         :4; /*[31:28], RW, 4'b1111, ????????*/
    }b;
}uart_ctrl_t;


//status, offset:0x4
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  rx_fifo_level                           :7; /*[6:0], RO, 7'b0, Those bits indicate the number of data available in the Rx Fifo. Those data can be read.*/
        uint32_t  reserved4                               :1; /*[7], RO, 1'b0, */
        uint32_t  tx_fifo_space                           :5; /*[12:8], RO, 5'b0, Those bits indicate the number of space available in the Tx Fifo.*/
        uint32_t  reserved3                               :1; /*[13], RO, 1'b0, */
        uint32_t  tx_active                               :1; /*[14], RO, 1'b0, This bit indicates that the UART is sending data. If no data is in the fifo, the UART is currently sending the last one through the serial interface.*/
        uint32_t  rx_active                               :1; /*[15], RO, 1'b0, This bit indicates that the UART is receiving a byte.*/
        uint32_t  rx_overflow_err                         :1; /*[16], RO, 1'b0, This bit indicates that the receiver received a new character when the fifo was already full. The new character is discarded. This bit is cleared when the UART_STATUS register is written with any value.*/
        uint32_t  tx_overflow_err                         :1; /*[17], RO, 1'b0, This bit indicates that the user tried to write a character when fifo was already full. The written data will not be kept. This bit is cleared when the UART_STATUS register is written with any value.*/
        uint32_t  rx_parity_err                           :1; /*[18], RO, 1'b0, This bit is set if the parity is enabled and a parity error occurred in the received data. This bit is cleared when the UART_STATUS register is written with any value.*/
        uint32_t  rx_framing_err                          :1; /*[19], RO, 1'b0, This bit is set whenever there is a framing error occured. A framing error occurs when the receiver does not detect a valid STOP bit in the received data. This bit is cleared when the UART_STATUS register is written with any value.*/
        uint32_t  rx_break_int                            :1; /*[20], RO, 1'b0, This bit is set whenever the serial input is held in a logic 0 state for longer than the length of x bits, where x is the value programmed Rx Break Length. A null word will be written in the Rx Fifo. This bit is cleared when the UART_STATUS register is written with any value.*/
        uint32_t  reserved2                               :3; /*[23:21], RO, 3'b0, */
        uint32_t  dcts                                    :1; /*[24], RO, 1'b0, This bit is set when the Uart_CTS line changed since the last time this register has been written. This bit is cleared when the UART_STATUS register is written with any value.*/
        uint32_t  cts                                     :1; /*[25], RO, 1'b1, current value of the Uart_CTS line. 
                                                          1::Tx_allow_n:Tx not allowed. 
                                                          0::Tx_alllow:Tx allowed.*/
        uint32_t  reserved1                               :2; /*[27:26], RO, 2'b00, */
        uint32_t  dtr                                     :1; /*[28], RO, 1'b0, Current value of the DTR line.*/
        uint32_t  reserved0                               :2; /*[30:29], RO, 2'b00, */
        uint32_t  clk_enabled                             :1; /*[31], RO, 1'b0, This bit is set when Uart Clk has been enabled and received by UART after Need Uart Clock becomes active. It serves to avoid enabling RTS too early.*/
    }b;
}uart_status_t;


//rxtx_buffer, offset:0x8
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  data                                    :8; /*[7:0], RW, 8'b0, The UART_TRANSMIT_HOLDING register is a write-only register that contains data to be transmitted on the serial output port. 16 characters of data may be written to the UART_TRANSMIT_HOLDING register before the FIFO is full. Any attempt to write data when the FIFO is full results in the write data being lost.*/
        uint32_t  reserved0                               :24; /*[31:8], RO, 24'b0, */
    }b;
}uart_rxtx_buffer_t;


//int_mask, offset:0xc
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  tx_modem_status                         :1; /*[0], RW, 1'b0, Clear to send signal change detected.*/
        uint32_t  rx_data_available                       :1; /*[1], RW, 1'b0, Rx Fifo at or upper threshold level (current level >= Rx Fifo trigger level).*/
        uint32_t  tx_data_needed                          :1; /*[2], RW, 1'b0, Tx Fifo at or below threshold level (current level <= Tx Fifo trigger level).*/
        uint32_t  rx_timeout                              :1; /*[3], RW, 1'b0, No characters in or out of the Rx Fifo during the last 4 character times and there is at least 1 character in it during this time.*/
        uint32_t  rx_line_err                             :1; /*[4], RW, 1'b0, Tx Overflow, Rx Overflow, Parity Error, Framing Error or Break Interrupt.*/
        uint32_t  tx_dma_done                             :1; /*[5], RW, 1'b0, Pulse detected on Uart_Dma_Tx_Done_H signal.*/
        uint32_t  rx_dma_done                             :1; /*[6], RW, 1'b0, Pulse detected on Uart_Dma_Rx_Done_H signal*/
        uint32_t  rx_dma_timeout                          :1; /*[7], RW, 1'b0, In DMA mode, there is at least 1 character that has been read in or out the Rx Fifo. Then before received Rx DMA Done, No characters in or out of the Rx Fifo during the last 4 character times.*/
        uint32_t  dtr_rise                                :1; /*[8], RW, 1'b0, Rising edge detected on the UART_DTR signal.*/
        uint32_t  dtr_fall                                :1; /*[9], RW, 1'b0, Falling edge detected on the UART_DTR signal.*/
        uint32_t  reserved0                               :22; /*[31:10], RO, 22'h000000, */
    }b;
}uart_int_mask_t;


//int_cause, offset:0x10
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  tx_modem_status                         :1; /*[0], RO, 1'b0, Clear to send signal detected. Reset control: This bit is cleared when the UART_STATUS register is written with any value.*/
        uint32_t  rx_data_available                       :1; /*[1], RO, 1'b0, Rx Fifo at or upper threshold level (current level >= Rx Fifo trigger level). Reset control: Reading the UART_RECEIVE_BUFFER until the Fifo drops below the trigger level.*/
        uint32_t  tx_data_needed                          :1; /*[2], RO, 1'b0, Tx Fifo at or below threshold level (current level <= Tx Fifo trigger level). Reset control: Writing into UART_TRANSMIT_HOLDING register above threshold level.*/
        uint32_t  rx_timeout                              :1; /*[3], RO, 1'b0, No characters in or out of the Rx Fifo during the last 4 character times and there is at least 1 character in it during this time. Reset control: Reading from the UART_RECEIVE_BUFFER register.*/
        uint32_t  rx_line_err                             :1; /*[4], RO, 1'b0, Tx Overflow, Rx Overflow, Parity Error, Framing Error or Break Interrupt. Reset control: This bit is cleared when the UART_STATUS register is written with any value.*/
        uint32_t  tx_dma_done                             :1; /*[5], RO, 1'b0, This interrupt is generated when a pulse is detected on the Uart_Dma_Tx_Done_H signal. Reset control: Write one in this register.*/
        uint32_t  rx_dma_done                             :1; /*[6], RO, 1'b0, This interrupt is generated when a pulse is detected on the Uart_Dma_Rx_Done_H signal. Reset control: Write one in this register.*/
        uint32_t  rx_dma_timeout                          :1; /*[7], RO, 1'b0, In DMA mode, there is at least 1 character that has been read in or out the Rx Fifo. Then before received Rx DMA Done, No characters in or out of the Rx Fifo during the last 4 character times.*/
        uint32_t  dtr_rise                                :1; /*[8], RO, 1'b0, This interrupt is generated when a rising edge is detected on the UART_DTR signal. Reset control: Write one in this register.*/
        uint32_t  dtr_fall                                :1; /*[9], RO, 1'b0, This interrupt is generated when a falling edge is detected on the UART_DTR signal. Reset control: Write one in this register.*/
        uint32_t  reserved1                               :6; /*[15:10], RO, 6'h00, */
        uint32_t  tx_modem_status_u                       :1; /*[16], RO, 1'b0, Same as previous, not masked.*/
        uint32_t  rx_data_available_u                     :1; /*[17], RO, 1'b0, Same as previous, not masked.*/
        uint32_t  tx_data_needed_u                        :1; /*[18], RO, 1'b0, Same as previous, not masked.*/
        uint32_t  rx_timeout_u                            :1; /*[19], RO, 1'b0, Same as previous, not masked.*/
        uint32_t  rx_line_err_u                           :1; /*[20], RO, 1'b0, Same as previous, not masked.*/
        uint32_t  tx_dma_done_u                           :1; /*[21], RO, 1'b0, Same as previous, not masked.*/
        uint32_t  rx_dma_done_u                           :1; /*[22], RO, 1'b0, Same as previous, not masked.*/
        uint32_t  rx_dma_timeout_u                        :1; /*[23], RO, 1'b0, Same as previous, not masked.*/
        uint32_t  dtr_rise_u                              :1; /*[24], RO, 1'b0, Same as previous, not masked.*/
        uint32_t  dtr_fall_u                              :1; /*[25], RO, 1'b0, Same as previous, not masked.*/
        uint32_t  reserved0                               :6; /*[31:26], RO, 6'h00, */
    }b;
}uart_int_cause_t;


//triggers, offset:0x14
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  rx_trigger                              :6; /*[5:0], RW, 6'b000000, Defines the empty threshold level at which the Data Available Interrupt will be generated. 
                                                          The Data Available interrupt is generated when quantity of data in Rx Fifo > Rx Trigger.*/
        uint32_t  reserved2                               :2; /*[7:6], RO, 2'b00, */
        uint32_t  tx_trigger                              :4; /*[11:8], RW, 4'b0000, Defines the empty threshold level at which the Data Needed Interrupt will be generated.
                                                          The Data Needed Interrupt is generated when quantity of data in Tx Fifo <= Tx Trigger.*/
        uint32_t  reserved1                               :4; /*[15:12], RO, 4'h0, */
        uint32_t  afc_level                               :6; /*[21:16], RW, 6'b000000, Controls the Rx Fifo level at which the Uart_RTS Auto Flow Control will be set inactive high (see UART Operation for more details on AFC).
                                                          The Uart_RTS Auto Flow Control will be set inactive high when quantity of data in Rx Fifo > AFC Level.*/
        uint32_t  reserved0                               :10; /*[31:22], RO, 10'h000, */
    }b;
}uart_triggers_t;


//cmd_set, offset:0x18
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  ri                                      :1; /*[0], W1S, 1'b0, refer to bit [5]*/
        uint32_t  dcd                                     :1; /*[1], W1S, 1'b0, refer to bit [5]*/
        uint32_t  dsr                                     :1; /*[2], W1S, 1'b0, refer to bit [5]*/
        uint32_t  tx_break_control                        :1; /*[3], W1S, 1'b0, refer to bit [5]*/
        uint32_t  tx_finish_n_wait                        :1; /*[4], W1S, 1'b0, refer to bit [5]*/
        uint32_t  rx_rts                                  :1; /*[5], W1S, 1'b0, this bit is set to 1 when writing 1, cleared to 0 when corresponding filed is cleared in UART_CMD_CLR*/
        uint32_t  rx_fifo_reset                           :1; /*[6], WO, 1'b0, Writing a 1 to this bit resets and flushes the Receive Fifo. This bit does not need to be cleared.*/
        uint32_t  tx_fifo_reset                           :1; /*[7], WO, 1'b0, Writing a 1 to this bit resets and flushes the Transmit Fifo. This bit does not need to be cleared.*/
        uint32_t  reserved0                               :24; /*[31:8], RO, 24'h000000, */
    }b;
}uart_cmd_set_t;


//cmd_clr, offset:0x1c
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  ri                                      :1; /*[0], W1C, 1'b0, refer to bit [5]*/
        uint32_t  dcr                                     :1; /*[1], W1C, 1'b0, refer to bit [5]*/
        uint32_t  dsr                                     :1; /*[2], W1C, 1'b0, refer to bit [5]*/
        uint32_t  tx_break_control                        :1; /*[3], W1C, 1'b0, refer to bit [5]*/
        uint32_t  tx_finish_n_wait                        :1; /*[4], W1C, 1'b0, refer to bit [5]*/
        uint32_t  rx_cpu_rts                              :1; /*[5], W1C, 1'b0, this bit is cleared to 0 when writing 1, set to 1 when corresponding filed is set in UART_CMD_SET*/
        uint32_t  reserved0                               :26; /*[31:6], RO, 26'h000000, */
    }b;
}uart_cmd_clr_t;


//auto_baud, offset:0x20
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  auto_enable                             :1; /*[0], RW, 1'h0, */
        uint32_t  auto_tracking                           :1; /*[1], RW, 1'h0, */
        uint32_t  verify_2byte                            :1; /*[2], RW, 1'h0, */
        uint32_t  reserved1                               :5; /*[7:3], RO, 5'h00, */
        uint32_t  verify_char0                            :8; /*[15:8], RW, 8'h41, */
        uint32_t  verify_char1                            :8; /*[23:16], RW, 8'h54, */
        uint32_t  reserved0                               :8; /*[31:24], RO, 8'h00, */
    }b;
}uart_auto_baud_t;

typedef struct
{
    volatile    uart_ctrl_t                             ctrl;
    volatile    uart_status_t                           status;
    volatile    uart_rxtx_buffer_t                      rxtx_buffer;
    volatile    uart_int_mask_t                         int_mask;
    volatile    uart_int_cause_t                        int_cause;
    volatile    uart_triggers_t                         triggers;
    volatile    uart_cmd_set_t                          cmd_set;
    volatile    uart_cmd_clr_t                          cmd_clr;
    volatile    uart_auto_baud_t                        auto_baud;
}hwp_uart_t;

#endif
