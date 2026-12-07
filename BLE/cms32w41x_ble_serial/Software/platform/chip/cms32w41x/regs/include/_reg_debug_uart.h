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
 * @file     _reg_debug_uart.h
 *
 * @brief    -
 *
 *****************************************************************************
 */

#ifndef __REG_DEBUG_UART_H__
#define __REG_DEBUG_UART_H__



//MACROS of register ctrl
#define DEBUG_UART_CTRL_RX_BREAK_LENGTH_MASK                                  (0xF0000000UL)
#define DEBUG_UART_CTRL_RX_BREAK_LENGTH(N)                                    (((N)<<28)&0xF0000000UL)
#define DEBUG_UART_CTRL_HST_TXD_OEN                                           (1<<26)
#define DEBUG_UART_CTRL_RX_LOCK_ERR                                           (1<<25)
#define DEBUG_UART_CTRL_LOOP_BACK_MODE                                        (1<<24)
#define DEBUG_UART_CTRL_AUTO_FLOW_CONTROL                                     (1<<23)
#define DEBUG_UART_CTRL_RX_RTS                                                (1<<22)
#define DEBUG_UART_CTRL_IRDA_ENABLE                                           (1<<21)
#define DEBUG_UART_CTRL_DIVISOR_MODE                                          (1<<20)
#define DEBUG_UART_CTRL_TX_FINISH_N_WAIT                                      (1<<19)
#define DEBUG_UART_CTRL_SEND_XON                                              (1<<17)
#define DEBUG_UART_CTRL_BACKSLASH_EN                                          (1<<16)
#define DEBUG_UART_SWTX_FLOW_CTRL_MASK                                        (0xC000UL)
#define DEBUG_UART_SWTX_FLOW_CTRL(N)                                          (((N)<<14)&0xC000UL)
#define DEBUG_UART_SWRX_FLOW_CTRL_MASK                                        (0x3000UL)
#define DEBUG_UART_SWRX_FLOW_CTRL(N)                                          (((N)<<12)&0x3000UL)
#define DEBUG_UART_CTRL_DMA_MODE                                              (1<<9)
#define DEBUG_UART_CTRL_TX_FIFO_RESET                                         (1<<8)
#define DEBUG_UART_CTRL_RX_FIFO_RESET                                         (1<<7)
#define DEBUG_UART_CTRL_TX_BREAK_CONTROL                                      (1<<6)
#define DEBUG_UART_CTRL_PARITY_SELECT_MASK                                    (0x30UL)
#define DEBUG_UART_CTRL_PARITY_SELECT(N)                                      (((N)<<4)&0x30UL)
#define DEBUG_UART_CTRL_PARITY_ENABLE                                         (1<<3)
#define DEBUG_UART_CTRL_TX_STOP_BITS                                          (1<<2)
#define DEBUG_UART_CTRL_DATA_BITS                                             (1<<1)
#define DEBUG_UART_CTRL_ENABLE                                                (1<<0)


//MACROS of register status
#define DEBUG_UART_STATUS_CLK_ENABLED                                         (1<<31)
#define DEBUG_UART_STATUS_ENABLE_N_FINISHED                                   (1<<30)
#define DEBUG_UART_STATUS_RX_FIFO_RSTED_L                                     (1<<29)
#define DEBUG_UART_STATUS_TX_FIFO_RSTED_L                                     (1<<28)
#define DEBUG_UART_STATUS_TX_CTS                                              (1<<25)
#define DEBUG_UART_STATUS_TX_DCTS                                             (1<<24)
#define DEBUG_UART_STATUS_RX_BREAK_INT                                        (1<<20)
#define DEBUG_UART_STATUS_RX_FRAMING_ERR                                      (1<<19)
#define DEBUG_UART_STATUS_RX_PARITY_ERR                                       (1<<18)
#define DEBUG_UART_STATUS_TX_OVERFLOW_ERR                                     (1<<17)
#define DEBUG_UART_STATUS_RX_OVERFLOW_ERR                                     (1<<16)
#define DEBUG_UART_STATUS_RX_ACTIVE                                           (1<<14)
#define DEBUG_UART_STATUS_TX_ACTIVE                                           (1<<13)
#define DEBUG_UART_STATUS_TX_FIFO_LEVEL_MASK                                  (0x1F00UL)
#define DEBUG_UART_STATUS_TX_FIFO_LEVEL(N)                                    (((N)<<8)&0x1F00UL)
#define DEBUG_UART_STATUS_RX_FIFO_LEVEL_MASK                                  (0x1FUL)
#define DEBUG_UART_STATUS_RX_FIFO_LEVEL(N)                                    (((N)<<0)&0x1FUL)


//MACROS of register rxtx_buffer
#define DEBUG_UART_RXTX_BUFFER_DATA_BUFFER_MASK                               (0xFFUL)
#define DEBUG_UART_RXTX_BUFFER_DATA_BUFFER(N)                                 (((N)<<0)&0xFFUL)


//MACROS of register int_mask
#define DEBUG_UART_INT_MASK_XOFF_DETECTED                                     (1<<8)
#define DEBUG_UART_INT_MASK_RX_DMA_TIMEOUT                                    (1<<7)
#define DEBUG_UART_INT_MASK_RX_DMA_DONE                                       (1<<6)
#define DEBUG_UART_INT_MASK_TX_DMA_DONE                                       (1<<5)
#define DEBUG_UART_INT_MASK_RX_LINE_ERR                                       (1<<4)
#define DEBUG_UART_INT_MASK_RX_TIMEOUT                                        (1<<3)
#define DEBUG_UART_INT_MASK_TX_DATA_NEEDED                                    (1<<2)
#define DEBUG_UART_INT_MASK_RX_DATA_AVAILABLE                                 (1<<1)
#define DEBUG_UART_INT_MASK_TX_MODEM_STATUS                                   (1<<0)


//MACROS of register int_cause
#define DEBUG_UART_INT_CAUSE_XOFF_DETECTED_U                                  (1<<24)
#define DEBUG_UART_INT_CAUSE_RX_DMA_TIMEOUT_U                                 (1<<23)
#define DEBUG_UART_INT_CAUSE_RX_DMA_DONE_U                                    (1<<22)
#define DEBUG_UART_INT_CAUSE_TX_DMA_DONE_U                                    (1<<21)
#define DEBUG_UART_INT_CAUSE_RX_LINE_ERR_U                                    (1<<20)
#define DEBUG_UART_INT_CAUSE_RX_TIMEOUT_U                                     (1<<19)
#define DEBUG_UART_INT_CAUSE_TX_DATA_NEEDED_U                                 (1<<18)
#define DEBUG_UART_INT_CAUSE_RX_DATA_AVAILABLE_U                              (1<<17)
#define DEBUG_UART_INT_CAUSE_TX_MODEM_STATUS_U                                (1<<16)
#define DEBUG_UART_INT_CAUSE_XOFF_DETECTED                                    (1<<8)
#define DEBUG_UART_INT_CAUSE_RX_DMA_TIMEOUT                                   (1<<7)
#define DEBUG_UART_INT_CAUSE_RX_DMA_DONE                                      (1<<6)
#define DEBUG_UART_INT_CAUSE_TX_DMA_DONE                                      (1<<5)
#define DEBUG_UART_INT_CAUSE_RX_LINE_ERR                                      (1<<4)
#define DEBUG_UART_INT_CAUSE_RX_TIMEOUT                                       (1<<3)
#define DEBUG_UART_INT_CAUSE_TX_DATA_NEEDED                                   (1<<2)
#define DEBUG_UART_INT_CAUSE_RX_DATA_AVAILABLE                                (1<<1)
#define DEBUG_UART_INT_CAUSE_TX_MODEM_STATUS                                  (1<<0)


//MACROS of register triggers
#define DEBUG_UART_TRIGGERS_AFC_LEVEL_MASK                                    (0xF00UL)
#define DEBUG_UART_TRIGGERS_AFC_LEVEL(N)                                      (((N)<<8)&0xF00UL)
#define DEBUG_UART_TRIGGERS_TX_TRIGGER_MASK                                   (0xF0UL)
#define DEBUG_UART_TRIGGERS_TX_TRIGGER(N)                                     (((N)<<4)&0xF0UL)
#define DEBUG_UART_TRIGGERS_RX_TRIGGER_MASK                                   (0xFUL)
#define DEBUG_UART_TRIGGERS_RX_TRIGGER(N)                                     (((N)<<0)&0xFUL)


//MACROS of register xchar
#define DEBUG_UART_XCHAR_XOFF2_MASK                                           (0xFF000000UL)
#define DEBUG_UART_XCHAR_XOFF2(N)                                             (((N)<<24)&0xFF000000UL)
#define DEBUG_UART_XCHAR_XON2_MASK                                            (0xFF0000UL)
#define DEBUG_UART_XCHAR_XON2(N)                                              (((N)<<16)&0xFF0000UL)
#define DEBUG_UART_XCHAR_XOFF1_MASK                                           (0xFF00UL)
#define DEBUG_UART_XCHAR_XOFF1(N)                                             (((N)<<8)&0xFF00UL)
#define DEBUG_UART_XCHAR_XON1_MASK                                            (0xFFUL)
#define DEBUG_UART_XCHAR_XON1(N)                                              (((N)<<0)&0xFFUL)



//ctrl, offset:0x0
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  enable                                  :1; /*[0], RW, 1'h0, Allows to turn off the UART
                                                          0:: Disable
                                                          1:: Enable
                                                          
                                                          */
        uint32_t  data_bits                               :1; /*[1], RW, 1'h0, Number of data bits per character (least significant bit first),This bit will be masked to '1' if debug host is enabled.
                                                          0::7_bits
                                                          1:: 8_bits 
                                                          
                                                          
                                                          */
        uint32_t  tx_stop_bits                            :1; /*[2], RW, 1'h0, Stop bits controls the number of stop bits transmitted. Can receive with one stop bit (more inaccuracy can be compensated with two stop bits when divisor mode is set to 0).
                                                          0 = one stop bit is transmitted in the serial data.
                                                          1 = two stop bits are generated and transmitted in the serial data out. 
                                                          This bit will be masked to '0' if debug host is enabled.
                                                          0::1_BIT
                                                          1:: 2_BITS
                                                          */
        uint32_t  parity_enable                           :1; /*[3], RW, 1'h0, Parity is enabled when this bit is set. 
                                                          This bit will be masked to '0' if debug host is enabled.
                                                          0::NO
                                                          1::YES
                                                          */
        uint32_t  parity_select                           :2; /*[5:4], RW, 2'h0, Controls the parity format when parity is enabled,These bit will be ignored if debug host is enabled.
                                                          0::odd: odd an odd number of received 1 bits is checked, or transmitted (the parity bit is included).
                                                          1::even: even an even number of received 1 bits is checked or transmitted (the parity bit is included).
                                                          2::space:a space is generated and received as parity bit.
                                                          3::mark:a mark is generated and received as parity bit. 
                                                          
                                                          
                                                          */
        uint32_t  tx_break_control                        :1; /*[6], RW, 1'h0, Sends a break signal by holding the Uart_Tx line low until this bit is cleared.
                                                          This bit will be masked to '0' if debug host is enabled.
                                                          0::OFF
                                                          1::ON
                                                          */
        uint32_t  rx_fifo_reset                           :1; /*[7], WO, 1'h0, Writing a 1 to this bit resets and flushes the Receive Fifo. This bit does not need to be cleared.*/
        uint32_t  tx_fifo_reset                           :1; /*[8], WO, 1'h0, Writing a 1 to this bit resets and flushes the Transmit Fifo. This bit does not need to be cleared.*/
        uint32_t  dma_mode                                :1; /*[9], RW, 1'h0, Enables the DMA signaling for the Uart_Dma_Tx_Req_H and Uart_Dma_Rx_Req_H to the IFC.
                                                          0::DISABLE
                                                          1::ENABLE
                                                          */
        uint32_t  reserved2                               :2; /*[11:10], RO, 2'h0, */
        uint32_t  swrx_flow_ctrl                          :2; /*[13:12], RW, 2'h1, When this field is "00" and SWTX_flow_Ctrl is also "00", hardwre flow ctrl is used. Otherwise, software flow control is used: 
                                                          0::no_flow_ctrl: no transmit flow control. 
                                                          1::mode1:transmit XON1/XOFF1 as flow control bytes
                                                          2::mode2:transmit XON2/XOFF2 as flow control bytes
                                                          3::mode3:transmit XON1 and XON2/XOFF1 and XOFF2 as flow control bytes*/
        uint32_t  swtx_flow_ctrl                          :2; /*[15:14], RW, 2'h1, When this field is "00" and SWRX_flow_Ctrl is also "00", hardwre flow ctrl is used. Otherwise, software flow control is used: 
                                                          00 = no receive flow control
                                                          01 = receive XON1/XOFF1 as flow control bytes
                                                          10 = receive XON2/XOFF2 as flow control bytes
                                                          11 = receive XON1 and XON2/XOFF1 and XOFF2 as flow control bytes
                                                          
                                                          Note: If single XON/XOFF character is used for flow contol, the received XON/XOFF character will not be put into Rx FIFO. This is also the case if XON is received when XOFF is expected. 
                                                          If double XON/XOFF characters are expected, the XON1/XOFF1 must followed sequently by XON2/XOFF2 to be considered as patterns, which will not be put into Rx FIFO. Otherwise they will be considered as data. This is also the case if XOFF1 is followed by character other than XOFF2. */
        uint32_t  backslash_en                            :1; /*[16], RW, 1'h1, When soft flow control characters or backslash are encountered in the data file, they will be inverted and a backslash will be added before them. for example, if tx data is XON(0x11) with BackSlash_En = '1', then uart will send 5Ch(Backslash) + EEh (~XON).*/
        uint32_t  send_xon                                :1; /*[17], WO, 1'h0, Write in this bit will send an XON. This command should be used only for debug. It can be used in case when UART has not received any byte for long time after previous XON is sent. This bit does not need to be cleared. 
                                                          */
        uint32_t  reserved1                               :1; /*[18], RO, 1'b0, */
        uint32_t  tx_finish_n_wait                        :1; /*[19], RW, 1'h0, When this bit is set the Tx engine terminates to send the current byte and then it stops to send data.*/
        uint32_t  divisor_mode                            :1; /*[20], RW, 1'h0, Selects the divisor value used to generate the baud rate frequency (BCLK) from the SCLK (see UART Operation for details). If IrDA is enable, this bit is ignored and the divisor used will be 16.
                                                          0 = (BCLK = SCLK / 4)
                                                          1 = (BCLK = SCLK / 16) 
                                                          This bit will be masked to '0' if debug host is enabled.
                                                          1::div_16
                                                          0::div_4*/
        uint32_t  irda_enable                             :1; /*[21], RW, 1'h0, When set, the UART is in IrDA mode and the baud rate divisor used is 16 (see UART Operation for details). 
                                                          This bit will be masked to '0' if debug host is enabled.*/
        uint32_t  rx_rts                                  :1; /*[22], RW, 1'h1, Controls the Uart_RTS output (not directly in auto flow control mode).
                                                          0 = the Uart_RTS will be inactive high
                                                          1 = the Uart_RTS will be active low 
                                                          This bit will be masked to '1' if debug host is enabled.
                                                          0:: INACTIVE
                                                          1:: ACTIVE
                                                          */
        uint32_t  auto_flow_control                       :1; /*[23], RW, 1'h0, Enables the auto flow control. 
                                                          In case HW flow control (both swTx_Flow_ctrl=0 and swRx_Flow_Ctrl=0), If Auto_Flow_Control is enabled, Uart_RTS is controlled by the Rx RTS bit in CMD_Set register and the UART Auto Control Flow System(flow controlled by Rx Fifo Level and AFC_Level in Triggers register). Tx data flow is stopped If Uart_CTS become inactive high.
                                                          If Auto_Flow_Control is disabled, Uart_RTS is controlled only by the Rx RTS bit in CMD_Set register. Uart_CTS will not take effect. 
                                                          
                                                          In case SW flow control(either swTx_Flow_ctrl/=0 or swRx_Flow_Ctrl/=0), If Auto_Flow_Control is enabled, XON/XOFF will be controlled by the Rx RTS bit in CMD_Set register and the UART Auto Control Flow System(flow controlled by Rx Fifo Level and AFC_Level in Triggers register). 
                                                          If Auto_Flow_Control is disabled, XON/XOFF will be controlled only by Rx RTS bit in CMD_Set register. Tx data flow will be stoped when XOFF is received either this bit is enable or disabled.
                                                          
                                                          This bit will be masked to '1' if debug host is enabled.
                                                          1::ENABLE
                                                          0::DISABLE
                                                          */
        uint32_t  loop_back_mode                          :1; /*[24], RW, 1'h0, When set, data on the Uart_Tx line is held high, while the serial output is looped back to the serial input line, internally. In this mode all the interrupts are fully functional. This feature is used for diagnostic purposes. Also, in loop back mode, the modem control input Uart_CTS is disconnected and the modem control output Uart_RTS are looped back to the inputs, internally. In IrDA mode, Uart_Tx signal is inverted (see IrDA SIR Mode Support).*/
        uint32_t  rx_lock_err                             :1; /*[25], RW, 1'h0, 
                                                          0::DISABLE:Allow to stop the data receiving when an error is detected (framing, parity or break). The data in the fifo are kept. 
                                                          This bit will be masked to '0' if debug host is enabled.
                                                          1::ENABLE:Allow to stop the data receiving when an error is detected (framing, parity or break). The data in the fifo are kept. 
                                                          This bit will be masked to '0' if debug host is enabled.
                                                          */
        uint32_t  hst_txd_oen                             :1; /*[26], RW, 1'h0, 1::DISABLE
                                                          0::ENABLE
                                                          */
        uint32_t  reserved0                               :1; /*[27], RO, 1'b0, */
        uint32_t  rx_break_length                         :4; /*[31:28], RW, 4'hf, Length of a break, in number of bits. 
                                                          This bit will be masked to "1011" if debug host is enabled.*/
    }b;
}debug_uart_ctrl_t;


//status, offset:0x4
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  rx_fifo_level                           :5; /*[4:0], RO, 5'b0, Those bits indicate the number of data available in the Rx Fifo. Those data can be read.*/
        uint32_t  reserved3                               :3; /*[7:5], RO, 3'h0, */
        uint32_t  tx_fifo_level                           :5; /*[12:8], RO, 5'b0, Those bits indicate the number of data available in the Tx Fifo. Those data will be sent.*/
        uint32_t  tx_active                               :1; /*[13], RO, 1'b0, This bit indicates that the UART is sending data. If no data is in the fifo, the UART is currently sending the last one through the serial interface.*/
        uint32_t  rx_active                               :1; /*[14], RO, 1'b0, This bit indicates that the UART is receiving a byte.*/
        uint32_t  reserved2                               :1; /*[15], RO, 1'b0, */
        uint32_t  rx_overflow_err                         :1; /*[16], RO, 1'b0, This bit indicates that the receiver received a new character when the fifo was already full. The new character is discarded. This bit is cleared when the UART_STATUS register is written with any value.*/
        uint32_t  tx_overflow_err                         :1; /*[17], RO, 1'b0, This bit indicates that the user tried to write a character when fifo was already full. The written data will not be kept. This bit is cleared when the UART_STATUS register is written with any value.*/
        uint32_t  rx_parity_err                           :1; /*[18], RO, 1'b0, This bit is set if the parity is enabled and a parity error occurred in the received data. This bit is cleared when the UART_STATUS register is written with any value.*/
        uint32_t  rx_framing_err                          :1; /*[19], RO, 1'b0, This bit is set whenever there is a framing error occured. A framing error occurs when the receiver does not detect a valid STOP bit in the received data. This bit is cleared when the UART_STATUS register is written with any value.*/
        uint32_t  rx_break_int                            :1; /*[20], RO, 1'b0, This bit is set whenever the serial input is held in a logic 0 state for longer than the length of x bits, where x is the value programmed Rx Break Length. A null word will be written in the Rx Fifo. This bit is cleared when the UART_STATUS register is written with any value.*/
        uint32_t  reserved1                               :3; /*[23:21], RO, 3'h0, */
        uint32_t  tx_dcts                                 :1; /*[24], RO, 1'b0, In case HW flow ctrl(both swRx_Flow_Ctrl=0 and swTx_Flow_Ctrl=0), This bit is set when the Uart_CTS line changed since the last time this register has been written. 
                                                          In case SW flow ctrl(either swRx_Flow_Ctrl/=0 or swTx_Flow_Ctrl/=0), This bit is set when received XON/XOFF status changed since the last time this register has been writtern. 
                                                          This bit is cleared when the UART_STATUS register is written with any value.*/
        uint32_t  tx_cts                                  :1; /*[25], RO, 1'b0, In case HW flow ctrl(both swRx_Flow_Ctrl=0 and swTx_Flow_Ctrl=0), current value of the Uart_CTS line. 
                                                          '1' = Tx not allowed. 
                                                          '0' = Tx allowed. 
                                                          In case SW flow ctrl(either swRx_Flow_Ctrl/=0 or swTx_Flow_Ctrl/=0), current state of software flow control. 
                                                          '1' = when XOFF received. 
                                                          '0' = when XON received.*/
        uint32_t  reserved0                               :2; /*[27:26], RO, 2'h0, */
        uint32_t  tx_fifo_rsted_l                         :1; /*[28], RO, 1'b0, This bit is set when Tx Fifo Reset command is received by CTRL register and is cleared when Tx fifo reset process has finished.*/
        uint32_t  rx_fifo_rsted_l                         :1; /*[29], RO, 1'b0, This bit is set when Rx Fifo Reset command is received by CTRL register and is cleared when Rx fifo reset process has finished.*/
        uint32_t  enable_n_finished                       :1; /*[30], RO, 1'b0, This bit is set when bit enable is changed from '0' to '1' or from '1' to '0', it is cleared when the enable process has finished.*/
        uint32_t  clk_enabled                             :1; /*[31], RO, 1'b0, This bit is set when Uart Clk has been enabled and received by UART after Need Uart Clock becomes active. It serves to avoid enabling Rx RTS too early.*/
    }b;
}debug_uart_status_t;


//rxtx_buffer, offset:0x8
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  data_buffer                             :8; /*[7:0], RW, 8'h0, When read:The UART_RECEIVE_BUFFER register is a read-only register that contains the data byte received on the serial input port. This register accesses the head of the receive FIFO. If the receive FIFO is full and this register is not read before the next data character arrives, then the data already in the FIFO will be preserved but any incoming data will be lost. An overflow error will also occur.
                                                          when write:The UART_TRANSMIT_HOLDING register is a write-only register that contains data to be transmitted on the serial output port. 16 characters of data may be written to the UART_TRANSMIT_HOLDING register before the FIFO is full. Any attempt to write data when the FIFO is full results in the write data being lost.*/
        uint32_t  reserved0                               :24; /*[31:8], RO, 24'h0, */
    }b;
}debug_uart_rxtx_buffer_t;


//int_mask, offset:0xc
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  tx_modem_status                         :1; /*[0], RW, 1'h0, Clear to send signal change or XON/XOFF detected.*/
        uint32_t  rx_data_available                       :1; /*[1], RW, 1'h0, Rx Fifo at or upper threshold level (current level >= Rx Fifo trigger level).*/
        uint32_t  tx_data_needed                          :1; /*[2], RW, 1'h0, Tx Fifo at or below threshold level (current level <= Tx Fifo trigger level).*/
        uint32_t  rx_timeout                              :1; /*[3], RW, 1'h0, No characters in or out of the Rx Fifo during the last 4 character times and there is at least 1 character in it during this time.*/
        uint32_t  rx_line_err                             :1; /*[4], RW, 1'h0, Tx Overflow, Rx Overflow, Parity Error, Framing Error or Break Interrupt.*/
        uint32_t  tx_dma_done                             :1; /*[5], RW, 1'h0, Pulse detected on Uart_Dma_Tx_Done_H signal.*/
        uint32_t  rx_dma_done                             :1; /*[6], RW, 1'h0, Pulse detected on Uart_Dma_Rx_Done_H signal.*/
        uint32_t  rx_dma_timeout                          :1; /*[7], RW, 1'h0, In DMA mode, there is at least 1 character that has been read in or out the Rx Fifo. Then before received Rx DMA Done, No characters in or out of the Rx Fifo during the last 4 character times.*/
        uint32_t  xoff_detected                           :1; /*[8], RW, 1'h0, */
        uint32_t  reserved0                               :23; /*[31:9], RO, 23'h0, */
    }b;
}debug_uart_int_mask_t;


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
        uint32_t  xoff_detected                           :1; /*[8], RO, 1'b0, */
        uint32_t  reserved1                               :7; /*[15:9], RO, 7'h0, */
        uint32_t  tx_modem_status_u                       :1; /*[16], RO, 1'b0, tx_modem_status_unmask*/
        uint32_t  rx_data_available_u                     :1; /*[17], RO, 1'b0, Same as previous, not masked.*/
        uint32_t  tx_data_needed_u                        :1; /*[18], RO, 1'b1, Same as previous, not masked.*/
        uint32_t  rx_timeout_u                            :1; /*[19], RO, 1'b0, Same as previous, not masked.*/
        uint32_t  rx_line_err_u                           :1; /*[20], RO, 1'b0, Same as previous, not masked.*/
        uint32_t  tx_dma_done_u                           :1; /*[21], RO, 1'b0, Same as previous, not masked.*/
        uint32_t  rx_dma_done_u                           :1; /*[22], RO, 1'b0, Same as previous, not masked.*/
        uint32_t  rx_dma_timeout_u                        :1; /*[23], RO, 1'b0, Same as previous, not masked.*/
        uint32_t  xoff_detected_u                         :1; /*[24], RO, 1'b0, Same as previous, not masked.*/
        uint32_t  reserved0                               :7; /*[31:25], RO, 7'h0, */
    }b;
}debug_uart_int_cause_t;


//triggers, offset:0x14
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  rx_trigger                              :4; /*[3:0], RW, 4'h0, Defines the threshold level at which the Data Available Interrupt will be generated. 
                                                          The Data Available interrupt is generated when quantity of data in Rx Fifo > Rx Trigger.*/
        uint32_t  tx_trigger                              :4; /*[7:4], RW, 4'h0, Defines the threshold level at which the Data Needed Interrupt will be generated.
                                                          The Data Needed Interrupt is generated when quantity of data in Tx Fifo <= Tx Trigger.*/
        uint32_t  afc_level                               :4; /*[11:8], RW, 4'h0, Controls the Rx Fifo level at which the Uart_RTS Auto Flow Control will be set inactive high (see UART Operation for more details on AFC).
                                                          The Uart_RTS Auto Flow Control will be set inactive high when quantity of data in Rx Fifo > AFC Level.*/
        uint32_t  reserved0                               :20; /*[31:12], RO, 20'h0, */
    }b;
}debug_uart_triggers_t;


//xchar, offset:0x18
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  xon1                                    :8; /*[7:0], RW, 8'h11, XON1 character value. Reset Value is CTRL-Q 0x11.*/
        uint32_t  xoff1                                   :8; /*[15:8], RW, 8'h13, XOFF1 character value. Reset Value is CTRL-S 0x13*/
        uint32_t  xon2                                    :8; /*[23:16], RW, 8'h0, XON2 character value.*/
        uint32_t  xoff2                                   :8; /*[31:24], RW, 8'h0, XOFF2 character value.*/
    }b;
}debug_uart_xchar_t;

typedef struct
{
    volatile    debug_uart_ctrl_t                       ctrl;
    volatile    debug_uart_status_t                     status;
    volatile    debug_uart_rxtx_buffer_t                rxtx_buffer;
    volatile    debug_uart_int_mask_t                   int_mask;
    volatile    debug_uart_int_cause_t                  int_cause;
    volatile    debug_uart_triggers_t                   triggers;
    volatile    debug_uart_xchar_t                      xchar;
}hwp_debug_uart_t;

#endif
