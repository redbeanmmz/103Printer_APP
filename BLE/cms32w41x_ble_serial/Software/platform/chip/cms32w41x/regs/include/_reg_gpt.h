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
 * @file     _reg_gpt.h
 *
 * @brief    -
 *
 *****************************************************************************
 */

#ifndef __REG_GPT_H__
#define __REG_GPT_H__



//MACROS of register id
#define GPT_ID_MAJOR_MASK                                                     (0xF0UL)
#define GPT_ID_MAJOR(N)                                                       (((N)<<4)&0xF0UL)
#define GPT_ID_MINOR_MASK                                                     (0xFUL)
#define GPT_ID_MINOR(N)                                                       (((N)<<0)&0xFUL)


//MACROS of register clk_ctrl
#define GPT_CLK_CTRL_DIV_LD                                                   (1<<24)
#define GPT_CLK_CTRL_PREDIV_LD                                                (1<<23)
#define GPT_CLK_CTRL_INVERT                                                   (1<<22)
#define GPT_CLK_CTRL_GATE                                                     (1<<21)
#define GPT_CLK_CTRL_SEL_MASK                                                 (0x180000UL)
#define GPT_CLK_CTRL_SEL(N)                                                   (((N)<<19)&0x180000UL)
#define GPT_CLK_CTRL_DIV_MASK                                                 (0x70000UL)
#define GPT_CLK_CTRL_DIV(N)                                                   (((N)<<16)&0x70000UL)
#define GPT_CLK_CTRL_PREDIV_MASK                                              (0xFFFFUL)
#define GPT_CLK_CTRL_PREDIV(N)                                                (((N)<<0)&0xFFFFUL)


//MACROS of register cnt_ctrl
#define GPT_CNT_CTRL_CHTRIG_RESET_CNT_EN_MASK                                 (0x3F0000UL)
#define GPT_CNT_CTRL_CHTRIG_RESET_CNT_EN(N)                                   (((N)<<16)&0x3F0000UL)
#define GPT_CNT_CTRL_RUN_MODE_MASK                                            (0xCUL)
#define GPT_CNT_CTRL_RUN_MODE(N)                                              (((N)<<2)&0xCUL)
#define GPT_CNT_CTRL_CNT_MODE_MASK                                            (0x3UL)
#define GPT_CNT_CTRL_CNT_MODE(N)                                              (((N)<<0)&0x3UL)


//MACROS of register reload_up
#define GPT_RELOAD_UP_CFG_MASK                                                (0xFFFFFFFFUL)
#define GPT_RELOAD_UP_CFG(N)                                                  (((N)<<0)&0xFFFFFFFFUL)


//MACROS of register current
#define GPT_CURRENT_CNT_MASK                                                  (0xFFFFFFFFUL)
#define GPT_CURRENT_CNT(N)                                                    (((N)<<0)&0xFFFFFFFFUL)


//MACROS of register cnt_en
#define GPT_CNT_EN_RESET                                                      (1<<2)
#define GPT_CNT_EN_STOP                                                       (1<<1)
#define GPT_CNT_EN_START                                                      (1<<0)


//MACROS of register dma_ctrl
#define GPT_DMA_CTRL_REQ_EN_MASK                                              (0x3FUL)
#define GPT_DMA_CTRL_REQ_EN(N)                                                (((N)<<0)&0x3FUL)


//MACROS of register imr
#define GPT_IMR_CH_CAPTURE_OVER_WR_MASK                                       (0x3F00UL)
#define GPT_IMR_CH_CAPTURE_OVER_WR(N)                                         (((N)<<8)&0x3F00UL)
#define GPT_IMR_CH_CAPTURE_MASK                                               (0xFCUL)
#define GPT_IMR_CH_CAPTURE(N)                                                 (((N)<<2)&0xFCUL)
#define GPT_IMR_CNT_UNDERFLOW                                                 (1<<1)
#define GPT_IMR_CNT_OVERFLOW                                                  (1<<0)


//MACROS of register isr
#define GPT_ISR_CH_CAPTURE_OVER_WR_MASK                                       (0x3F00UL)
#define GPT_ISR_CH_CAPTURE_OVER_WR(N)                                         (((N)<<8)&0x3F00UL)
#define GPT_ISR_CH_CAPTURE_MASK                                               (0xFCUL)
#define GPT_ISR_CH_CAPTURE(N)                                                 (((N)<<2)&0xFCUL)
#define GPT_ISR_CNT_UNDERFLOW                                                 (1<<1)
#define GPT_ISR_CNT_OVERFLOW                                                  (1<<0)


//MACROS of register irsr
#define GPT_IRSR_CH_CAPTURE_OVER_WR_MASK                                      (0x3F00UL)
#define GPT_IRSR_CH_CAPTURE_OVER_WR(N)                                        (((N)<<8)&0x3F00UL)
#define GPT_IRSR_CH_CAPTURE_MASK                                              (0xFCUL)
#define GPT_IRSR_CH_CAPTURE(N)                                                (((N)<<2)&0xFCUL)
#define GPT_IRSR_CNT_UNDERFLOW                                                (1<<1)
#define GPT_IRSR_CNT_OVERFLOW                                                 (1<<0)


//MACROS of register icr
#define GPT_ICR_CH_CAPTURE_OVER_WR_MASK                                       (0x3F00UL)
#define GPT_ICR_CH_CAPTURE_OVER_WR(N)                                         (((N)<<8)&0x3F00UL)
#define GPT_ICR_CH_CAPTURE_MASK                                               (0xFCUL)
#define GPT_ICR_CH_CAPTURE(N)                                                 (((N)<<2)&0xFCUL)
#define GPT_ICR_CNT_UNDERFLOW                                                 (1<<1)
#define GPT_ICR_CNT_OVERFLOW                                                  (1<<0)


//MACROS of register ch0_ctrl
#define GPT_CH0_CTRL_ADC_DLY_MASK                                             (0xFFFF0000UL)
#define GPT_CH0_CTRL_ADC_DLY(N)                                               (((N)<<16)&0xFFFF0000UL)
#define GPT_CH0_CTRL_CLK_CNT_GATE                                             (1<<14)
#define GPT_CH0_CTRL_CLK_SAMPLE_GATE                                          (1<<13)
#define GPT_CH0_CTRL_CAPTURE_FILT_THR_MASK                                    (0x1C00UL)
#define GPT_CH0_CTRL_CAPTURE_FILT_THR(N)                                      (((N)<<10)&0x1C00UL)
#define GPT_CH0_CTRL_OUT_MODE                                                 (1<<9)
#define GPT_CH0_CTRL_CAPTURE_EDGEA_MASK                                       (0x60UL)
#define GPT_CH0_CTRL_CAPTURE_EDGEA(N)                                         (((N)<<5)&0x60UL)
#define GPT_CH0_CTRL_CAPTURE_SRC                                              (1<<4)
#define GPT_CH0_CTRL_POLARITY                                                 (1<<3)
#define GPT_CH0_CTRL_OPERATION_MASK                                           (0x7UL)
#define GPT_CH0_CTRL_OPERATION(N)                                             (((N)<<0)&0x7UL)


//MACROS of register ch0_match_0
#define GPT_CH0_MATCH_0_THR_MASK                                              (0xFFFFFFFFUL)
#define GPT_CH0_MATCH_0_THR(N)                                                (((N)<<0)&0xFFFFFFFFUL)


//MACROS of register ch0_match_1
#define GPT_CH0_MATCH_1_THR_MASK                                              (0xFFFFFFFFUL)
#define GPT_CH0_MATCH_1_THR(N)                                                (((N)<<0)&0xFFFFFFFFUL)


//MACROS of register ch0_soft_trigger
#define GPT_CH0_SOFT_TRIGGER_EN                                               (1<<0)


//MACROS of register ch0_en
#define GPT_CH0_EN_STOP                                                       (1<<1)
#define GPT_CH0_EN_START                                                      (1<<0)


//id, offset:0x0
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  minor                                   :4; /*[3:0], RO, 4'h0, minor id value*/
        uint32_t  major                                   :4; /*[7:4], RO, 4'h1, major id value*/
        uint32_t  reserved0                               :24; /*[31:8], RO, 24'h0, reserved*/
    }b;
}gpt_id_t;


//clk_ctrl, offset:0x4
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  prediv                                  :16; /*[15:0], RW, 16'h7, pre divider, fpre = clk_s/(pre+1)*/
        uint32_t  div                                     :3; /*[18:16], RW, 3'h0, count clock = fpre/2^div*/
        uint32_t  sel                                     :2; /*[20:19], RW, 2'h0, [0]:clock select from clk0 and clk1;sel[1]:set pclk as counter clock*/
        uint32_t  gate                                    :1; /*[21], RW, 1'h0, counter clock gate enable*/
        uint32_t  invert                                  :1; /*[22], RW, 1'h0, the slected clock invert*/
        uint32_t  prediv_ld                               :1; /*[23], W1S, 1'b0, pre divider load enable*/
        uint32_t  div_ld                                  :1; /*[24], W1S, 1'b0, divider load enable*/
        uint32_t  reserved0                               :7; /*[31:25], RO, 7'h0, reserved*/
    }b;
}gpt_clk_ctrl_t;


//cnt_ctrl, offset:0x8
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  cnt_mode                                :2; /*[1:0], RW, 2'h0, count direction, up(0), down(1), up/down(2)*/
        uint32_t  run_mode                                :2; /*[3:2], RW, 2'h0, wrap mode, single(0)/repeat(1)/freerun(2)/keepgo(3)*/
        uint32_t  reserved1                               :12; /*[15:4], RO, 12'h0, reserved*/
        uint32_t  chtrig_reset_cnt_en                     :6; /*[21:16], RW, 6'h0, enable channel trigger reset counter enable, or when chx works as one pulse counter, it will enable trigger of chx to increase counter*/
        uint32_t  reserved0                               :10; /*[31:22], RO, 10'h0, reserved*/
    }b;
}gpt_cnt_ctrl_t;


//reload_up, offset:0xc
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  cfg                                     :32; /*[31:0], RW, 32'hFFFFFFFF, reload value*/
    }b;
}gpt_reload_up_t;


//current, offset:0x10
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  cnt                                     :32; /*[31:0], RO, 32'h0, current counter value*/
    }b;
}gpt_current_t;


//cnt_en, offset:0x14
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  start                                   :1; /*[0], W1S, 1'h0, timer start*/
        uint32_t  stop                                    :1; /*[1], W1S, 1'h0, timer stop*/
        uint32_t  reset                                   :1; /*[2], W1S, 1'h0, timer reset*/
        uint32_t  reserved0                               :29; /*[31:3], RO, 29'h0, reserved*/
    }b;
}gpt_cnt_en_t;


//dma_ctrl, offset:0x18
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  req_en                                  :6; /*[5:0], RW, 6'h0, dma request enable*/
        uint32_t  reserved0                               :26; /*[31:6], RO, 26'h0, reserved*/
    }b;
}gpt_dma_ctrl_t;


//imr, offset:0x1c
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  cnt_overflow                            :1; /*[0], RW, 1'h0, counter overflow mask*/
        uint32_t  cnt_underflow                           :1; /*[1], RW, 1'h0, counter underflow mask*/
        uint32_t  ch_capture                              :6; /*[7:2], RW, 6'h0, ch5 ~ch0 input capture  mask*/
        uint32_t  ch_capture_over_wr                      :6; /*[13:8], RW, 6'h0, ch5 ~ ch0 over write mask*/
        uint32_t  reserved0                               :18; /*[31:14], RO, 18'h0, */
    }b;
}gpt_imr_t;


//isr, offset:0x20
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  cnt_overflow                            :1; /*[0], RO, 1'h0, counter overflow interrupt status*/
        uint32_t  cnt_underflow                           :1; /*[1], RO, 1'h0, counter underflow interrupt status*/
        uint32_t  ch_capture                              :6; /*[7:2], RO, 6'h0, ch5 ~ch0 input capture  status*/
        uint32_t  ch_capture_over_wr                      :6; /*[13:8], RO, 6'h0, ch5 ~ch0 over write status*/
        uint32_t  reserved0                               :18; /*[31:14], RO, 18'h0, */
    }b;
}gpt_isr_t;


//irsr, offset:0x24
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  cnt_overflow                            :1; /*[0], RO, 1'h0, counter overflow interrupt status*/
        uint32_t  cnt_underflow                           :1; /*[1], RO, 1'h0, counter underflow interrupt status*/
        uint32_t  ch_capture                              :6; /*[7:2], RO, 6'h0, ch5 ~ch0 input capture  raw status*/
        uint32_t  ch_capture_over_wr                      :6; /*[13:8], RO, 6'h0, ch5 ~ch0 over write raw status*/
        uint32_t  reserved0                               :18; /*[31:14], RO, 18'h0, */
    }b;
}gpt_irsr_t;


//icr, offset:0x28
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  cnt_overflow                            :1; /*[0], W1S, 1'h0, counter overflow interrupt clear*/
        uint32_t  cnt_underflow                           :1; /*[1], W1S, 1'h0, counter underflow interrupt clear*/
        uint32_t  ch_capture                              :6; /*[7:2], W1S, 6'h0, ch5 ~ ch0 input capture  clear*/
        uint32_t  ch_capture_over_wr                      :6; /*[13:8], W1S, 6'h0, ch5 ~ ch0 over write clear*/
        uint32_t  reserved0                               :18; /*[31:14], RO, 18'h0, */
    }b;
}gpt_icr_t;


//ch0_ctrl, offset:0x30
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  operation                               :3; /*[2:0], RW, 3'h0, 3'h0: input capture time;

                                                          3'h1: input capture count;

                                                          3'h2: one-pulse;

                                                          3'h3: pwm;

                                                          3'h4: ADC trigger;*/
        uint32_t  polarity                                :1; /*[3], RW, 1'h0, the output wave polarity*/
        uint32_t  capture_src                             :1; /*[4], RW, 1'h0, external capure trigger, or software capture trigger*/
        uint32_t  capture_edgea                           :2; /*[6:5], RW, 2'h0, rising edge, or falling edge, or both edges*/
        uint32_t  reserved1                               :2; /*[8:7], RO, 2'h0, reserved, not be used.*/
        uint32_t  out_mode                                :1; /*[9], RW, 1'h0, central align(0) or edge align(1) when operation is pwm;

                                                          pulse mode(0) or pulse mode(1) when operation is one pulse mode;*/
        uint32_t  capture_filt_thr                        :3; /*[12:10], RW, 3'h0, filter threshold, to filter glitch, when the level counter is smaller than the value, it will be considered as a glitch.*/
        uint32_t  clk_sample_gate                         :1; /*[13], RW, 1'h0, the fast sampel clock gating enable*/
        uint32_t  clk_cnt_gate                            :1; /*[14], RW, 1'h0, the counter clock gating enable*/
        uint32_t  reserved0                               :1; /*[15], RO, 1'h0, reserved*/
        uint32_t  adc_dly                                 :16; /*[31:16], RW, 16'h0, ADC delay value*/
    }b;
}gpt_ch0_ctrl_t;


//ch0_match_0, offset:0x34
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  thr                                     :32; /*[31:0], RO, 32'h0, actually, this is a RW type register, here RO is only for RTL coding. Please pay attention.*/
    }b;
}gpt_ch0_match_0_t;


//ch0_match_1, offset:0x38
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  thr                                     :32; /*[31:0], RW, 32'h0, threshold value 1*/
    }b;
}gpt_ch0_match_1_t;


//ch0_soft_trigger, offset:0x3c
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  en                                      :1; /*[0], W1S, 1'h0, pulse, it will be toggled to 0 automatically.*/
        uint32_t  reserved0                               :31; /*[31:1], RO, 31'h0, reserved*/
    }b;
}gpt_ch0_soft_trigger_t;


//ch0_en, offset:0x40
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  start                                   :1; /*[0], W1S, 1'h0, to start chx operation, read the current ch work status*/
        uint32_t  stop                                    :1; /*[1], W1S, 1'h0, to stop chx operation, read the current ch work status*/
        uint32_t  reserved0                               :30; /*[31:2], RO, 30'h0, reserved*/
    }b;
}gpt_ch0_en_t;


//shadow_sync, offset:0xf0
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  mode                                    :7; /*[6:0], RW, 7'h7F, 1'b1: update immediateyl, 1'b0: update at the period end point
                                                          [0]: ch0-match0/1 udpate mode;
                                                          [1]: ch1-match0/1 udpate mode;
                                                          [2]: ch2-match0/1 udpate mode;
                                                          [3]: ch3-match0/1 udpate mode;
                                                          [4]: ch4-match0/1 udpate mode;
                                                          [5]: ch5-match0/1 udpate mode;
                                                          [6]: reload udpate mode;*/
        uint32_t  reserved0                               :25; /*[31:7], RO, 25'h0, */
    }b;
}gpt_shadow_sync_t;


//shadow_load, offset:0xf4
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  active                                  :7; /*[6:0], W1S, 7'h0, load into shadow registers
                                                          [0]: ch0-match0/1 load active;
                                                          [1]: ch1-match0/1 load active;
                                                          [2]: ch2-match0/1 load active;
                                                          [3]: ch3-match0/1 load active;
                                                          [4]: ch4-match0/1 load active;
                                                          [5]: ch5-match0/1 load active;
                                                          [6]: reload load active;*/
        uint32_t  reserved0                               :25; /*[31:7], RO, 25'h0, */
    }b;
}gpt_shadow_load_t;



typedef struct
{
    volatile    gpt_ch0_ctrl_t                     ch0_ctrl;
    volatile    gpt_ch0_match_0_t                  ch0_match_0;
    volatile    gpt_ch0_match_1_t                  ch0_match_1;
    volatile    gpt_ch0_soft_trigger_t             ch0_soft_trigger;
    volatile    gpt_ch0_en_t                       ch0_en;
    volatile    uint32_t                           reserved[3];
}gpt_ch_cfg_t;


#define  HAL_GPT_MAX_CHN                          6


typedef struct
{
    volatile    gpt_id_t                                id;
    volatile    gpt_clk_ctrl_t                          clk_ctrl;
    volatile    gpt_cnt_ctrl_t                          cnt_ctrl;
    volatile    gpt_reload_up_t                         reload_up;
    volatile    gpt_current_t                           current;
    volatile    gpt_cnt_en_t                            cnt_en;
    volatile    gpt_dma_ctrl_t                          dma_ctrl;
    volatile    gpt_imr_t                               imr;
    volatile    gpt_isr_t                               isr;
    volatile    gpt_irsr_t                              irsr;
    volatile    gpt_icr_t                               icr;
    volatile    reg_rsvd_space_t                        reserved0;
    volatile    gpt_ch_cfg_t                            ch_cfg[HAL_GPT_MAX_CHN];
    volatile    gpt_shadow_sync_t                       shadow_sync;
    volatile    gpt_shadow_load_t                       shadow_load;
}hwp_gpt_t;

#endif
