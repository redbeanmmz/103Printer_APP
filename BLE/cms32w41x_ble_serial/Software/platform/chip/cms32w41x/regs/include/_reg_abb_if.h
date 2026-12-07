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
 * @file     _reg_abb_if.h
 *
 * @brief    -
 *
 *****************************************************************************
 */

#ifndef __REG_ABB_IF_H__
#define __REG_ABB_IF_H__



//MACROS of register codec_cfg
#define ABB_IF_CODEC_CFG_MIC_PGA_INBIAS2VCOM_EN_MASK                          (0xE0000UL)
#define ABB_IF_CODEC_CFG_MIC_PGA_INBIAS2VCOM_EN(N)                            (((N)<<17)&0xE0000UL)
#define ABB_IF_CODEC_CFG_PU_MIC_PGA                                           (1<<16)
#define ABB_IF_CODEC_CFG_MIC_INPUT_SEL_MASK                                   (0xF000UL)
#define ABB_IF_CODEC_CFG_MIC_INPUT_SEL(N)                                     (((N)<<12)&0xF000UL)
#define ABB_IF_CODEC_CFG_MIC_PGA_INBIAS_EN_MASK                               (0xF00UL)
#define ABB_IF_CODEC_CFG_MIC_PGA_INBIAS_EN(N)                                 (((N)<<8)&0xF00UL)
#define ABB_IF_CODEC_CFG_RESET_MIC_PGA                                        (1<<7)
#define ABB_IF_CODEC_CFG_MIC_PGA_CAP_MODE                                     (1<<6)
#define ABB_IF_CODEC_CFG_MIC_PGA_COM_SEL                                      (1<<5)
#define ABB_IF_CODEC_CFG_MIC_PGA_GAIN_BIT_MASK                                (0x1CUL)
#define ABB_IF_CODEC_CFG_MIC_PGA_GAIN_BIT(N)                                  (((N)<<2)&0x1CUL)
#define ABB_IF_CODEC_CFG_MIC_PGA_IBIT_MASK                                    (0x3UL)
#define ABB_IF_CODEC_CFG_MIC_PGA_IBIT(N)                                      (((N)<<0)&0x3UL)


//MACROS of register ivref_cfg
#define ABB_IF_IVREF_CFG_PU_IREF_GEN                                          (1<<13)
#define ABB_IF_IVREF_CFG_PU_IREFLN                                            (1<<12)
#define ABB_IF_IVREF_CFG_PU_VREFB                                             (1<<11)
#define ABB_IF_IVREF_CFG_PU_VREFC                                             (1<<10)
#define ABB_IF_IVREF_CFG_VREFC_IBIT_MASK                                      (0x300UL)
#define ABB_IF_IVREF_CFG_VREFC_IBIT(N)                                        (((N)<<8)&0x300UL)
#define ABB_IF_IVREF_CFG_VCOM_MODE_MASK                                       (0xE0UL)
#define ABB_IF_IVREF_CFG_VCOM_MODE(N)                                         (((N)<<5)&0xE0UL)
#define ABB_IF_IVREF_CFG_VCOMBUF_SEL_MASK                                     (0x1CUL)
#define ABB_IF_IVREF_CFG_VCOMBUF_SEL(N)                                       (((N)<<2)&0x1CUL)
#define ABB_IF_IVREF_CFG_VCOM_BIT_MASK                                        (0x3UL)
#define ABB_IF_IVREF_CFG_VCOM_BIT(N)                                          (((N)<<0)&0x3UL)


//MACROS of register calibration_ctrl
#define ABB_IF_CALIBRATION_CTRL_CAL_VREFC_EN_REG                              (1<<11)
#define ABB_IF_CALIBRATION_CTRL_CAL_VREFC_EN_DR                               (1<<10)
#define ABB_IF_CALIBRATION_CTRL_CAL_CODEC_EN_REG                              (1<<9)
#define ABB_IF_CALIBRATION_CTRL_CAL_CODEC_EN_DR                               (1<<8)
#define ABB_IF_CALIBRATION_CTRL_VREFC_CAL_BIT_REG_MASK                        (0xF0UL)
#define ABB_IF_CALIBRATION_CTRL_VREFC_CAL_BIT_REG(N)                          (((N)<<4)&0xF0UL)
#define ABB_IF_CALIBRATION_CTRL_VREFC_CAL_BIT_DR                              (1<<3)
#define ABB_IF_CALIBRATION_CTRL_CAL_CLK_INV                                   (1<<2)
#define ABB_IF_CALIBRATION_CTRL_VREFC_CAL_OUT_POLARITY                        (1<<1)
#define ABB_IF_CALIBRATION_CTRL_CALIBRATION_ENABLE                            (1<<0)


//MACROS of register calibration_status
#define ABB_IF_CALIBRATION_STATUS_CAL_VREFC_EN                                (1<<6)
#define ABB_IF_CALIBRATION_STATUS_CAL_CODEC_EN                                (1<<5)
#define ABB_IF_CALIBRATION_STATUS_VREFC_CAL_READY                             (1<<4)
#define ABB_IF_CALIBRATION_STATUS_VREFC_CAL_VALUE_MASK                        (0xFUL)
#define ABB_IF_CALIBRATION_STATUS_VREFC_CAL_VALUE(N)                          (((N)<<0)&0xFUL)



//codec_cfg, offset:0x0
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  mic_pga_ibit                            :2; /*[1:0], RW, 2'h2, adjust mic_pga current*/
        uint32_t  mic_pga_gain_bit                        :3; /*[4:2], RW, 3'h0, mic pga gain control bits:
                                                          000: 0dB
                                                          001: 6dB
                                                          010: 12dB
                                                          011: 18dB
                                                          100: 24dB
                                                          101: 30dB
                                                          110:36dB
                                                          111: 39dB*/
        uint32_t  mic_pga_com_sel                         :1; /*[5], RW, 1'h0, select vcom for mic_pga*/
        uint32_t  mic_pga_cap_mode                        :1; /*[6], RW, 1'h0, enable mic_pga cap mode*/
        uint32_t  reset_mic_pga                           :1; /*[7], RW, 1'h0, reset micpga*/
        uint32_t  mic_pga_inbias_en                       :4; /*[11:8], RW, 4'h0, enable mic_pga internal bias  */
        uint32_t  mic_input_sel                           :4; /*[15:12], RW, 4'h3, mic_pga input mode select*/
        uint32_t  pu_mic_pga                              :1; /*[16], RW, 1'h0, mic pga enable signal*/
        uint32_t  mic_pga_inbias2vcom_en                  :3; /*[19:17], RW, 3'h0, bias to vcom enable
                                                          <0> : vip
                                                          <1>:  vin
                                                          <2>:   vip_op & vin_op*/
        uint32_t  reserved0                               :12; /*[31:20], RO, 12'h0, */
    }b;
}abb_if_codec_cfg_t;


//ivref_cfg, offset:0x4
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  vcom_bit                                :2; /*[1:0], RW, 2'h1, voltage divider control bits*/
        uint32_t  vcombuf_sel                             :3; /*[4:2], RW, 3'h1, vcom reference mode sel
                                                          001:from vcom reference generator
                                                          010:from vcom buffer ouput, which controlled by DA_vcom_mode<2:0>
                                                          100:from vcom buffer input, which controlled by DA_vcom_mode<2:0>*/
        uint32_t  vcom_mode                               :3; /*[7:5], RW, 3'h0, vcom reference source sel
                                                          000:break out
                                                          001:from external bandgap
                                                          010:from voltage divider
                                                          100: from external bandgap*/
        uint32_t  vrefc_ibit                              :2; /*[9:8], RW, 2'h0, vcom reference output current control bits*/
        uint32_t  pu_vrefc                                :1; /*[10], RW, 1'h0, vcom reference generator enable signal*/
        uint32_t  pu_vrefb                                :1; /*[11], RW, 1'h0, reference buffer enable signal*/
        uint32_t  pu_irefln                               :1; /*[12], RW, 1'h0, low noise iref enable signal*/
        uint32_t  pu_iref_gen                             :1; /*[13], RW, 1'h0, local iref enable signal*/
        uint32_t  reserved0                               :18; /*[31:14], RO, 18'h0, */
    }b;
}abb_if_ivref_cfg_t;


//calibration_ctrl, offset:0x8
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  calibration_enable                      :1; /*[0], RW, 1'h0, start calibration*/
        uint32_t  vrefc_cal_out_polarity                  :1; /*[1], RW, 1'h1, vrefc calibration output polarity selection*/
        uint32_t  cal_clk_inv                             :1; /*[2], RW, 1'h0, invert calibration clock*/
        uint32_t  vrefc_cal_bit_dr                        :1; /*[3], RW, 1'h0, 1'b1: use vrefc_cal_bit_reg control

                                                          1'b0: use hardware calibration logic control*/
        uint32_t  vrefc_cal_bit_reg                       :4; /*[7:4], RW, 4'h5, vrefc calibration bits to be adjusted */
        uint32_t  cal_codec_en_dr                         :1; /*[8], RW, 1'h0, when set, DA_cal_codec_en = cal_codec_en; otherwise, DA_cal_codec_en comes from calibration FSM's control.*/
        uint32_t  cal_codec_en_reg                        :1; /*[9], RW, 1'h0, calibration function enable signal*/
        uint32_t  cal_vrefc_en_dr                         :1; /*[10], RW, 1'h0, when set, DA_cal_vrefc_en = cal_vrefc_en; otherwise, DA_cal_vrefc_en comes from calibration FSM's control.*/
        uint32_t  cal_vrefc_en_reg                        :1; /*[11], RW, 1'h0, vcom reference cal enable signal*/
        uint32_t  reserved0                               :20; /*[31:12], RO, 20'h0, */
    }b;
}abb_if_calibration_ctrl_t;


//calibration_status, offset:0xc
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  vrefc_cal_value                         :4; /*[3:0], RO, 4'h5, vrefc calibration output value*/
        uint32_t  vrefc_cal_ready                         :1; /*[4], RO, 1'h0, vrefc calibration ready*/
        uint32_t  cal_codec_en                            :1; /*[5], RO, 1'h0, codec calibration enable*/
        uint32_t  cal_vrefc_en                            :1; /*[6], RO, 1'h0, vrefc calibration enable*/
        uint32_t  reserved0                               :25; /*[31:7], RO, 25'h0, */
    }b;
}abb_if_calibration_status_t;

typedef struct
{
    volatile    abb_if_codec_cfg_t                      codec_cfg;
    volatile    abb_if_ivref_cfg_t                      ivref_cfg;
    volatile    abb_if_calibration_ctrl_t               calibration_ctrl;
    volatile    abb_if_calibration_status_t             calibration_status;
}hwp_abb_if_t;

#endif
