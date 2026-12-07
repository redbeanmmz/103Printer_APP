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
 * @file     _reg_audio_codec.h
 *
 * @brief    -
 *
 *****************************************************************************
 */

#ifndef __REG_AUDIO_CODEC_H__
#define __REG_AUDIO_CODEC_H__



//MACROS of register audio_function_id
#define AUDIO_CODEC_AUDIO_FUNCTION_ID_FID_MASK                                (0xFFFFUL)
#define AUDIO_CODEC_AUDIO_FUNCTION_ID_FID(N)                                  (((N)<<0)&0xFFFFUL)


//MACROS of register sys_cfg
#define AUDIO_CODEC_SYS_CFG_SOFT_RESETN                                       (1<<0)


//MACROS of register adc_cfg1
#define AUDIO_CODEC_ADC_CFG1_ADC_HPF_BYPASS                                   (1<<29)
#define AUDIO_CODEC_ADC_CFG1_ADC_LPF_BYPASS                                   (1<<28)
#define AUDIO_CODEC_ADC_CFG1_ADC_HPF_BW_CT_MASK                               (0xF000000UL)
#define AUDIO_CODEC_ADC_CFG1_ADC_HPF_BW_CT(N)                                 (((N)<<24)&0xF000000UL)
#define AUDIO_CODEC_ADC_CFG1_ADC_VOLUME_L_MASK                                (0xF00000UL)
#define AUDIO_CODEC_ADC_CFG1_ADC_VOLUME_L(N)                                  (((N)<<20)&0xF00000UL)
#define AUDIO_CODEC_ADC_CFG1_ADC_OSR_SEL_MASK                                 (0xE000UL)
#define AUDIO_CODEC_ADC_CFG1_ADC_OSR_SEL(N)                                   (((N)<<13)&0xE000UL)
#define AUDIO_CODEC_ADC_CFG1_ADC_L_EN                                         (1<<12)
#define AUDIO_CODEC_ADC_CFG1_ADC_LR_SWITCH                                    (1<<10)
#define AUDIO_CODEC_ADC_CFG1_ADC_DIG_SEL                                      (1<<9)
#define AUDIO_CODEC_ADC_CFG1_ANA_ADC_CLK_INV                                  (1<<8)


//MACROS of register adc_cfg3
#define AUDIO_CODEC_ADC_CFG3_ADC_DC_CAL_L_MASK                                (0xFFFF0000UL)
#define AUDIO_CODEC_ADC_CFG3_ADC_DC_CAL_L(N)                                  (((N)<<16)&0xFFFF0000UL)


//MACROS of register test_ctrl
#define AUDIO_CODEC_TEST_CTRL_TPORTS_ALIGN_HI                                 (1<<7)
#define AUDIO_CODEC_TEST_CTRL_TPORTS_OUT_SEL_MASK                             (0x60UL)
#define AUDIO_CODEC_TEST_CTRL_TPORTS_OUT_SEL(N)                               (((N)<<5)&0x60UL)
#define AUDIO_CODEC_TEST_CTRL_TPORTS_EN                                       (1<<4)
#define AUDIO_CODEC_TEST_CTRL_TPORTS_SEL_MASK                                 (0xFUL)
#define AUDIO_CODEC_TEST_CTRL_TPORTS_SEL(N)                                   (((N)<<0)&0xFUL)


//MACROS of register test_port
#define AUDIO_CODEC_TEST_PORT_TPORTS_MASK                                     (0xFFFFFFFFUL)
#define AUDIO_CODEC_TEST_PORT_TPORTS(N)                                       (((N)<<0)&0xFFFFFFFFUL)


//MACROS of register fifo_cfg
#define AUDIO_CODEC_FIFO_CFG_AUDIO_FIFO_CNT_MASK                              (0xE0UL)
#define AUDIO_CODEC_FIFO_CFG_AUDIO_FIFO_CNT(N)                                (((N)<<5)&0xE0UL)
#define AUDIO_CODEC_FIFO_CFG_AUDIO_FIFO_UF                                    (1<<4)
#define AUDIO_CODEC_FIFO_CFG_AUDIO_FIFO_OF                                    (1<<3)
#define AUDIO_CODEC_FIFO_CFG_AUDIO_FIFO_FUL                                   (1<<2)
#define AUDIO_CODEC_FIFO_CFG_AUDIO_FIFO_EMP                                   (1<<1)
#define AUDIO_CODEC_FIFO_CFG_AUDIO_FIFO_CLR                                   (1<<0)


//MACROS of register nbrssi_cfg
#define AUDIO_CODEC_NBRSSI_CFG_NBRSSI_UNDERSHOT_IRQ_ISR                       (1<<28)
#define AUDIO_CODEC_NBRSSI_CFG_NBRSSI_OVERSHOT_IRQ_ISR                        (1<<27)
#define AUDIO_CODEC_NBRSSI_CFG_NBRSSI_DONE_IRQ_ISR                            (1<<26)
#define AUDIO_CODEC_NBRSSI_CFG_NBRSSI_UNDERSHOT_IRQ_ICR                       (1<<25)
#define AUDIO_CODEC_NBRSSI_CFG_NBRSSI_OVERSHOT_IRQ_ICR                        (1<<24)
#define AUDIO_CODEC_NBRSSI_CFG_NBRSSI_DONE_IRQ_ICR                            (1<<23)
#define AUDIO_CODEC_NBRSSI_CFG_NBRSSI_UNDERSHOT_IRQ_MASK                      (1<<22)
#define AUDIO_CODEC_NBRSSI_CFG_NBRSSI_OVERSHOT_IRQ_MASK                       (1<<21)
#define AUDIO_CODEC_NBRSSI_CFG_NBRSSI_DONE_IRQ_MASK                           (1<<20)
#define AUDIO_CODEC_NBRSSI_CFG_NBRSSI_WIN_SIZE_MASK                           (0xF0000UL)
#define AUDIO_CODEC_NBRSSI_CFG_NBRSSI_WIN_SIZE(N)                             (((N)<<16)&0xF0000UL)
#define AUDIO_CODEC_NBRSSI_CFG_NBRSSI_AUTO_START_DELAY_MASK                   (0xFFF0UL)
#define AUDIO_CODEC_NBRSSI_CFG_NBRSSI_AUTO_START_DELAY(N)                     (((N)<<4)&0xFFF0UL)
#define AUDIO_CODEC_NBRSSI_CFG_NBRSSI_USE_LIN_TH                              (1<<2)
#define AUDIO_CODEC_NBRSSI_CFG_NBRSSI_AUTO                                    (1<<1)
#define AUDIO_CODEC_NBRSSI_CFG_NBRSSI_RT                                      (1<<0)


//MACROS of register nbrssi_ctrl
#define AUDIO_CODEC_NBRSSI_CTRL_NBRSSI_MANUAL_START                           (1<<1)
#define AUDIO_CODEC_NBRSSI_CTRL_NBRSSI_ENA                                    (1<<0)


//MACROS of register nbrssi_linth
#define AUDIO_CODEC_NBRSSI_LINTH_NBRSSI_MAX_LIN_MASK                          (0xFFFF0000UL)
#define AUDIO_CODEC_NBRSSI_LINTH_NBRSSI_MAX_LIN(N)                            (((N)<<16)&0xFFFF0000UL)
#define AUDIO_CODEC_NBRSSI_LINTH_NBRSSI_MIN_LIN_MASK                          (0xFFFFUL)
#define AUDIO_CODEC_NBRSSI_LINTH_NBRSSI_MIN_LIN(N)                            (((N)<<0)&0xFFFFUL)


//MACROS of register nbrssi_logth
#define AUDIO_CODEC_NBRSSI_LOGTH_NBRSSI_MAX_LOG_MASK                          (0xFFF0000UL)
#define AUDIO_CODEC_NBRSSI_LOGTH_NBRSSI_MAX_LOG(N)                            (((N)<<16)&0xFFF0000UL)
#define AUDIO_CODEC_NBRSSI_LOGTH_NBRSSI_MIN_LOG_MASK                          (0xFFFUL)
#define AUDIO_CODEC_NBRSSI_LOGTH_NBRSSI_MIN_LOG(N)                            (((N)<<0)&0xFFFUL)


//MACROS of register nbrssi_value
#define AUDIO_CODEC_NBRSSI_VALUE_NBRSSI_LOG_RB_MASK                           (0xFFF0000UL)
#define AUDIO_CODEC_NBRSSI_VALUE_NBRSSI_LOG_RB(N)                             (((N)<<16)&0xFFF0000UL)
#define AUDIO_CODEC_NBRSSI_VALUE_NBRSSI_LIN_RB_MASK                           (0xFFFFUL)
#define AUDIO_CODEC_NBRSSI_VALUE_NBRSSI_LIN_RB(N)                             (((N)<<0)&0xFFFFUL)



//audio_function_id, offset:0x0
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  fid                                     :16; /*[15:0], RO, 16'hCDEC, Function ID*/
        uint32_t  reserved0                               :16; /*[31:16], RO, 16'h0, RESERVED*/
    }b;
}audio_codec_audio_function_id_t;


//sys_cfg, offset:0x4
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  soft_resetn                             :1; /*[0], RW, 1'h1, software reset. Active low.*/
        uint32_t  reserved0                               :31; /*[31:1], RO, 31'h0, RESERVED*/
    }b;
}audio_codec_sys_cfg_t;


//adc_cfg1, offset:0x8
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  reserved3                               :8; /*[7:0], RO, 8'h0, RESERVED*/
        uint32_t  ana_adc_clk_inv                         :1; /*[8], RW, 1'h0, Analog ADC Clock Inverter
                                                          1: ADC clock inverted*/
        uint32_t  adc_dig_sel                             :1; /*[9], RW, 1'h0, select dig mic input for adc path
                                                          1:: select digital mic input*/
        uint32_t  adc_lr_switch                           :1; /*[10], RW, 1'h0, switch L/R channel signal*/
        uint32_t  reserved2                               :1; /*[11], RO, 1'h0, */
        uint32_t  adc_l_en                                :1; /*[12], RW, 1'h0, enable adc left channel*/
        uint32_t  adc_osr_sel                             :3; /*[15:13], RW, 3'h0, ADC OSR Select
                                                          3'h0:: 125
                                                          3'h1:: 250
                                                          3'h2:: 375
                                                          3'h3:: 500
                                                          3'h4:: 750
                                                          3'h5:: 1000
                                                          3'h6:: 50
                                                          others: reserved*/
        uint32_t  reserved1                               :4; /*[19:16], RO, 4'h0, RESERVED*/
        uint32_t  adc_volume_l                            :4; /*[23:20], RW, 4'h7, adc volume of left channel
                                                          4'h0: disabled option, leads to all 0s output.
                                                          4'h1: -12db
                                                          ..
                                                          4'hE: 14db
                                                          4'hF: 16db*/
        uint32_t  adc_hpf_bw_ct                           :4; /*[27:24], RW, 4'h7, ADC HPF bandwith control*/
        uint32_t  adc_lpf_bypass                          :1; /*[28], RW, 1'h1, ADC LPF Bypass*/
        uint32_t  adc_hpf_bypass                          :1; /*[29], RW, 1'h1, ADC HPF Bypass*/
        uint32_t  reserved0                               :2; /*[31:30], RO, 2'h0, RESERVED*/
    }b;
}audio_codec_adc_cfg1_t;


//adc_cfg3, offset:0xc
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  reserved0                               :16; /*[15:0], RO, 16'h0, RESERVED*/
        uint32_t  adc_dc_cal_l                            :16; /*[31:16], RW, 16'h0, adc DC calibration value of left channel. S16.15*/
    }b;
}audio_codec_adc_cfg3_t;


//test_ctrl, offset:0x10
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  tports_sel                              :4; /*[3:0], RW, 4'h0, Test Ports Selection
                                                          0-7: adc l channel
                                                          8-15: adc r channel*/
        uint32_t  tports_en                               :1; /*[4], RW, 1'h0, Test Ports Enable*/
        uint32_t  tports_out_sel                          :2; /*[6:5], RW, 2'h0, select the data byte to debug io:
                                                          11: output [31:24] of tports
                                                          10: output [23:16] of tports
                                                          01: output [15:8] of tports
                                                          00: output [7:0] of tports*/
        uint32_t  tports_align_hi                         :1; /*[7], RW, 1'h0, only used for adc mapped data's selection from the complete 13 bits: 1, selected 8-bit msb data; 0, selected 8-bit lsb data.*/
        uint32_t  reserved0                               :24; /*[31:8], RO, 24'h0, RESERVED*/
    }b;
}audio_codec_test_ctrl_t;


//test_port, offset:0x14
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  tports                                  :32; /*[31:0], RO, 32'h0, Test Ports*/
    }b;
}audio_codec_test_port_t;


//fifo_cfg, offset:0x18
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  audio_fifo_clr                          :1; /*[0], W1S, 1'h0, set to clear fifo; always read out 0.*/
        uint32_t  audio_fifo_emp                          :1; /*[1], RO, 1'h1, audio fifo empty status.*/
        uint32_t  audio_fifo_ful                          :1; /*[2], RO, 1'h0, audio fifo full status.*/
        uint32_t  audio_fifo_of                           :1; /*[3], RO, 1'h0, audio fifo overflow status*/
        uint32_t  audio_fifo_uf                           :1; /*[4], RO, 1'h0, audio fifo underflow status*/
        uint32_t  audio_fifo_cnt                          :3; /*[7:5], RO, 3'h0, data count left to be read.*/
        uint32_t  reserved0                               :24; /*[31:8], RO, 24'h0, RESERVED*/
    }b;
}audio_codec_fifo_cfg_t;


//nbrssi_cfg, offset:0x1c
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  nbrssi_rt                               :1; /*[0], RW, 1'h0, enable real time rssi mode, high active*/
        uint32_t  nbrssi_auto                             :1; /*[1], RW, 1'h1, nbrssi auto mode, high active. Begin to calculate rssi in auto mode nbrssi_start_delay samples after RX begins.*/
        uint32_t  nbrssi_use_lin_th                       :1; /*[2], RW, 1'h0, use linear nbrssi threshold to compare and generate corresponding interrupts. 1, use linear threshold in nbrssi_linth; 0, use log threshold in nbrssi_logth.*/
        uint32_t  reserved1                               :1; /*[3], RO, 1'h0, */
        uint32_t  nbrssi_auto_start_delay                 :12; /*[15:4], RW, 12'h0, sample delay from rx to start nbrssi calculation. 0~4095 samples*/
        uint32_t  nbrssi_win_size                         :4; /*[19:16], RW, 4'h0, sample number for rssi averaging: 2^nbrssi_win_size. */
        uint32_t  nbrssi_done_irq_mask                    :1; /*[20], RW, 1'h0, 1: enable*/
        uint32_t  nbrssi_overshot_irq_mask                :1; /*[21], RW, 1'h0, 1: enable*/
        uint32_t  nbrssi_undershot_irq_mask               :1; /*[22], RW, 1'h0, 1: enable*/
        uint32_t  nbrssi_done_irq_icr                     :1; /*[23], W1S, 1'h0, */
        uint32_t  nbrssi_overshot_irq_icr                 :1; /*[24], W1S, 1'h0, */
        uint32_t  nbrssi_undershot_irq_icr                :1; /*[25], W1S, 1'h0, */
        uint32_t  nbrssi_done_irq_isr                     :1; /*[26], RO, 1'h0, */
        uint32_t  nbrssi_overshot_irq_isr                 :1; /*[27], RO, 1'h0, */
        uint32_t  nbrssi_undershot_irq_isr                :1; /*[28], RO, 1'h0, */
        uint32_t  reserved0                               :3; /*[31:29], RO, 3'h0, RESERVED*/
    }b;
}audio_codec_nbrssi_cfg_t;


//nbrssi_ctrl, offset:0x20
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  nbrssi_ena                              :1; /*[0], RW, 1'h0, nbrssi enable signal, high active. Set it after other nbrssi configuration registers set up.*/
        uint32_t  nbrssi_manual_start                     :1; /*[1], W1S, 1'h0, manual nbrssi start signal, only valid when nbrssi_auto set to 0. set it after nbrssi_ena set.*/
        uint32_t  reserved0                               :30; /*[31:2], RO, 30'h0, RESERVED*/
    }b;
}audio_codec_nbrssi_ctrl_t;


//nbrssi_linth, offset:0x24
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  nbrssi_min_lin                          :16; /*[15:0], RW, 16'h0, mininum threshold of nbrssi as linear number*/
        uint32_t  nbrssi_max_lin                          :16; /*[31:16], RW, 16'hffff, maximum threshold of nbrssi as linear number*/
    }b;
}audio_codec_nbrssi_linth_t;


//nbrssi_logth, offset:0x28
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  nbrssi_min_log                          :12; /*[11:0], RW, 12'h0, mininum threshold of nbrssi as db number, 5 fraction bits.*/
        uint32_t  reserved1                               :4; /*[15:12], RO, 4'h0, RESERVED*/
        uint32_t  nbrssi_max_log                          :12; /*[27:16], RW, 12'hfff, maximum threshold of nbrssi as db number, 5 fraction bits.*/
        uint32_t  reserved0                               :4; /*[31:28], RO, 4'h0, RESERVED*/
    }b;
}audio_codec_nbrssi_logth_t;


//nbrssi_value, offset:0x2c
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  nbrssi_lin_rb                           :16; /*[15:0], RO, 16'h0, nbrssi readback value as linear number*/
        uint32_t  nbrssi_log_rb                           :12; /*[27:16], RO, 12'h0, nbrssi readback value as 20log number (db), 5 fraction bits.*/
        uint32_t  reserved0                               :4; /*[31:28], RO, 4'h0, RESERVED*/
    }b;
}audio_codec_nbrssi_value_t;

typedef struct
{
    volatile    audio_codec_audio_function_id_t         audio_function_id;
    volatile    audio_codec_sys_cfg_t                   sys_cfg;
    volatile    audio_codec_adc_cfg1_t                  adc_cfg1;
    volatile    audio_codec_adc_cfg3_t                  adc_cfg3;
    volatile    audio_codec_test_ctrl_t                 test_ctrl;
    volatile    audio_codec_test_port_t                 test_port;
    volatile    audio_codec_fifo_cfg_t                  fifo_cfg;
    volatile    audio_codec_nbrssi_cfg_t                nbrssi_cfg;
    volatile    audio_codec_nbrssi_ctrl_t               nbrssi_ctrl;
    volatile    audio_codec_nbrssi_linth_t              nbrssi_linth;
    volatile    audio_codec_nbrssi_logth_t              nbrssi_logth;
    volatile    audio_codec_nbrssi_value_t              nbrssi_value;
}hwp_audio_codec_t;

#endif
