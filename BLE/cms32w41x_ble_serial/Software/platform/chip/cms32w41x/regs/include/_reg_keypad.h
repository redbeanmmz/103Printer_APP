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
 * @file     _reg_keypad.h
 *
 * @brief    -
 *
 *****************************************************************************
 */

#ifndef __REG_KEYPAD_H__
#define __REG_KEYPAD_H__



//MACROS of register kp_data0
#define KEYPAD_KP_DATA0_KP_DATA_0_MASK                                        (0x1FFUL)
#define KEYPAD_KP_DATA0_KP_DATA_0(N)                                          (((N)<<0)&0x1FFUL)


//MACROS of register kp_data1
#define KEYPAD_KP_DATA1_KP_DATA_1_MASK                                        (0x1FFUL)
#define KEYPAD_KP_DATA1_KP_DATA_1(N)                                          (((N)<<0)&0x1FFUL)


//MACROS of register kp_data2
#define KEYPAD_KP_DATA2_KP_DATA_2_MASK                                        (0x1FFUL)
#define KEYPAD_KP_DATA2_KP_DATA_2(N)                                          (((N)<<0)&0x1FFUL)


//MACROS of register kp_data3
#define KEYPAD_KP_DATA3_KP_DATA_3_MASK                                        (0x1FFUL)
#define KEYPAD_KP_DATA3_KP_DATA_3(N)                                          (((N)<<0)&0x1FFUL)


//MACROS of register kp_data4
#define KEYPAD_KP_DATA4_KP_DATA_4_MASK                                        (0x1FFUL)
#define KEYPAD_KP_DATA4_KP_DATA_4(N)                                          (((N)<<0)&0x1FFUL)


//MACROS of register kp_data5
#define KEYPAD_KP_DATA5_KP_DATA_5_MASK                                        (0x1FFUL)
#define KEYPAD_KP_DATA5_KP_DATA_5(N)                                          (((N)<<0)&0x1FFUL)


//MACROS of register kp_status
#define KEYPAD_KP_STATUS_KP_ON                                                (1<<31)
#define KEYPAD_KP_STATUS_KP_STATE_SCAN                                        (1<<9)
#define KEYPAD_KP_STATUS_KEYIN_STATUS_MASK                                    (0x1FFUL)
#define KEYPAD_KP_STATUS_KEYIN_STATUS(N)                                      (((N)<<0)&0x1FFUL)


//MACROS of register kp_ctrl0
#define KEYPAD_KP_CTRL0_KP_OUT_POLARITY                                       (1<<17)
#define KEYPAD_KP_CTRL0_KP_IN_POLARITY                                        (1<<16)
#define KEYPAD_KP_CTRL0_KP_ITV_TIME_MASK                                      (0xFC00UL)
#define KEYPAD_KP_CTRL0_KP_ITV_TIME(N)                                        (((N)<<10)&0xFC00UL)
#define KEYPAD_KP_CTRL0_KP_DBN_TIME_MASK                                      (0x3FCUL)
#define KEYPAD_KP_CTRL0_KP_DBN_TIME(N)                                        (((N)<<2)&0x3FCUL)
#define KEYPAD_KP_CTRL0_KP_EN                                                 (1<<0)


//MACROS of register kp_ctrl1
#define KEYPAD_KP_CTRL1_KP_FULL_SCAN                                          (1<<15)
#define KEYPAD_KP_CTRL1_KP_OUT_MASK_MASK                                      (0x7E00UL)
#define KEYPAD_KP_CTRL1_KP_OUT_MASK(N)                                        (((N)<<9)&0x7E00UL)
#define KEYPAD_KP_CTRL1_KP_IN_MASK_MASK                                       (0x1FFUL)
#define KEYPAD_KP_CTRL1_KP_IN_MASK(N)                                         (((N)<<0)&0x1FFUL)


//MACROS of register kp_irq_mask
#define KEYPAD_KP_IRQ_MASK_KP_ITV_IRQ_MASK                                    (1<<2)
#define KEYPAD_KP_IRQ_MASK_KP_EVT1_IRQ_MASK                                   (1<<1)
#define KEYPAD_KP_IRQ_MASK_KP_EVT0_IRQ_MASK                                   (1<<0)


//MACROS of register kp_irq_cause
#define KEYPAD_KP_IRQ_CAUSE_KP_ITV_IRQ_STATUS                                 (1<<18)
#define KEYPAD_KP_IRQ_CAUSE_KP_EVT1_IRQ_STATUS                                (1<<17)
#define KEYPAD_KP_IRQ_CAUSE_KP_EVT0_IRQ_STATUS                                (1<<16)
#define KEYPAD_KP_IRQ_CAUSE_KP_ITV_IRQ_CAUSE                                  (1<<2)
#define KEYPAD_KP_IRQ_CAUSE_KP_EVT1_IRQ_CAUSE                                 (1<<1)
#define KEYPAD_KP_IRQ_CAUSE_KP_EVT0_IRQ_CAUSE                                 (1<<0)


//MACROS of register kp_irq_clr
#define KP_IRQ_CLR_KEYPAD_IRQ_CLR                                             (1<<0)



//kp_data0, offset:0x0
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  kp_data_0                               :9; /*[8:0], RO, 9'h0, Keypad data*/
        uint32_t  reserved0                               :23; /*[31:9], RO, 23'h0, */
    }b;
}keypad_kp_data0_t;


//kp_data1, offset:0x4
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  kp_data_1                               :9; /*[8:0], RO, 9'h0, Keypad data*/
        uint32_t  reserved0                               :23; /*[31:9], RO, 23'h0, */
    }b;
}keypad_kp_data1_t;


//kp_data2, offset:0x8
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  kp_data_2                               :9; /*[8:0], RO, 9'h0, Keypad data*/
        uint32_t  reserved0                               :23; /*[31:9], RO, 23'h0, */
    }b;
}keypad_kp_data2_t;


//kp_data3, offset:0xc
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  kp_data_3                               :9; /*[8:0], RO, 9'h0, Keypad data*/
        uint32_t  reserved0                               :23; /*[31:9], RO, 23'h0, */
    }b;
}keypad_kp_data3_t;


//kp_data4, offset:0x10
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  kp_data_4                               :9; /*[8:0], RO, 9'h0, Keypad data*/
        uint32_t  reserved0                               :23; /*[31:9], RO, 23'h0, */
    }b;
}keypad_kp_data4_t;


//kp_data5, offset:0x14
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  kp_data_5                               :9; /*[8:0], RO, 9'h0, Keypad data*/
        uint32_t  reserved0                               :23; /*[31:9], RO, 23'h0, */
    }b;
}keypad_kp_data5_t;


//kp_status, offset:0x18
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  keyin_status                            :9; /*[8:0], RO, 9'h0, For keys in lines status*/
        uint32_t  kp_state_scan                           :1; /*[9], RO, 1'h0, */
        uint32_t  reserved0                               :21; /*[30:10], RO, 21'h0, */
        uint32_t  kp_on                                   :1; /*[31], RO, 1'h0, Indicate key on pressing status*/
    }b;
}keypad_kp_status_t;


//kp_ctrl0, offset:0x1c
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  kp_en                                   :1; /*[0], RW, 1'h0, Key detection enable. Key on still be detected if it is set to 0.*/
        uint32_t  reserved1                               :1; /*[1], RO, 1'h0, */
        uint32_t  kp_dbn_time                             :8; /*[9:2], RW, 8'h0, De-bounce time = (kp_dnb_time + 1) * scan_time. 
                                                          scan_time = 0.3125 ms * Number of Enabled keyOut*/
        uint32_t  kp_itv_time                             :6; /*[15:10], RW, 6'h3F, Configure interval of generating an IRQ if one key or several keys are pressed long time. Interval of IRQ generation = (kp_itv_time+1)* (kp_dbn_time +1) * scan_time.
                                                          scan_time = 0.3125 ms * Number of Enabled keyOut*/
        uint32_t  kp_in_polarity                          :1; /*[16], RW, 1'h1, */
        uint32_t  kp_out_polarity                         :1; /*[17], RW, 1'h1, */
        uint32_t  reserved0                               :14; /*[31:18], RO, 14'h0, */
    }b;
}keypad_kp_ctrl0_t;


//kp_ctrl1, offset:0x20
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  kp_in_mask                              :9; /*[8:0], RW, 9'h1FF, Each bit masks one input lines.*/
        uint32_t  kp_out_mask                             :6; /*[14:9], RW, 6'h3F, Each bit mask one output lines.*/
        uint32_t  kp_full_scan                            :1; /*[15], RW, 1'h0, bypass mask, full scan*/
        uint32_t  reserved0                               :16; /*[31:16], RO, 16'h0, */
    }b;
}keypad_kp_ctrl1_t;


//kp_irq_mask, offset:0x24
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  kp_evt0_irq_mask                        :1; /*[0], RW, 1'h0, This bit mask keypad irq generated by event0 
                                                          (key press or key release event, not including all keys release event which is event1). */
        uint32_t  kp_evt1_irq_mask                        :1; /*[1], RW, 1'h0, This bit mask keypad irq generated by event1 (all keys release event). */
        uint32_t  kp_itv_irq_mask                         :1; /*[2], RW, 1'h0, This bit mask keypad irq generated by key pressed long time 
                                                          (generated each interval configured in kp_itv_time. */
        uint32_t  reserved0                               :29; /*[31:3], RO, 29'h0, */
    }b;
}keypad_kp_irq_mask_t;


//kp_irq_cause, offset:0x28
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  kp_evt0_irq_cause                       :1; /*[0], RO, 1'h0, keypad event0(key press or key release event, not including all keys release which is event1) IRQ cause.*/
        uint32_t  kp_evt1_irq_cause                       :1; /*[1], RO, 1'h0, keypad event1(all keys release event) IRQ cause*/
        uint32_t  kp_itv_irq_cause                        :1; /*[2], RO, 1'h0, keypad interval irq cause. */
        uint32_t  reserved1                               :13; /*[15:3], RO, 13'h0, */
        uint32_t  kp_evt0_irq_status                      :1; /*[16], RO, 1'h0, keypad event0(key press or key release event, not including all keys release which is event1) irq status. */
        uint32_t  kp_evt1_irq_status                      :1; /*[17], RO, 1'h0, keypad event1(all keys release event) irq status.*/
        uint32_t  kp_itv_irq_status                       :1; /*[18], RO, 1'h0, keypad interval irq status. */
        uint32_t  reserved0                               :13; /*[31:19], RO, 13'h0, */
    }b;
}keypad_kp_irq_cause_t;


//kp_irq_clr, offset:0x2c
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  keypad_irq_clr                          :1; /*[0], W1S, 1'h0, Write '1' to this bit clears key IRQ.*/
        uint32_t  reserved0                               :31; /*[31:1], RO, 31'h0, */
    }b;
}keypad_kp_irq_clr_t;

typedef struct
{
    volatile    keypad_kp_data0_t                       kp_data0;
    volatile    keypad_kp_data1_t                       kp_data1;
    volatile    keypad_kp_data2_t                       kp_data2;
    volatile    keypad_kp_data3_t                       kp_data3;
    volatile    keypad_kp_data4_t                       kp_data4;
    volatile    keypad_kp_data5_t                       kp_data5;
    volatile    keypad_kp_status_t                      kp_status;
    volatile    keypad_kp_ctrl0_t                       kp_ctrl0;
    volatile    keypad_kp_ctrl1_t                       kp_ctrl1;
    volatile    keypad_kp_irq_mask_t                    kp_irq_mask;
    volatile    keypad_kp_irq_cause_t                   kp_irq_cause;
    volatile    keypad_kp_irq_clr_t                     kp_irq_clr;
}hwp_keypad_t;

#endif
