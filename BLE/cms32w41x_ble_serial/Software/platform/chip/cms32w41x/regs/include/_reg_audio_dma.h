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
 * @file     _reg_audio_dma.h
 *
 * @brief    -
 *
 *****************************************************************************
 */

#ifndef __REG_AUDIO_DMA_H__
#define __REG_AUDIO_DMA_H__



//MACROS of register control
#define AUDIO_DMA_CONTROL_AUTO_DISABLE                                        (1<<4)
#define AUDIO_DMA_CONTROL_DISABLE                                             (1<<1)
#define AUDIO_DMA_CONTROL_ENABLE                                              (1<<0)


//MACROS of register status
#define AUDIO_DMA_STATUS_I3_4F                                                (1<<19)
#define AUDIO_DMA_STATUS_I4F                                                  (1<<18)
#define AUDIO_DMA_STATUS_IHF                                                  (1<<17)
#define AUDIO_DMA_STATUS_IEF                                                  (1<<16)
#define AUDIO_DMA_STATUS_CAUSE_I3_4F                                          (1<<11)
#define AUDIO_DMA_STATUS_CAUSE_I4F                                            (1<<10)
#define AUDIO_DMA_STATUS_CAUSE_IHF                                            (1<<9)
#define AUDIO_DMA_STATUS_CAUSE_IEF                                            (1<<8)
#define AUDIO_DMA_STATUS_FIFO_EMPTY                                           (1<<4)
#define AUDIO_DMA_STATUS_ENABLE                                               (1<<0)


//MACROS of register start_addr
#define AUDIO_DMA_START_ADDR_MASK                                             (0xFFFFFFFCUL)
#define AUDIO_DMA_START_ADDR(N)                                               (((N)<<2)&0xFFFFFFFCUL)


//MACROS of register fifo_size
#define AUDIO_DMA_FIFO_SIZE_MASK                                              (0x7FF0UL)
#define AUDIO_DMA_FIFO_SIZE(N)                                                (((N)<<4)&0x7FF0UL)


//MACROS of register reserved


//MACROS of register int_mask
#define AUDIO_DMA_INT_MASK_THREE_QUARTER_FIFO                                 (1<<11)
#define AUDIO_DMA_INT_MASK_QUARTER_FIFO                                       (1<<10)
#define AUDIO_DMA_INT_MASK_HALF_FIFO                                          (1<<9)
#define AUDIO_DMA_INT_MASK_END_FIFO                                           (1<<8)


//MACROS of register int_clear
#define AUDIO_DMA_INT_CLEAR_THREE_QUARTER_FIFO                                (1<<11)
#define AUDIO_DMA_INT_CLEAR_QUARTER_FIFO                                      (1<<10)
#define AUDIO_DMA_INT_CLEAR_HALF_FIFO                                         (1<<9)
#define AUDIO_DMA_INT_CLEAR_END_FIFO                                          (1<<8)


//MACROS of register cur_ahb_addr
#define AUDIO_DMA_CUR_AHB_ADDR_MASK                                           (0xFFFFFFFCUL)
#define AUDIO_DMA_CUR_AHB_ADDR(N)                                             (((N)<<2)&0xFFFFFFFCUL)



//control, offset:0x0
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  enable                                  :1; /*[0], WO, 1'h0, Channel Enable, write one in this bit enable the channel. 
                                                          When the channel is enabled, for a peripheral to memory transfer the DMA wait request from peripheral to start transfer.*/
        uint32_t  disable                                 :1; /*[1], WO, 1'h0, Channel Disable, write one in this bit disable the channel. 
                                                          When writing one in this bit, the current AHB transfer and current APB transfer (if one in progress) is completed and the channel is then disabled.*/
        uint32_t  reserved1                               :2; /*[3:2], WO, 2'h0, */
        uint32_t  auto_disable                            :1; /*[4], WO, 1'h0, Automatic channel Disable. When this bit is set, the channel is automatically disabled at the next interrupt.*/
        uint32_t  reserved0                               :27; /*[31:5], WO, 27'h0, */
    }b;
}audio_dma_control_t;


//status, offset:0x4
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  enable                                  :1; /*[0], RO, 1'h0, When 1 the channel is enabled*/
        uint32_t  reserved3                               :3; /*[3:1], RO, 3'h0, */
        uint32_t  fifo_empty                              :1; /*[4], RO, 1'h1, When 1 the fifo is empty*/
        uint32_t  reserved2                               :3; /*[7:5], RO, 3'h0, */
        uint32_t  cause_ief                               :1; /*[8], RO, 1'h0, Cause interrupt End of FIFO. Interrupt status already combined with related mask bit.*/
        uint32_t  cause_ihf                               :1; /*[9], RO, 1'h0, Cause interrupt Half of FIFO. Interrupt status already combined with related mask bit.*/
        uint32_t  cause_i4f                               :1; /*[10], RO, 1'h0, Cause interrupt Quarter of FIFO. Interrupt status already combined with related mask bit.*/
        uint32_t  cause_i3_4f                             :1; /*[11], RO, 1'h0, Cause interrupt Three Quarter of FIFO. Interrupt status already combined with related mask bit.*/
        uint32_t  reserved1                               :4; /*[15:12], RO, 4'h0, */
        uint32_t  ief                                     :1; /*[16], RO, 1'h0, End of FIFO interrupt status bit.Interrupt raw status.*/
        uint32_t  ihf                                     :1; /*[17], RO, 1'h0, Half of FIFO interrupt status bit.Interrupt raw status.*/
        uint32_t  i4f                                     :1; /*[18], RO, 1'h0, Quarter of FIFO interrupt status bit.Interrupt raw status.*/
        uint32_t  i3_4f                                   :1; /*[19], RO, 1'h0, Three Quarter of FIFO interrupt status bit.Interrupt raw status.*/
        uint32_t  reserved0                               :12; /*[31:20], RO, 12'h0, */
    }b;
}audio_dma_status_t;


//start_addr, offset:0x8
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  reserved0                               :2; /*[1:0], RO, 2'h0, */
        uint32_t  start_addr                              :30; /*[31:2], RW, 30'h3fffffff, AHB Start Address. This field represent the start address of the FIFO located in RAM.*/
    }b;
}audio_dma_start_addr_t;


//fifo_size, offset:0xc
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  reserved1                               :4; /*[3:0], RO, 4'h0, */
        uint32_t  fifo_size                               :11; /*[14:4], RW, 11'h1ff, Fifo size in bytes, max 32KBytes. 
                                                          The size of the fifo is (fifo_size)*16 bytes.*/
        uint32_t  reserved0                               :17; /*[31:15], RO, 17'h0, */
    }b;
}audio_dma_fifo_size_t;


//reserved, offset:0x10
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  reserved0                               :32; /*[31:0], RO, 32'h0, */
    }b;
}audio_dma_reserved_t;


//int_mask, offset:0x14
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  reserved1                               :8; /*[7:0], RO, 8'h0, */
        uint32_t  end_fifo                                :1; /*[8], RW, 1'h0, END FIFO Mask interrupt. Set to 1 to enable the interrupt.*/
        uint32_t  half_fifo                               :1; /*[9], RW, 1'h0, HALF FIFO Mask interrupt. Set to 1 to enable the interrupt.*/
        uint32_t  quarter_fifo                            :1; /*[10], RW, 1'h0, QUARTER FIFO Mask interrupt. Set to 1 to enable the interrupt.*/
        uint32_t  three_quarter_fifo                      :1; /*[11], RW, 1'h0, THREE QUARTER FIFO Mask interrupt. Set to 1 to enable the interrupt.*/
        uint32_t  reserved0                               :20; /*[31:12], RO, 20'h0, */
    }b;
}audio_dma_int_mask_t;


//int_clear, offset:0x18
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  reserved1                               :8; /*[7:0], RO, 8'h0, */
        uint32_t  end_fifo                                :1; /*[8], W1C, 1'h0, Write 1 to clear end of fifo interrupt.*/
        uint32_t  half_fifo                               :1; /*[9], W1C, 1'h0, Write 1 to clear half of fifo interrupt.*/
        uint32_t  quarter_fifo                            :1; /*[10], W1C, 1'h0, Write 1 to clear Quarter fifo interrupt.*/
        uint32_t  three_quarter_fifo                      :1; /*[11], W1C, 1'h0, Write 1 to clear Three Quarter fifo interrupt.*/
        uint32_t  reserved0                               :20; /*[31:12], RO, 20'h0, */
    }b;
}audio_dma_int_clear_t;


//cur_ahb_addr, offset:0x1c
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  reserved0                               :2; /*[1:0], RO, 2'h0, */
        uint32_t  cur_ahb_addr                            :30; /*[31:2], RO, 30'h0, Current AHB address value. The nine MSB bit is constant and equal to the PAGE_ADDR field in the IFC_CH_AHB_START_ADDR register.*/
    }b;
}audio_dma_cur_ahb_addr_t;

typedef struct
{
    volatile    audio_dma_control_t                     control;
    volatile    audio_dma_status_t                      status;
    volatile    audio_dma_start_addr_t                  start_addr;
    volatile    audio_dma_fifo_size_t                   fifo_size;
    volatile    audio_dma_reserved_t                    reserved;
    volatile    audio_dma_int_mask_t                    int_mask;
    volatile    audio_dma_int_clear_t                   int_clear;
    volatile    audio_dma_cur_ahb_addr_t                cur_ahb_addr;
}hwp_audio_dma_t;

#endif
