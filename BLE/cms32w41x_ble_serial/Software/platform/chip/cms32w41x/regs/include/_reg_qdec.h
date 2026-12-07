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
 * @file     _reg_qdec.h
 *
 * @brief    -
 *
 *****************************************************************************
 */

#ifndef __REG_QDEC_H__
#define __REG_QDEC_H__



//MACROS of register qdec_rev_id
#define QDEC_QDEC_REV_ID_MAJOR_REV_ID_MASK                                    (0xF0UL)
#define QDEC_QDEC_REV_ID_MAJOR_REV_ID(N)                                      (((N)<<4)&0xF0UL)
#define QDEC_QDEC_REV_ID_MINOR_REV_ID_MASK                                    (0xFUL)
#define QDEC_QDEC_REV_ID_MINOR_REV_ID(N)                                      (((N)<<0)&0xFUL)


//MACROS of register qdec_ctrl0
#define QDEC_QDEC_CTRL0_CLK_DIV_LD_EN                                         (1<<25)
#define QDEC_QDEC_CTRL0_DEBOUNCE_CLK_DIV_LD_EN                                (1<<24)
#define QDEC_QDEC_CTRL0_CLK_DIV_MASK                                          (0xF00000UL)
#define QDEC_QDEC_CTRL0_CLK_DIV(N)                                            (((N)<<20)&0xF00000UL)
#define QDEC_QDEC_CTRL0_DEBOUNCE_CLK_DIV_MASK                                 (0xF0000UL)
#define QDEC_QDEC_CTRL0_DEBOUNCE_CLK_DIV(N)                                   (((N)<<16)&0xF0000UL)
#define QDEC_QDEC_CTRL0_DEBOUNCE_EN                                           (1<<15)
#define QDEC_QDEC_CTRL0_Z_TIMER_EN                                            (1<<14)
#define QDEC_QDEC_CTRL0_Y_TIMER_EN                                            (1<<13)
#define QDEC_QDEC_CTRL0_X_TIMER_EN                                            (1<<12)
#define QDEC_QDEC_CTRL0_Z_MODE_MASK                                           (0xC00UL)
#define QDEC_QDEC_CTRL0_Z_MODE(N)                                             (((N)<<10)&0xC00UL)
#define QDEC_QDEC_CTRL0_Z_SWAP_EN                                             (1<<9)
#define QDEC_QDEC_CTRL0_Z_EN                                                  (1<<8)
#define QDEC_QDEC_CTRL0_Y_MODE_MASK                                           (0xC0UL)
#define QDEC_QDEC_CTRL0_Y_MODE(N)                                             (((N)<<6)&0xC0UL)
#define QDEC_QDEC_CTRL0_Y_SWAP_EN                                             (1<<5)
#define QDEC_QDEC_CTRL0_Y_EN                                                  (1<<4)
#define QDEC_QDEC_CTRL0_X_MODE_MASK                                           (0xCUL)
#define QDEC_QDEC_CTRL0_X_MODE(N)                                             (((N)<<2)&0xCUL)
#define QDEC_QDEC_CTRL0_X_SWAP_EN                                             (1<<1)
#define QDEC_QDEC_CTRL0_X_EN                                                  (1<<0)


//MACROS of register qdec_ctrl1
#define QDEC_QDEC_CTRL1_Z_EVENT_TH_MASK                                       (0xFF0000UL)
#define QDEC_QDEC_CTRL1_Z_EVENT_TH(N)                                         (((N)<<16)&0xFF0000UL)
#define QDEC_QDEC_CTRL1_Y_EVENT_TH_MASK                                       (0xFF00UL)
#define QDEC_QDEC_CTRL1_Y_EVENT_TH(N)                                         (((N)<<8)&0xFF00UL)
#define QDEC_QDEC_CTRL1_X_EVENT_TH_MASK                                       (0xFFUL)
#define QDEC_QDEC_CTRL1_X_EVENT_TH(N)                                         (((N)<<0)&0xFFUL)


//MACROS of register qdec_x_pos_cnt
#define QDEC_QDEC_X_POS_CNT_X_POS_CNT_MASK                                    (0xFFFFUL)
#define QDEC_QDEC_X_POS_CNT_X_POS_CNT(N)                                      (((N)<<0)&0xFFFFUL)


//MACROS of register qdec_y_pos_cnt
#define QDEC_QDEC_Y_POS_CNT_Y_POS_CNT_MASK                                    (0xFFFFUL)
#define QDEC_QDEC_Y_POS_CNT_Y_POS_CNT(N)                                      (((N)<<0)&0xFFFFUL)


//MACROS of register qdec_z_pos_cnt
#define QDEC_QDEC_Z_POS_CNT_Z_POS_CNT_MASK                                    (0xFFFFUL)
#define QDEC_QDEC_Z_POS_CNT_Z_POS_CNT(N)                                      (((N)<<0)&0xFFFFUL)


//MACROS of register qdec_isr
#define QDEC_QDEC_ISR_Z_POS_CNT_EVENT                                         (1<<8)
#define QDEC_QDEC_ISR_Z_POS_CNT_UF                                            (1<<7)
#define QDEC_QDEC_ISR_Z_POS_CNT_OF                                            (1<<6)
#define QDEC_QDEC_ISR_Y_POS_CNT_EVENT                                         (1<<5)
#define QDEC_QDEC_ISR_Y_POS_CNT_UF                                            (1<<4)
#define QDEC_QDEC_ISR_Y_POS_CNT_OF                                            (1<<3)
#define QDEC_QDEC_ISR_X_POS_CNT_EVENT                                         (1<<2)
#define QDEC_QDEC_ISR_X_POS_CNT_UF                                            (1<<1)
#define QDEC_QDEC_ISR_X_POS_CNT_OF                                            (1<<0)


//MACROS of register qdec_imr
#define QDEC_QDEC_IMR_Z_POS_CNT_EVENT                                         (1<<8)
#define QDEC_QDEC_IMR_Z_POS_CNT_UF                                            (1<<7)
#define QDEC_QDEC_IMR_Z_POS_CNT_OF                                            (1<<6)
#define QDEC_QDEC_IMR_Y_POS_CNT_EVENT                                         (1<<5)
#define QDEC_QDEC_IMR_Y_POS_CNT_UF                                            (1<<4)
#define QDEC_QDEC_IMR_Y_POS_CNT_OF                                            (1<<3)
#define QDEC_QDEC_IMR_X_POS_CNT_EVENT                                         (1<<2)
#define QDEC_QDEC_IMR_X_POS_CNT_UF                                            (1<<1)
#define QDEC_QDEC_IMR_X_POS_CNT_OF                                            (1<<0)


//MACROS of register qdec_irsr
#define QDEC_QDEC_IRSR_Z_POS_CNT_EVENT                                        (1<<8)
#define QDEC_QDEC_IRSR_Z_POS_CNT_UF                                           (1<<7)
#define QDEC_QDEC_IRSR_Z_POS_CNT_OF                                           (1<<6)
#define QDEC_QDEC_IRSR_Y_POS_CNT_EVENT                                        (1<<5)
#define QDEC_QDEC_IRSR_Y_POS_CNT_UF                                           (1<<4)
#define QDEC_QDEC_IRSR_Y_POS_CNT_OF                                           (1<<3)
#define QDEC_QDEC_IRSR_X_POS_CNT_EVENT                                        (1<<2)
#define QDEC_QDEC_IRSR_X_POS_CNT_UF                                           (1<<1)
#define QDEC_QDEC_IRSR_X_POS_CNT_OF                                           (1<<0)


//MACROS of register qdec_icr
#define QDEC_QDEC_ICR_Z_POS_CNT_EVENT                                         (1<<8)
#define QDEC_QDEC_ICR_Z_POS_CNT_UF                                            (1<<7)
#define QDEC_QDEC_ICR_Z_POS_CNT_OF                                            (1<<6)
#define QDEC_QDEC_ICR_Y_POS_CNT_EVENT                                         (1<<5)
#define QDEC_QDEC_ICR_Y_POS_CNT_UF                                            (1<<4)
#define QDEC_QDEC_ICR_Y_POS_CNT_OF                                            (1<<3)
#define QDEC_QDEC_ICR_X_POS_CNT_EVENT                                         (1<<2)
#define QDEC_QDEC_ICR_X_POS_CNT_UF                                            (1<<1)
#define QDEC_QDEC_ICR_X_POS_CNT_OF                                            (1<<0)



//qdec_rev_id, offset:0x0
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  minor_rev_id                            :4; /*[3:0], RW, 4'h0, Minor Revision ID*/
        uint32_t  major_rev_id                            :4; /*[7:4], RW, 4'h1, Major Revision ID*/
        uint32_t  reserved0                               :24; /*[31:8], RO, 24'h0, */
    }b;
}qdec_rev_id_t;


//qdec_ctrl0, offset:0x4
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  x_en                                    :1; /*[0], RW, 1'h0, X axes enable*/
        uint32_t  x_swap_en                               :1; /*[1], RW, 1'h0, X axes A/B Phase swap enable*/
        uint32_t  x_mode                                  :2; /*[3:2], RW, 2'h2, X axes count mode.
                                                          2'h0:: X1 mode
                                                          2'h1:: X2 mode
                                                          2'h2:: X4 mode
                                                          2'h3:: X4 mode*/
        uint32_t  y_en                                    :1; /*[4], RW, 1'h0, Y axes enable*/
        uint32_t  y_swap_en                               :1; /*[5], RW, 1'h0, Y axes A/B Phase swap enable*/
        uint32_t  y_mode                                  :2; /*[7:6], RW, 2'h2, Y axes count mode.
                                                          2'h0:: X1 mode
                                                          2'h1:: X2 mode
                                                          2'h2:: X4 mode
                                                          2'h3:: X4 mode*/
        uint32_t  z_en                                    :1; /*[8], RW, 1'h0, Z axes enable*/
        uint32_t  z_swap_en                               :1; /*[9], RW, 1'h0, Z axes A/B Phase swap enable*/
        uint32_t  z_mode                                  :2; /*[11:10], RW, 2'h2, Z axes count mode.
                                                          2'h0:: X1 mode
                                                          2'h1:: X2 mode
                                                          2'h2:: X4 mode
                                                          2'h3:: X4 mode*/
        uint32_t  x_timer_en                              :1; /*[12], RW, 1'h0, set the couter of X_QDEC as a timer.*/
        uint32_t  y_timer_en                              :1; /*[13], RW, 1'h0, set the couter of Y_QDEC as a timer.*/
        uint32_t  z_timer_en                              :1; /*[14], RW, 1'h0, set the couter of Z_QDEC as a timer.*/
        uint32_t  debounce_en                             :1; /*[15], RW, 1'h1, De-bounce enable*/
        uint32_t  debounce_clk_div                        :4; /*[19:16], RW, 4'h0, De-bounce clock divider.
                                                          The divider equal to 2^debouce_clk_div*/
        uint32_t  clk_div                                 :4; /*[23:20], RW, 4'h0, Internal clock divider. 
                                                          The divider equal to 2^debouce_clk_div*/
        uint32_t  debounce_clk_div_ld_en                  :1; /*[24], W1S, 1'h0, De-bounce clock divider load enable*/
        uint32_t  clk_div_ld_en                           :1; /*[25], W1S, 1'h0, internal clock divider load enable*/
        uint32_t  reserved0                               :6; /*[31:26], RO, 6'h0, */
    }b;
}qdec_ctrl0_t;


//qdec_ctrl1, offset:0x8
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  x_event_th                              :8; /*[7:0], RW, 8'h2, Threshold of x event number to generate x event interrupt*/
        uint32_t  y_event_th                              :8; /*[15:8], RW, 8'h2, Threshold of y event number to generate x event interrupt*/
        uint32_t  z_event_th                              :8; /*[23:16], RW, 8'h2, Threshold of z event number to generate x event interrupt*/
        uint32_t  reserved0                               :8; /*[31:24], RO, 8'h0, */
    }b;
}qdec_ctrl1_t;


//qdec_x_pos_cnt, offset:0xc
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  x_pos_cnt                               :16; /*[15:0], RO, 16'h0, Signed position value of x axes event.
                                                          Keep zero when x axes is disabled.*/
        uint32_t  reserved0                               :16; /*[31:16], RO, 16'h0, */
    }b;
}qdec_x_pos_cnt_t;


//qdec_y_pos_cnt, offset:0x10
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  y_pos_cnt                               :16; /*[15:0], RO, 16'h0, Signed position value of y axes event.
                                                          Keep zero when y axes is disabled.*/
        uint32_t  reserved0                               :16; /*[31:16], RO, 16'h0, */
    }b;
}qdec_y_pos_cnt_t;


//qdec_z_pos_cnt, offset:0x14
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  z_pos_cnt                               :16; /*[15:0], RO, 16'h0, Signed position value of z axes event.
                                                          Keep zero when z axes is disabled.*/
        uint32_t  reserved0                               :16; /*[31:16], RO, 16'h0, */
    }b;
}qdec_z_pos_cnt_t;


//qdec_isr, offset:0x18
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  x_pos_cnt_of                            :1; /*[0], RO, 1'h0, Status of X position counter overflow interrupt*/
        uint32_t  x_pos_cnt_uf                            :1; /*[1], RO, 1'h0, Status of X position counter underflow interrupt*/
        uint32_t  x_pos_cnt_event                         :1; /*[2], RO, 1'h0, Status of X position counter event interrupt*/
        uint32_t  y_pos_cnt_of                            :1; /*[3], RO, 1'h0, Status of Y position counter overflow interrupt*/
        uint32_t  y_pos_cnt_uf                            :1; /*[4], RO, 1'h0, Status of Y position counter underflow interrupt*/
        uint32_t  y_pos_cnt_event                         :1; /*[5], RO, 1'h0, Status of Y position counter event interrupt*/
        uint32_t  z_pos_cnt_of                            :1; /*[6], RO, 1'h0, Status of Z position counter overflow interrupt*/
        uint32_t  z_pos_cnt_uf                            :1; /*[7], RO, 1'h0, Status of Z position counter underflow interrupt*/
        uint32_t  z_pos_cnt_event                         :1; /*[8], RO, 1'h0, Status of Z position counter event interrupt*/
        uint32_t  reserved0                               :23; /*[31:9], RO, 23'h0, */
    }b;
}qdec_isr_t;


//qdec_imr, offset:0x1c
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  x_pos_cnt_of                            :1; /*[0], RW, 1'h0, Mask of X position counter overflow interrupt*/
        uint32_t  x_pos_cnt_uf                            :1; /*[1], RW, 1'h0, Mask of X position counter underflow interrupt*/
        uint32_t  x_pos_cnt_event                         :1; /*[2], RW, 1'h0, Mask of X position counter event interrupt*/
        uint32_t  y_pos_cnt_of                            :1; /*[3], RW, 1'h0, Mask of Y position counter overflow interrupt*/
        uint32_t  y_pos_cnt_uf                            :1; /*[4], RW, 1'h0, Mask of Y position counter underflow interrupt*/
        uint32_t  y_pos_cnt_event                         :1; /*[5], RW, 1'h0, Mask of Y position counter event interrupt*/
        uint32_t  z_pos_cnt_of                            :1; /*[6], RW, 1'h0, Mask of Z position counter overflow interrupt*/
        uint32_t  z_pos_cnt_uf                            :1; /*[7], RW, 1'h0, Mask of Z position counter underflow interrupt*/
        uint32_t  z_pos_cnt_event                         :1; /*[8], RW, 1'h0, Mask of Z position counter event interrupt*/
        uint32_t  reserved0                               :23; /*[31:9], RO, 23'h0, */
    }b;
}qdec_imr_t;


//qdec_irsr, offset:0x20
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  x_pos_cnt_of                            :1; /*[0], RO, 1'h0, Raw Status of X position counter overflow interrupt*/
        uint32_t  x_pos_cnt_uf                            :1; /*[1], RO, 1'h0, Raw Status of X position counter underflow interrupt*/
        uint32_t  x_pos_cnt_event                         :1; /*[2], RO, 1'h0, Raw Status of X position counter event interrupt*/
        uint32_t  y_pos_cnt_of                            :1; /*[3], RO, 1'h0, Raw Status of Y position counter overflow interrupt*/
        uint32_t  y_pos_cnt_uf                            :1; /*[4], RO, 1'h0, Raw Status of Y position counter underflow interrupt*/
        uint32_t  y_pos_cnt_event                         :1; /*[5], RO, 1'h0, Raw Status of Y position counter event interrupt*/
        uint32_t  z_pos_cnt_of                            :1; /*[6], RO, 1'h0, Raw Status of Z position counter overflow interrupt*/
        uint32_t  z_pos_cnt_uf                            :1; /*[7], RO, 1'h0, Raw Status of Z position counter underflow interrupt*/
        uint32_t  z_pos_cnt_event                         :1; /*[8], RO, 1'h0, Raw Status of Z position counter event interrupt*/
        uint32_t  reserved0                               :23; /*[31:9], RO, 23'h0, */
    }b;
}qdec_irsr_t;


//qdec_icr, offset:0x24
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  x_pos_cnt_of                            :1; /*[0], W1S, 1'h0, Clearance of X position counter overflow interrupt*/
        uint32_t  x_pos_cnt_uf                            :1; /*[1], W1S, 1'h0, Clearance of X position counter underflow interrupt*/
        uint32_t  x_pos_cnt_event                         :1; /*[2], W1S, 1'h0, Clearance of X position counter event interrupt*/
        uint32_t  y_pos_cnt_of                            :1; /*[3], W1S, 1'h0, Clearance of Y position counter overflow interrupt*/
        uint32_t  y_pos_cnt_uf                            :1; /*[4], W1S, 1'h0, Clearance of Y position counter underflow interrupt*/
        uint32_t  y_pos_cnt_event                         :1; /*[5], W1S, 1'h0, Clearance of Y position counter event interrupt*/
        uint32_t  z_pos_cnt_of                            :1; /*[6], W1S, 1'h0, Clearance of Z position counter overflow interrupt*/
        uint32_t  z_pos_cnt_uf                            :1; /*[7], W1S, 1'h0, Clearance of Z position counter underflow interrupt*/
        uint32_t  z_pos_cnt_event                         :1; /*[8], W1S, 1'h0, Clearance of Z position counter event interrupt*/
        uint32_t  reserved0                               :23; /*[31:9], RO, 23'h0, */
    }b;
}qdec_icr_t;

typedef struct
{
    volatile    qdec_rev_id_t                           qdec_rev_id;
    volatile    qdec_ctrl0_t                            qdec_ctrl0;
    volatile    qdec_ctrl1_t                            qdec_ctrl1;
    volatile    qdec_x_pos_cnt_t                        qdec_x_pos_cnt;
    volatile    qdec_y_pos_cnt_t                        qdec_y_pos_cnt;
    volatile    qdec_z_pos_cnt_t                        qdec_z_pos_cnt;
    volatile    qdec_isr_t                              qdec_isr;
    volatile    qdec_imr_t                              qdec_imr;
    volatile    qdec_irsr_t                             qdec_irsr;
    volatile    qdec_icr_t                              qdec_icr;
}hwp_qdec_t;

#endif
