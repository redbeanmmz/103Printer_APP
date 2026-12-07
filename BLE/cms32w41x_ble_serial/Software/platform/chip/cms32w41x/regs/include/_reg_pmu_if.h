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
 * @file     _reg_pmu_if.h
 *
 * @brief    -
 *
 *****************************************************************************
 */

#ifndef __REG_PMU_IF_H__
#define __REG_PMU_IF_H__



//MACROS of register efuse_ctrl0
#define PMU_IF_EFUSE_CTRL0_EFUSE_USE_XTAL_CLK                                 (1<<15)
#define PMU_IF_EFUSE_CTRL0_EFUSE_BUSY                                         (1<<14)
#define PMU_IF_EFUSE_CTRL0_READ_FINISH                                        (1<<13)
#define PMU_IF_EFUSE_CTRL0_PGM_FINISH                                         (1<<12)
#define PMU_IF_EFUSE_CTRL0_EFUSE_AUTO_RD_DONE                                 (1<<11)
#define PMU_IF_EFUSE_CTRL0_EFUSE_CLK_ENABLE                                   (1<<10)
#define PMU_IF_EFUSE_CTRL0_RESETN_EFUSE_REG                                   (1<<9)
#define PMU_IF_EFUSE_CTRL0_OP_START                                           (1<<8)
#define PMU_IF_EFUSE_CTRL0_WRITE_MODE                                         (1<<7)
#define PMU_IF_EFUSE_CTRL0_READ_BACK_EN                                       (1<<6)
#define PMU_IF_EFUSE_CTRL0_READ_END_ADDR_MASK                                 (0x3FUL)
#define PMU_IF_EFUSE_CTRL0_READ_END_ADDR(N)                                   (((N)<<0)&0x3FUL)


//MACROS of register efuse_ctrl1
#define PMU_IF_EFUSE_CTRL1_PGM_INTERVAL_SEL_MASK                              (0x30UL)
#define PMU_IF_EFUSE_CTRL1_PGM_INTERVAL_SEL(N)                                (((N)<<4)&0x30UL)
#define PMU_IF_EFUSE_CTRL1_CS_TO_PWR_DLY_SEL_MASK                             (0xCUL)
#define PMU_IF_EFUSE_CTRL1_CS_TO_PWR_DLY_SEL(N)                               (((N)<<2)&0xCUL)
#define PMU_IF_EFUSE_CTRL1_PWR_TO_CS_DLY_SEL_MASK                             (0x3UL)
#define PMU_IF_EFUSE_CTRL1_PWR_TO_CS_DLY_SEL(N)                               (((N)<<0)&0x3UL)


//MACROS of register efuse_pgm_data0
#define PMU_IF_EFUSE_PGM_DATA0_EFUSE_PGM_DATA_LW_MASK                         (0xFFFFFFFFUL)
#define PMU_IF_EFUSE_PGM_DATA0_EFUSE_PGM_DATA_LW(N)                           (((N)<<0)&0xFFFFFFFFUL)


//MACROS of register efuse_pgm_data1
#define PMU_IF_EFUSE_PGM_DATA1_EFUSE_PGM_DATA_HW_MASK                         (0xFFFFFFFFUL)
#define PMU_IF_EFUSE_PGM_DATA1_EFUSE_PGM_DATA_HW(N)                           (((N)<<0)&0xFFFFFFFFUL)


//MACROS of register efuse_read_data0
#define PMU_IF_EFUSE_READ_DATA0_EFUSE_READ_DATA_LW_MASK                       (0xFFFFFFFFUL)
#define PMU_IF_EFUSE_READ_DATA0_EFUSE_READ_DATA_LW(N)                         (((N)<<0)&0xFFFFFFFFUL)


//MACROS of register efuse_read_data1
#define PMU_IF_EFUSE_READ_DATA1_EFUSE_READ_DATA_HW_MASK                       (0xFFFFFFFFUL)
#define PMU_IF_EFUSE_READ_DATA1_EFUSE_READ_DATA_HW(N)                         (((N)<<0)&0xFFFFFFFFUL)


//MACROS of register gpadc_ctrl1
#define PMU_IF_GPADC_CTRL1_CTK_CH_EN_MASK                                     (0xF000000UL)
#define PMU_IF_GPADC_CTRL1_CTK_CH_EN(N)                                       (((N)<<24)&0xF000000UL)
#define PMU_IF_GPADC_CTRL1_CTK_EN                                             (1<<23)
#define PMU_IF_GPADC_CTRL1_GPADC_CKGEN_EN                                     (1<<22)
#define PMU_IF_GPADC_CTRL1_GPADC_VREF_VBIT_MASK                               (0x300000UL)
#define PMU_IF_GPADC_CTRL1_GPADC_VREF_VBIT(N)                                 (((N)<<20)&0x300000UL)
#define PMU_IF_GPADC_CTRL1_GPADC_VCOM_SEL_MASK                                (0xF0000UL)
#define PMU_IF_GPADC_CTRL1_GPADC_VCOM_SEL(N)                                  (((N)<<16)&0xF0000UL)
#define PMU_IF_GPADC_CTRL1_GPADC_INPUTVCOM_BUF_EN                             (1<<15)
#define PMU_IF_GPADC_CTRL1_GPADC_INPUTBUF_BYPASS                              (1<<14)
#define PMU_IF_GPADC_CTRL1_GPADC_FB_RBIT_MASK                                 (0x3000UL)
#define PMU_IF_GPADC_CTRL1_GPADC_FB_RBIT(N)                                   (((N)<<12)&0x3000UL)
#define PMU_IF_GPADC_CTRL1_GPADC_INPUT_RBIT                                   (1<<11)
#define PMU_IF_GPADC_CTRL1_GPADC_CH_SEL_MASK                                  (0x700UL)
#define PMU_IF_GPADC_CTRL1_GPADC_CH_SEL(N)                                    (((N)<<8)&0x700UL)
#define PMU_IF_GPADC_CTRL1_GPADC_DLY_SEL_MASK                                 (0xFCUL)
#define PMU_IF_GPADC_CTRL1_GPADC_DLY_SEL(N)                                   (((N)<<2)&0xFCUL)
#define PMU_IF_GPADC_CTRL1_GPADC_MODE_EN                                      (1<<1)
#define PMU_IF_GPADC_CTRL1_GPADC_EN                                           (1<<0)


//MACROS of register gpadc_ctrl2
#define PMU_IF_GPADC_CTRL2_GPADC_BIN_TRUE                                     (1<<27)
#define PMU_IF_GPADC_CTRL2_GPADC_DATA_READY                                   (1<<26)
#define PMU_IF_GPADC_CTRL2_GPADC_START_DLY_MASK                               (0x3F00000UL)
#define PMU_IF_GPADC_CTRL2_GPADC_START_DLY(N)                                 (((N)<<20)&0x3F00000UL)
#define PMU_IF_GPADC_CTRL2_GPADC_CLK_NUM_MASK                                 (0xF0000UL)
#define PMU_IF_GPADC_CTRL2_GPADC_CLK_NUM(N)                                   (((N)<<16)&0xF0000UL)
#define PMU_IF_GPADC_CTRL2_GPADC_CAPTURE_EN                                   (1<<15)
#define PMU_IF_GPADC_CTRL2_GPADC_CLK_DIV_MASK                                 (0x7000UL)
#define PMU_IF_GPADC_CTRL2_GPADC_CLK_DIV(N)                                   (((N)<<12)&0x7000UL)
#define PMU_IF_GPADC_CTRL2_GPADC_DOUT_LATCHED_MASK                            (0xFFFUL)
#define PMU_IF_GPADC_CTRL2_GPADC_DOUT_LATCHED(N)                              (((N)<<0)&0xFFFUL)


//MACROS of register lpo54m_ctrl1
#define PMU_IF_LPO54M_CTRL1_LPO54M_VAR_VC_BIT_DR                              (1<<18)
#define PMU_IF_LPO54M_CTRL1_LPO54M_VAR_VC_BIT_REG_MASK                        (0x3F000UL)
#define PMU_IF_LPO54M_CTRL1_LPO54M_VAR_VC_BIT_REG(N)                          (((N)<<12)&0x3F000UL)
#define PMU_IF_LPO54M_CTRL1_LPO54M_CAP_BIT_DR                                 (1<<11)
#define PMU_IF_LPO54M_CTRL1_LPO54M_CAP_BIT_REG_MASK                           (0x7F0UL)
#define PMU_IF_LPO54M_CTRL1_LPO54M_CAP_BIT_REG(N)                             (((N)<<4)&0x7F0UL)
#define PMU_IF_LPO54M_CTRL1_LPO54M_LDO_EN                                     (1<<1)
#define PMU_IF_LPO54M_CTRL1_LPO54M_EN                                         (1<<0)


//MACROS of register lpo54m_ctrl2
#define PMU_IF_LPO54M_CTRL2_LPO54M_TCAL1_MASK                                 (0x3FFF000UL)
#define PMU_IF_LPO54M_CTRL2_LPO54M_TCAL1(N)                                   (((N)<<12)&0x3FFF000UL)
#define PMU_IF_LPO54M_CTRL2_LPO54M_TCAL0_MASK                                 (0xFFCUL)
#define PMU_IF_LPO54M_CTRL2_LPO54M_TCAL0(N)                                   (((N)<<2)&0xFFCUL)
#define PMU_IF_LPO54M_CTRL2_LPO54M_CAL_MODE                                   (1<<1)
#define PMU_IF_LPO54M_CTRL2_LPO54M_CAL_EN                                     (1<<0)


//MACROS of register lpo54m_status
#define PMU_IF_LPO54M_STATUS_LPO54M_VAR_VC_BIT_RB_MASK                        (0x3F000UL)
#define PMU_IF_LPO54M_STATUS_LPO54M_VAR_VC_BIT_RB(N)                          (((N)<<12)&0x3F000UL)
#define PMU_IF_LPO54M_STATUS_LPO54M_CAP_BIT_RB_MASK                           (0x7F0UL)
#define PMU_IF_LPO54M_STATUS_LPO54M_CAP_BIT_RB(N)                             (((N)<<4)&0x7F0UL)
#define PMU_IF_LPO54M_STATUS_LPO54M_CAL1_DONE                                 (1<<2)
#define PMU_IF_LPO54M_STATUS_LPO54M_CAL0_DONE                                 (1<<1)
#define PMU_IF_LPO54M_STATUS_LPO54M_CAL_DONE                                  (1<<0)


//MACROS of register buck_cfg
#define PMU_IF_BUCK_CFG_DCDC_SYNC_CLK_NUM_MASK                                (0x3000000UL)
#define PMU_IF_BUCK_CFG_DCDC_SYNC_CLK_NUM(N)                                  (((N)<<24)&0x3000000UL)
#define PMU_IF_BUCK_CFG_DCDC_SYNC_CLK_DENOM_MASK                              (0xF80000UL)
#define PMU_IF_BUCK_CFG_DCDC_SYNC_CLK_DENOM(N)                                (((N)<<19)&0xF80000UL)
#define PMU_IF_BUCK_CFG_DCDC_SYNC_CLK_POLARITY                                (1<<18)
#define PMU_IF_BUCK_CFG_DCDC_SYNC_CLK_CFG_LD                                  (1<<17)
#define PMU_IF_BUCK_CFG_DCDC_SYNC_CLK_EN_REG                                  (1<<16)
#define PMU_IF_BUCK_CFG_DCDC_SYNC_CLK_EN_DR                                   (1<<15)
#define PMU_IF_BUCK_CFG_DCDC_PFM_THRESHOLD_MASK                               (0x6000UL)
#define PMU_IF_BUCK_CFG_DCDC_PFM_THRESHOLD(N)                                 (((N)<<13)&0x6000UL)
#define PMU_IF_BUCK_CFG_DCDC_LOW_SENSE_MASK                                   (0x1800UL)
#define PMU_IF_BUCK_CFG_DCDC_LOW_SENSE(N)                                     (((N)<<11)&0x1800UL)
#define PMU_IF_BUCK_CFG_DCDC_IL_BIT_MASK                                      (0x600UL)
#define PMU_IF_BUCK_CFG_DCDC_IL_BIT(N)                                        (((N)<<9)&0x600UL)
#define PMU_IF_BUCK_CFG_DCDC_OSC_BIT_MASK                                     (0x180UL)
#define PMU_IF_BUCK_CFG_DCDC_OSC_BIT(N)                                       (((N)<<7)&0x180UL)
#define PMU_IF_BUCK_CFG_DCDC_ADD_OFFSET                                       (1<<6)
#define PMU_IF_BUCK_CFG_DCDC_SLOPEX1P2                                        (1<<5)
#define PMU_IF_BUCK_CFG_DCDC_N_DELAY                                          (1<<4)
#define PMU_IF_BUCK_CFG_DCDC_P_DELAY                                          (1<<3)
#define PMU_IF_BUCK_CFG_DCDC_PFM_MODE                                         (1<<2)
#define PMU_IF_BUCK_CFG_DCDC_COUNTER_DISABLE                                  (1<<1)
#define PMU_IF_BUCK_CFG_DCDC_ANTI_RING_EN                                     (1<<0)


//MACROS of register pmu_intf_icr
#define PMU_IF_PMU_INTF_ICR_FREE_TIMER_WAKEUP_INT_CLEAR                       (1<<4)
#define PMU_IF_PMU_INTF_ICR_LPCOMP_WAKEUP_INT_CLEAR                           (1<<3)
#define PMU_IF_PMU_INTF_ICR_BOR_OCCURED_INT_CLEAR                             (1<<2)
#define PMU_IF_PMU_INTF_ICR_LOWBAT_INT_CLEAR                                  (1<<1)
#define PMU_IF_PMU_INTF_ICR_GPADC_INT_CLEAR                                   (1<<0)


//MACROS of register pmu_intf_imr
#define PMU_IF_PMU_INTF_IMR_FREE_TIMER_WAKEUP_INT_MASK                        (1<<4)
#define PMU_IF_PMU_INTF_IMR_LPCOMP_WAKEUP_INT_MASK                            (1<<3)
#define PMU_IF_PMU_INTF_IMR_BOR_OCCURED_INT_MASK                              (1<<2)
#define PMU_IF_PMU_INTF_IMR_LOWBAT_INT_MASK                                   (1<<1)
#define PMU_IF_PMU_INTF_IMR_GPADC_INT_MASK                                    (1<<0)


//MACROS of register pmu_intf_irsr
#define PMU_INTF_IRSR_FREE_TIMER_WAKEUP_INT_RAW_STATUS                        (1<<4)
#define PMU_IF_PMU_INTF_IRSR_LPCOMP_WAKEUP_INT_RAW_STATUS                     (1<<3)
#define PMU_IF_PMU_INTF_IRSR_BOR_OCCURED_INT_RAW_STATUS                       (1<<2)
#define PMU_IF_PMU_INTF_IRSR_LOWBAT_INT_RAW_STATUS                            (1<<1)
#define PMU_IF_PMU_INTF_IRSR_GPADC_INT_RAW_STATUS                             (1<<0)


//MACROS of register pmu_intf_isr
#define PMU_IF_PMU_INTF_ISR_FREE_TIMER_WAKEUP_INT_STATUS                      (1<<4)
#define PMU_IF_PMU_INTF_ISR_LPCOMP_WAKEUP_INT_STATUS                          (1<<3)
#define PMU_IF_PMU_INTF_ISR_BOR_OCCURED_INT_STATUS                            (1<<2)
#define PMU_IF_PMU_INTF_ISR_LOWBAT_INT_STATUS                                 (1<<1)
#define PMU_IF_PMU_INTF_ISR_GPADC_INT_STATUS                                  (1<<0)


//MACROS of register pmu_intf_efuse_prot
#define PMU_IF_PMU_INTF_EFUSE_PROT_EFUSE_PGM_LOCK                             (1<<0)


//MACROS of register pmu_intf_misc
#define PMU_IF_PMU_INTF_MISC_REVISION_ID_MASK                                 (0xFUL)
#define PMU_IF_PMU_INTF_MISC_REVISION_ID(N)                                   (((N)<<0)&0xFUL)



//efuse_ctrl0, offset:0x0
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  read_end_addr                           :6; /*[5:0], RW, 6'h7, last bit addr of efuse read. The efuse data corresponding to 0~read_end_addr will be read out.*/
        uint32_t  read_back_en                            :1; /*[6], RW, 1'b0, 1: enable read back after pgm*/
        uint32_t  write_mode                              :1; /*[7], RW, 1'b0, 1::pgm 
                                                          0:: read*/
        uint32_t  op_start                                :1; /*[8], W1S, 1'b0, operation start trigger*/
        uint32_t  resetn_efuse_reg                        :1; /*[9], W1S, 1'b0, reset efuse module by register,inverted in circuit*/
        uint32_t  efuse_clk_enable                        :1; /*[10], RW, 1'b1, 0: disable efuse module clk*/
        uint32_t  efuse_auto_rd_done                      :1; /*[11], RO, 1'b0, 1:power up efuse reading complete*/
        uint32_t  pgm_finish                              :1; /*[12], RO, 1'b0, */
        uint32_t  read_finish                             :1; /*[13], RO, 1'b0, */
        uint32_t  efuse_busy                              :1; /*[14], RO, 1'b0, */
        uint32_t  efuse_use_xtal_clk                      :1; /*[15], RW, 1'b0, This option is for efuse programming in CP stage to avoid high frequency xtal input. When this bit is set, efuse programming time calculation is directly based on xtal clock, so must guarantee the xtal clock frequency is 4Mhz.*/
        uint32_t  reserved0                               :16; /*[31:16], RO, 16'b0, */
    }b;
}pmu_if_efuse_ctrl0_t;


//efuse_ctrl1, offset:0x4
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  pwr_to_cs_dly_sel                       :2; /*[1:0], RW, 2'b01, interval between pwrswitch(up) and cs/pgm: 0, 1.25us; 1, 1.5us; 2, 1.75us; 3, 2us. */
        uint32_t  cs_to_pwr_dly_sel                       :2; /*[3:2], RW, 2'b00, interval between cs(down) and pwrswitch(down): 0, 1.25us; 1, 1.5us; 2, 1.75us; 3, 2us. */
        uint32_t  pgm_interval_sel                        :2; /*[5:4], RW, 2'h0, select of program interval corresponding to SCLK's high level duration: 0, 9.5us; 1, 9.75us; 2, 10us; 3, 10.25us*/
        uint32_t  reserved0                               :26; /*[31:6], RO, 26'b0, */
    }b;
}pmu_if_efuse_ctrl1_t;


//efuse_pgm_data0, offset:0x8
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  efuse_pgm_data_lw                       :32; /*[31:0], RW, 32'b0, This is the low word of 64-bit data, i.e. pgm_data[31:0] to be written into efuse in write mode. Note, for every bit, "1" can only be written once!*/
    }b;
}pmu_if_efuse_pgm_data0_t;


//efuse_pgm_data1, offset:0xc
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  efuse_pgm_data_hw                       :32; /*[31:0], RW, 32'b0, This is the high word of 64-bit data, i.e. pgm_data[63:32] to be written into efuse in write mode. Note, for every bit, "1" can only be written once!*/
    }b;
}pmu_if_efuse_pgm_data1_t;


//efuse_read_data0, offset:0x10
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  efuse_read_data_lw                      :32; /*[31:0], RO, 32'b0, This is the low word of 64-bit read data, i.e. read_data[31:0] from the efuse.*/
    }b;
}pmu_if_efuse_read_data0_t;


//efuse_read_data1, offset:0x14
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  efuse_read_data_hw                      :32; /*[31:0], RO, 32'b0, This is the high word of 64-bit read data, i.e. read_data[63:32] from the efuse.*/
    }b;
}pmu_if_efuse_read_data1_t;


//gpadc_ctrl1, offset:0x18
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  gpadc_en                                :1; /*[0], RW, 1'b0, gpadc enable signal*/
        uint32_t  gpadc_mode_en                           :1; /*[1], RW, 1'b0, adc mode sel signal:
                                                          0: used as audio adc
                                                          1: used as gpadc*/
        uint32_t  gpadc_dly_sel                           :6; /*[7:2], RW, 6'h20, sar clk delay tuning bit, to compensate deviation of PVT*/
        uint32_t  gpadc_ch_sel                            :3; /*[10:8], RW, 3'h0, gpadc channel sel bits*/
        uint32_t  gpadc_input_rbit                        :1; /*[11], RW, 1'b0, gpadc input res sel*/
        uint32_t  gpadc_fb_rbit                           :2; /*[13:12], RW, 2'h0, gpadc input buffer feedback res sel*/
        uint32_t  gpadc_inputbuf_bypass                   :1; /*[14], RW, 1'h0, gpadc input buffer bypass flag. High active.*/
        uint32_t  gpadc_inputvcom_buf_en                  :1; /*[15], RW, 1'h0, gpadc input vcom buffer enable signal*/
        uint32_t  gpadc_vcom_sel                          :4; /*[19:16], RW, 4'h4, gpadc comparator vcom sel signal*/
        uint32_t  gpadc_vref_vbit                         :2; /*[21:20], RW, 2'b10, sar adc refbuf output tuning bits
                                                          00:0.825v
                                                          01:0.85v
                                                          10:0.875v
                                                          11:0.9v*/
        uint32_t  gpadc_ckgen_en                          :1; /*[22], RW, 1'b0, gpadc conversion clock generator enable signal*/
        uint32_t  ctk_en                                  :1; /*[23], RW, 1'b0, capacitor touch key function enable signal*/
        uint32_t  ctk_ch_en                               :4; /*[27:24], RW, 4'h0, capacitor touch key channel sel signal
                                                          total 4 channels.*/
        uint32_t  reserved0                               :4; /*[31:28], RO, 4'h0, */
    }b;
}pmu_if_gpadc_ctrl1_t;


//gpadc_ctrl2, offset:0x1c
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  gpadc_dout_latched                      :12; /*[11:0], RO, 12'h0, captured 12-bit gpadc data out*/
        uint32_t  gpadc_clk_div                           :3; /*[14:12], RW, 3'h0, gpadc sampling clock frequency = pclk/2^(gpadc_clk_div+1)*/
        uint32_t  gpadc_capture_en                        :1; /*[15], RW, 1'h0, gpadc capture enable. High active. Its 0-1 transition will clear gpadc_data_ready.*/
        uint32_t  gpadc_clk_num                           :4; /*[19:16], RW, 4'h6, gpadc sampling clock cycles= gpadc_clk_num+1.*/
        uint32_t  gpadc_start_dly                         :6; /*[25:20], RW, 6'h1f, (gpadc_start_dly+1) presents the delay before starting capture in the units of pclk.*/
        uint32_t  gpadc_data_ready                        :1; /*[26], RO, 1'h0, */
        uint32_t  gpadc_bin_true                          :1; /*[27], RW, 1'h0, 1: true binary coding with 2048 offset; 0: inverted true binary coding with 2048 offset.*/
        uint32_t  reserved0                               :4; /*[31:28], RO, 4'h0, */
    }b;
}pmu_if_gpadc_ctrl2_t;


//lpo54m_ctrl1, offset:0x20
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  lpo54m_en                               :1; /*[0], RW, 1'b0, enable signal for lpo54m*/
        uint32_t  lpo54m_ldo_en                           :1; /*[1], RW, 1'b0, 1, enable ldo for lpo54m; 0, use vcore supply.*/
        uint32_t  reserved1                               :2; /*[3:2], RO, 2'b0, */
        uint32_t  lpo54m_cap_bit_reg                      :7; /*[10:4], RW, 7'h40, lpo cap tuning bits*/
        uint32_t  lpo54m_cap_bit_dr                       :1; /*[11], RW, 1'b0, 1, DA_lpo54m_cap_bit up to lpo54m_cap_bit_reg; 0, DA_lpo54m_cap_bit up to current calibration result.*/
        uint32_t  lpo54m_var_vc_bit_reg                   :6; /*[17:12], RW, 6'h20, lpo varactor control voltage tuning bits*/
        uint32_t  lpo54m_var_vc_bit_dr                    :1; /*[18], RW, 1'b0, 1, DA_lpo54m_var_vc_bit up to lpo54m_var_vc_bit_reg; 0, DA_lpo54m_var_vc_bit up to current calibration result.*/
        uint32_t  reserved0                               :13; /*[31:19], RO, 13'b0, */
    }b;
}pmu_if_lpo54m_ctrl1_t;


//lpo54m_ctrl2, offset:0x24
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  lpo54m_cal_en                           :1; /*[0], RW, 1'b0, lpo54m calibration enable: 0--1 transition starts calibration when calibration is in idle state; 1--0 transition stops calibration when calibration is in process.*/
        uint32_t  lpo54m_cal_mode                         :1; /*[1], RW, 1'b0, 0, one-time calibration; 1, real-time calibration.*/
        uint32_t  lpo54m_tcal0                            :10; /*[11:2], RW, 10'd776, calibration time for calibration0 in units of 4mhz periods.*/
        uint32_t  lpo54m_tcal1                            :14; /*[25:12], RW, 14'd5040, calibration time for calibration1 in units of 4mhz periods.*/
        uint32_t  reserved0                               :6; /*[31:26], RO, 6'b0, */
    }b;
}pmu_if_lpo54m_ctrl2_t;


//lpo54m_status, offset:0x28
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  lpo54m_cal_done                         :1; /*[0], RO, 1'b0, status of calibration: 1, done; 0, in process*/
        uint32_t  lpo54m_cal0_done                        :1; /*[1], RO, 1'b0, internal status of calibration: 1, done; 0, in process. For debug.*/
        uint32_t  lpo54m_cal1_done                        :1; /*[2], RO, 1'b0, internal status of calibration: 1, done; 0, in process. For debug.*/
        uint32_t  reserved2                               :1; /*[3], RO, 1'b0, */
        uint32_t  lpo54m_cap_bit_rb                       :7; /*[10:4], RO, 7'h0, actually used lpo cap tuning bits*/
        uint32_t  reserved1                               :1; /*[11], RO, 1'b0, */
        uint32_t  lpo54m_var_vc_bit_rb                    :6; /*[17:12], RO, 6'b0, actually used lpo varactor control voltage tuning bits*/
        uint32_t  reserved0                               :14; /*[31:18], RO, 14'b0, */
    }b;
}pmu_if_lpo54m_status_t;


//buck_cfg, offset:0x2c
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  dcdc_anti_ring_en                       :1; /*[0], RW, 1'b0, dcdc buck mode, anti-ring function at SW pin enable signal*/
        uint32_t  dcdc_counter_disable                    :1; /*[1], RW, 1'b0, disable internal counter for start up*/
        uint32_t  dcdc_pfm_mode                           :1; /*[2], RW, 1'b0, pfm mode enable signal*/
        uint32_t  dcdc_p_delay                            :1; /*[3], RW, 1'b0, pmos switch delay control, 1: more delay*/
        uint32_t  dcdc_n_delay                            :1; /*[4], RW, 1'b0, nmos swithc delay control, 1: more delay*/
        uint32_t  dcdc_slopex1p2                          :1; /*[5], RW, 1'b0, sople compensation ratio multi 1.2*/
        uint32_t  dcdc_add_offset                         :1; /*[6], RW, 1'b0, add offset for inductor current det*/
        uint32_t  dcdc_osc_bit                            :2; /*[8:7], RW, 2'b01, osc frequency control bit: 
                                                          00: ~1.1M
                                                          01: ~2.2M
                                                          10: ~3.3M
                                                          11: ~4.2M*/
        uint32_t  dcdc_il_bit                             :2; /*[10:9], RW, 2'b00, offset control for inductor current det*/
        uint32_t  dcdc_low_sense                          :2; /*[12:11], RW, 2'b01, peak inductor current det threshold control*/
        uint32_t  dcdc_pfm_threshold                      :2; /*[14:13], RW, 2'b01, pfm mode threshold vcontrol bits*/
        uint32_t  dcdc_sync_clk_en_dr                     :1; /*[15], RW, 1'b0, when dcdc_sync_clk_en_dr is set, the dcdc_sync_clk_en_reg will act as the enable signal of DA_dcdc_sync_clk/sync_clkb to dcdc_buck. Otherwise, the enable signal is DA_dcdc_buck_en to analog side.*/
        uint32_t  dcdc_sync_clk_en_reg                    :1; /*[16], RW, 1'b0, */
        uint32_t  dcdc_sync_clk_cfg_ld                    :1; /*[17], W1S, 1'b0, */
        uint32_t  dcdc_sync_clk_polarity                  :1; /*[18], RW, 1'b0, */
        uint32_t  dcdc_sync_clk_denom                     :5; /*[23:19], RW, 5'h10, denominator of the divider for DA_dcdc_sync_clk/clkb*/
        uint32_t  dcdc_sync_clk_num                       :2; /*[25:24], RW, 2'b10, numerator of the divider for DA_dcdc_sync_clk/clkb*/
        uint32_t  reserved0                               :6; /*[31:26], RO, 6'h0, */
    }b;
}pmu_if_buck_cfg_t;


//pmu_intf_icr, offset:0x30
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  gpadc_int_clear                         :1; /*[0], W1C, 1'b0, */
        uint32_t  lowbat_int_clear                        :1; /*[1], W1C, 1'b0, */
        uint32_t  bor_occured_int_clear                   :1; /*[2], W1C, 1'b0, */
        uint32_t  lpcomp_wakeup_int_clear                 :1; /*[3], W1C, 1'b0, */
        uint32_t  free_timer_wakeup_int_clear             :1; /*[4], W1C, 1'b0, */
        uint32_t  reserved0                               :27; /*[31:5], RO, 27'h0, */
    }b;
}pmu_if_pmu_intf_icr_t;


//pmu_intf_imr, offset:0x34
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  gpadc_int_mask                          :1; /*[0], RW, 1'b0, 1: no mask 0:mask*/
        uint32_t  lowbat_int_mask                         :1; /*[1], RW, 1'b0, 1: no mask 0:mask*/
        uint32_t  bor_occured_int_mask                    :1; /*[2], RW, 1'b0, 1: no mask 0:mask*/
        uint32_t  lpcomp_wakeup_int_mask                  :1; /*[3], RW, 1'b0, */
        uint32_t  free_timer_wakeup_int_mask              :1; /*[4], RW, 1'b0, */
        uint32_t  reserved0                               :27; /*[31:5], RO, 27'h0, */
    }b;
}pmu_if_pmu_intf_imr_t;


//pmu_intf_irsr, offset:0x38
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  gpadc_int_raw_status                    :1; /*[0], RO, 1'h0, gpadc data ready*/
        uint32_t  lowbat_int_raw_status                   :1; /*[1], RO, 1'h0, */
        uint32_t  bor_occured_int_raw_status              :1; /*[2], RO, 1'h0, */
        uint32_t  lpcomp_wakeup_int_raw_status            :1; /*[3], RO, 1'h0, */
        uint32_t  free_timer_wakeup_int_raw_status        :1; /*[4], RO, 1'h0, */
        uint32_t  reserved0                               :27; /*[31:5], RO, 27'h0, */
    }b;
}pmu_if_pmu_intf_irsr_t;


//pmu_intf_isr, offset:0x3c
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  gpadc_int_status                        :1; /*[0], RO, 1'h0, gpadc data ready*/
        uint32_t  lowbat_int_status                       :1; /*[1], RO, 1'h0, */
        uint32_t  bor_occured_int_status                  :1; /*[2], RO, 1'h0, */
        uint32_t  lpcomp_wakeup_int_status                :1; /*[3], RO, 1'h0, */
        uint32_t  free_timer_wakeup_int_status            :1; /*[4], RO, 1'h0, */
        uint32_t  reserved0                               :27; /*[31:5], RO, 27'h0, */
    }b;
}pmu_if_pmu_intf_isr_t;


//pmu_intf_efuse_prot, offset:0x40
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  efuse_pgm_lock                          :1; /*[0], RWE, 1'b0, default set into lock mode,
                                                          write 32'h1200ABCD to enable lock;
                                                          write 32'h1200DCBA to disable lock.*/
        uint32_t  reserved0                               :31; /*[31:1], RO, 31'h0, */
    }b;
}pmu_if_pmu_intf_efuse_prot_t;


//pmu_intf_misc, offset:0x44
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  revision_id                             :4; /*[3:0], RO, 4'h0, */
        uint32_t  reserved0                               :28; /*[31:4], RO, 28'h0, */
    }b;
}pmu_if_pmu_intf_misc_t;

typedef struct
{
    volatile    pmu_if_efuse_ctrl0_t                    efuse_ctrl0;
    volatile    pmu_if_efuse_ctrl1_t                    efuse_ctrl1;
    volatile    pmu_if_efuse_pgm_data0_t                efuse_pgm_data0;
    volatile    pmu_if_efuse_pgm_data1_t                efuse_pgm_data1;
    volatile    pmu_if_efuse_read_data0_t               efuse_read_data0;
    volatile    pmu_if_efuse_read_data1_t               efuse_read_data1;
    volatile    pmu_if_gpadc_ctrl1_t                    gpadc_ctrl1;
    volatile    pmu_if_gpadc_ctrl2_t                    gpadc_ctrl2;
    volatile    pmu_if_lpo54m_ctrl1_t                   lpo54m_ctrl1;
    volatile    pmu_if_lpo54m_ctrl2_t                   lpo54m_ctrl2;
    volatile    pmu_if_lpo54m_status_t                  lpo54m_status;
    volatile    pmu_if_buck_cfg_t                       buck_cfg;
    volatile    pmu_if_pmu_intf_icr_t                   pmu_intf_icr;
    volatile    pmu_if_pmu_intf_imr_t                   pmu_intf_imr;
    volatile    pmu_if_pmu_intf_irsr_t                  pmu_intf_irsr;
    volatile    pmu_if_pmu_intf_isr_t                   pmu_intf_isr;
    volatile    pmu_if_pmu_intf_efuse_prot_t            pmu_intf_efuse_prot;
    volatile    pmu_if_pmu_intf_misc_t                  pmu_intf_misc;
}hwp_pmu_if_t;

#endif
