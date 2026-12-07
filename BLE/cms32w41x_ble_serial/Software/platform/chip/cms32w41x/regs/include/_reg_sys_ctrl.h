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
 * @file     _reg_sys_ctrl.h
 *
 * @brief    -
 *
 *****************************************************************************
 */

#ifndef __REG_SYS_CTRL_H__
#define __REG_SYS_CTRL_H__



//MACROS of register wakeup_ctrl
#define SYS_CTRL_WAKEUP_CTRL_UART_RXD_BREAK_WAKEUP_BT_EN                      (1<<8)
#define SYS_CTRL_WAKEUP_CTRL_FORCE_WAKEUP                                     (1<<0)


//MACROS of register simu_rsvd
#define SYS_CTRL_SIMU_RSVD_1_MASK                                             (0xFF00UL)
#define SYS_CTRL_SIMU_RSVD_1(N)                                               (((N)<<8)&0xFF00UL)
#define SYS_CTRL_SIMU_RSVD_0_MASK                                             (0xFFUL)
#define SYS_CTRL_SIMU_RSVD_0(N)                                               (((N)<<0)&0xFFUL)


//MACROS of register rf_if_ctrl
#define SYS_CTRL_RF_IF_CTRL_RF_REG_SRC_SEL                                    (1<<0)


//MACROS of register pmu_wakeup_irq_clear
#define SYS_CTRL_PMU_WAKEUP_IRQ_CLEAR_PMU_WAKEUP_IRQ_ICR_MASK                 (0xFFUL)
#define SYS_CTRL_PMU_WAKEUP_IRQ_CLEAR_PMU_WAKEUP_IRQ_ICR(N)                   (((N)<<0)&0xFFUL)


//MACROS of register pmu_wakeup_irq_status
#define SYS_CTRL_PMU_WAKEUP_IRQ_STATUS_PMU_WAKEUP_IRQ_ISR_MASK                (0xFF000000UL)
#define SYS_CTRL_PMU_WAKEUP_IRQ_STATUS_PMU_WAKEUP_IRQ_ISR(N)                  (((N)<<24)&0xFF000000UL)
#define SYS_CTRL_PMU_WAKEUP_IRQ_STATUS_PMU_GPIO_WAKEUP_ST_2_MASK              (0x300000UL)
#define SYS_CTRL_PMU_WAKEUP_IRQ_STATUS_PMU_GPIO_WAKEUP_ST_2(N)                (((N)<<20)&0x300000UL)
#define SYS_CTRL_PMU_WAKEUP_IRQ_STATUS_PMU_GPIO_WAKEUP_ST_MASK                (0x7FFFUL)
#define SYS_CTRL_PMU_WAKEUP_IRQ_STATUS_PMU_GPIO_WAKEUP_ST(N)                  (((N)<<0)&0x7FFFUL)


//MACROS of register pmu_wakeup_irq_raw_status
#define SYS_CTRL_PMU_WAKEUP_IRQ_RAW_STATUS_PMU_WAKEUP_IRQ_IRSR_MASK           (0xFFUL)
#define SYS_CTRL_PMU_WAKEUP_IRQ_RAW_STATUS_PMU_WAKEUP_IRQ_IRSR(N)             (((N)<<0)&0xFFUL)


//MACROS of register dbg_match_irq
#define SYS_CTRL_DBG_MATCH_IRQ_DBG_PATTERN_IRQ_ISR                            (1<<2)
#define SYS_CTRL_DBG_MATCH_IRQ_DBG_PATTERN_IRQ_ICR                            (1<<1)
#define SYS_CTRL_DBG_MATCH_IRQ_DBG_PATTERN_IRQ_MASK                           (1<<0)


//MACROS of register dbg_match_cfg
#define SYS_CTRL_DBG_MATCH_CFG_PATTERN_BIT_EN_MASK                            (0xFF00UL)
#define SYS_CTRL_DBG_MATCH_CFG_PATTERN_BIT_EN(N)                              (((N)<<8)&0xFF00UL)
#define SYS_CTRL_DBG_MATCH_CFG_DBG_PATTERN_MASK                               (0xFFUL)
#define SYS_CTRL_DBG_MATCH_CFG_DBG_PATTERN(N)                                 (((N)<<0)&0xFFUL)


//MACROS of register dbg_mux_ctrl
#define SYS_CTRL_DBG_MUX_CTRL_DBG_TRIG_EN                                     (1<<28)
#define SYS_CTRL_DBG_MUX_CTRL_DBG_TRIG_SEL_MASK                               (0xF000000UL)
#define SYS_CTRL_DBG_MUX_CTRL_DBG_TRIG_SEL(N)                                 (((N)<<24)&0xF000000UL)
#define SYS_CTRL_DBG_MUX_CTRL_DBG_CLK_EN                                      (1<<20)
#define SYS_CTRL_DBG_MUX_CTRL_DBG_CLK_SEL_MASK                                (0xF0000UL)
#define SYS_CTRL_DBG_MUX_CTRL_DBG_CLK_SEL(N)                                  (((N)<<16)&0xF0000UL)
#define SYS_CTRL_DBG_MUX_CTRL_DBG_OUT_EN                                      (1<<12)
#define SYS_CTRL_DBG_MUX_CTRL_DBG_OUT_SEL_MASK                                (0xF00UL)
#define SYS_CTRL_DBG_MUX_CTRL_DBG_OUT_SEL(N)                                  (((N)<<8)&0xF00UL)


//MACROS of register pwm_remap
#define SYS_CTRL_PWM_REMAP_PWM7_REMAP_MASK                                    (0xE00000UL)
#define SYS_CTRL_PWM_REMAP_PWM7_REMAP(N)                                      (((N)<<21)&0xE00000UL)
#define SYS_CTRL_PWM_REMAP_PWM6_REMAP_MASK                                    (0x1C0000UL)
#define SYS_CTRL_PWM_REMAP_PWM6_REMAP(N)                                      (((N)<<18)&0x1C0000UL)
#define SYS_CTRL_PWM_REMAP_PWM5_REMAP_MASK                                    (0x38000UL)
#define SYS_CTRL_PWM_REMAP_PWM5_REMAP(N)                                      (((N)<<15)&0x38000UL)
#define SYS_CTRL_PWM_REMAP_PWM4_REMAP_MASK                                    (0x7000UL)
#define SYS_CTRL_PWM_REMAP_PWM4_REMAP(N)                                      (((N)<<12)&0x7000UL)
#define SYS_CTRL_PWM_REMAP_PWM3_REMAP_MASK                                    (0xE00UL)
#define SYS_CTRL_PWM_REMAP_PWM3_REMAP(N)                                      (((N)<<9)&0xE00UL)
#define SYS_CTRL_PWM_REMAP_PWM2_REMAP_MASK                                    (0x1C0UL)
#define SYS_CTRL_PWM_REMAP_PWM2_REMAP(N)                                      (((N)<<6)&0x1C0UL)
#define SYS_CTRL_PWM_REMAP_PWM1_REMAP_MASK                                    (0x38UL)
#define SYS_CTRL_PWM_REMAP_PWM1_REMAP(N)                                      (((N)<<3)&0x38UL)
#define SYS_CTRL_PWM_REMAP_PWM0_REMAP_MASK                                    (0x7UL)
#define SYS_CTRL_PWM_REMAP_PWM0_REMAP(N)                                      (((N)<<0)&0x7UL)


//MACROS of register bt_clk_ctrl
#define SYS_CTRL_BT_CLK_CTRL_BT_CLKSEL_MASK                                   (0x3FUL)
#define SYS_CTRL_BT_CLK_CTRL_BT_CLKSEL(N)                                     (((N)<<0)&0x3FUL)


//MACROS of register mem_cfg0
#define SYS_CTRL_MEM_CFG0_ROM_PD_AUTO_EN                                      (1<<20)
#define SYS_CTRL_MEM_CFG0_MEM_LS_AUTO_EN                                      (1<<19)
#define SYS_CTRL_MEM_CFG0_MEM_DS_AUTO_EN                                      (1<<18)
#define SYS_CTRL_MEM_CFG0_REG_ROM1_CFG_MASK                                   (0xFC0UL)
#define SYS_CTRL_MEM_CFG0_REG_ROM1_CFG(N)                                     (((N)<<6)&0xFC0UL)
#define SYS_CTRL_MEM_CFG0_REG_ROM0_CFG_MASK                                   (0x3FUL)
#define SYS_CTRL_MEM_CFG0_REG_ROM0_CFG(N)                                     (((N)<<0)&0x3FUL)


//MACROS of register mem_cfg1
#define SYS_CTRL_MEM_CFG1_REG_RAM1_2_CFG_MASK                                 (0x3F000000UL)
#define SYS_CTRL_MEM_CFG1_REG_RAM1_2_CFG(N)                                   (((N)<<24)&0x3F000000UL)
#define SYS_CTRL_MEM_CFG1_REG_RAM1_1_CFG_MASK                                 (0xFC0000UL)
#define SYS_CTRL_MEM_CFG1_REG_RAM1_1_CFG(N)                                   (((N)<<18)&0xFC0000UL)
#define SYS_CTRL_MEM_CFG1_REG_RAM1_0_CFG_MASK                                 (0x3F000UL)
#define SYS_CTRL_MEM_CFG1_REG_RAM1_0_CFG(N)                                   (((N)<<12)&0x3F000UL)
#define SYS_CTRL_MEM_CFG1_REG_RAM0_1_CFG_MASK                                 (0xFC0UL)
#define SYS_CTRL_MEM_CFG1_REG_RAM0_1_CFG(N)                                   (((N)<<6)&0xFC0UL)
#define SYS_CTRL_MEM_CFG1_REG_RAM0_0_CFG_MASK                                 (0x3FUL)
#define SYS_CTRL_MEM_CFG1_REG_RAM0_0_CFG(N)                                   (((N)<<0)&0x3FUL)


//MACROS of register mem_cfg2
#define SYS_CTRL_MEM_CFG2_REG_RAM4_CFG_MASK                                   (0x3F000000UL)
#define SYS_CTRL_MEM_CFG2_REG_RAM4_CFG(N)                                     (((N)<<24)&0x3F000000UL)
#define SYS_CTRL_MEM_CFG2_REG_BT_RAM_CFG_MASK                                 (0xFF0000UL)
#define SYS_CTRL_MEM_CFG2_REG_BT_RAM_CFG(N)                                   (((N)<<16)&0xFF0000UL)
#define SYS_CTRL_MEM_CFG2_REG_CACHE_TAG_RAM_CFG_MASK                          (0xFF00UL)
#define SYS_CTRL_MEM_CFG2_REG_CACHE_TAG_RAM_CFG(N)                            (((N)<<8)&0xFF00UL)
#define SYS_CTRL_MEM_CFG2_REG_CACHE_RAM_CFG_MASK                              (0xFFUL)
#define SYS_CTRL_MEM_CFG2_REG_CACHE_RAM_CFG(N)                                (((N)<<0)&0xFFUL)


//MACROS of register sys_clkcfg
#define SYS_CTRL_SYS_CLKCFG_SYS_CLK_AUTO_SWITCH_EN                            (1<<0)



//wakeup_ctrl, offset:0x0
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  force_wakeup                            :1; /*[0], RW, 1'h0, Force wakeup*/
        uint32_t  reserved1                               :7; /*[7:1], RO, 7'h0, */
        uint32_t  uart_rxd_break_wakeup_bt_en             :1; /*[8], RW, 1'h0, Enable UART rxd break to wakeup BT*/
        uint32_t  reserved0                               :23; /*[31:9], RO, 23'h0, */
    }b;
}sys_ctrl_wakeup_ctrl_t;


//simu_rsvd, offset:0x4
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  simu_rsvd_0                             :8; /*[7:0], RW, 8'h0, CPU Interactive reg0*/
        uint32_t  simu_rsvd_1                             :8; /*[15:8], RW, 8'h0, CPU Interactive reg1*/
        uint32_t  reserved0                               :16; /*[31:16], RO, 16'h0, */
    }b;
}sys_ctrl_simu_rsvd_t;


//rf_if_ctrl, offset:0x8
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  rf_reg_src_sel                          :1; /*[0], RW, 1'h0, RF interface register access method selection.
                                                          0:: APB
                                                          1:: SPI*/
        uint32_t  reserved0                               :31; /*[31:1], RO, 31'h0, */
    }b;
}sys_ctrl_rf_if_ctrl_t;


//pmu_wakeup_irq_clear, offset:0x10
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  pmu_wakeup_irq_icr                      :8; /*[7:0], W1S, 8'h0, clr pmu wakeup*/
        uint32_t  reserved0                               :24; /*[31:8], RO, 24'h0, */
    }b;
}sys_ctrl_pmu_wakeup_irq_clear_t;


//pmu_wakeup_irq_status, offset:0x14
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  pmu_gpio_wakeup_st                      :15; /*[14:0], RO, 15'h0, [14:0] for gpio14~0.*/
        uint32_t  reserved1                               :5; /*[19:15], RO, 5'h0, */
        uint32_t  pmu_gpio_wakeup_st_2                    :2; /*[21:20], RO, 2'h0, [1] for gpio21, and [0] for gpio20.*/
        uint32_t  reserved0                               :2; /*[23:22], RO, 2'h0, */
        uint32_t  pmu_wakeup_irq_isr                      :8; /*[31:24], RO, 8'h0, interrupt
                                                          [7]: free_timer
                                                          [6]: lpcomp
                                                          [5]: aon_wdt
                                                          [4]: aon_timer
                                                          [3]: keypad
                                                          [2]: gpio
                                                          [1]: rtc
                                                          [0]: bt_aon*/
    }b;
}sys_ctrl_pmu_wakeup_irq_status_t;


//pmu_wakeup_irq_raw_status, offset:0x18
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  pmu_wakeup_irq_irsr                     :8; /*[7:0], RO, 8'h0, */
        uint32_t  reserved0                               :24; /*[31:8], RO, 24'h0, */
    }b;
}sys_ctrl_pmu_wakeup_irq_raw_status_t;


//dbg_match_irq, offset:0x1c
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  dbg_pattern_irq_mask                    :1; /*[0], RW, 1'h0, 1: enable*/
        uint32_t  dbg_pattern_irq_icr                     :1; /*[1], W1S, 1'h0, */
        uint32_t  dbg_pattern_irq_isr                     :1; /*[2], RO, 1'h0, */
        uint32_t  reserved0                               :29; /*[31:3], RO, 29'h0, */
    }b;
}sys_ctrl_dbg_match_irq_t;


//dbg_match_cfg, offset:0x20
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  dbg_pattern                             :8; /*[7:0], RW, 8'h0, */
        uint32_t  pattern_bit_en                          :8; /*[15:8], RW, 8'h0, */
        uint32_t  reserved0                               :16; /*[31:16], RO, 16'h0, */
    }b;
}sys_ctrl_dbg_match_cfg_t;


//dbg_mux_ctrl, offset:0x24
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  reserved3                               :8; /*[7:0], RO, 8'h0, */
        uint32_t  dbg_out_sel                             :4; /*[11:8], RW, 4'h0, Debug out selection
                                                          0:: bt_dbg_out[7:0]
                                                          1:  bt_dbg_out[15:8]
                                                          2:: ir_dbg_out[7:0]
                                                          3:: ir_dbg_out[15:8]
                                                          4:  spiflash_dbg_out[7:0]
                                                          5:: spiflash_dbg_out[15:8]
                                                          6:: mdu_dbg_out
                                                          7:  rfdig_dbg_out
                                                          8:: aon_sleep_dbg_out[7:0]
                                                          9:: aon_sleep_dbg_out[15:8]
                                                          10:: {4'h0, cm0p_lockup, cm0p_halted, cm0p_sleeping, cm0p_sleepdeep}
                                                          11: mcu_irq[7:0]
                                                          12: mcu_irq[15:8]
                                                          13: mcu_irq[23:16]
                                                          14: mcu_irq[31:24]
                                                          15: codec_dbg_out*/
        uint32_t  dbg_out_en                              :1; /*[12], RW, 1'h0, Debug out eanble*/
        uint32_t  reserved2                               :3; /*[15:13], RO, 3'h0, */
        uint32_t  dbg_clk_sel                             :4; /*[19:16], RW, 4'h0, Debug clock selection
                                                          0:: bt_dbg_clk
                                                          1:: bt_master_clk
                                                          2:: ir_dbg_clk
                                                          3:: clk32k_bt
                                                          4:: clk_4m
                                                          5:: spiflash_dbg_clk
                                                          6:: mdu_clko
                                                          7:: lpo_32k
                                                          8:: clk2dig
                                                          9:: clk2dig_double
                                                          10:: lpo54m
                                                          11:: apb0_root_pclk
                                                          12:: apb1_root_pclk
                                                          13:: hclk
                                                          14:: uart0_clk
                                                          15:: codec_dbg_clk*/
        uint32_t  dbg_clk_en                              :1; /*[20], RW, 1'h0, Debug clk out enable*/
        uint32_t  reserved1                               :3; /*[23:21], RO, 3'h0, */
        uint32_t  dbg_trig_sel                            :4; /*[27:24], RW, 4'h0, Debug trigger selection.
                                                          0:: bt_dbg_trig
                                                          1:  bt_dbg_trig
                                                          2:: ir_dbg_trig
                                                          3:: ir_dbg_trig
                                                          4:  spiflash_dbg_trig
                                                          5:: spiflash_dbg_trig
                                                          6~14:  reserved
                                                          15: codec_dbg_trig*/
        uint32_t  dbg_trig_en                             :1; /*[28], RW, 1'h0, Debug trigger out enable*/
        uint32_t  reserved0                               :3; /*[31:29], RO, 3'h0, */
    }b;
}sys_ctrl_dbg_mux_ctrl_t;


//pwm_remap, offset:0x28
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  pwm0_remap                              :3; /*[2:0], RW, 3'h0, remapping pwm[pwm0_remap] from pwm module to pwm[0] to iomux*/
        uint32_t  pwm1_remap                              :3; /*[5:3], RW, 3'h1, remapping pwm[pwm1_remap] from pwm module to pwm[1] to iomux*/
        uint32_t  pwm2_remap                              :3; /*[8:6], RW, 3'h2, remapping pwm[pwm2_remap] from pwm module to pwm[2] to iomux*/
        uint32_t  pwm3_remap                              :3; /*[11:9], RW, 3'h3, remapping pwm[pwm3_remap] from pwm module to pwm[3] to iomux*/
        uint32_t  pwm4_remap                              :3; /*[14:12], RW, 3'h4, remapping pwm[pwm4_remap] from pwm module to pwm[4] to iomux*/
        uint32_t  pwm5_remap                              :3; /*[17:15], RW, 3'h5, remapping pwm[pwm5_remap] from pwm module to pwm[5] to iomux*/
        uint32_t  pwm6_remap                              :3; /*[20:18], RW, 3'h6, remapping pwm[pwm6_remap] from pwm module to pwm[6] to iomux*/
        uint32_t  pwm7_remap                              :3; /*[23:21], RW, 3'h7, remapping pwm[pwm7_remap] from pwm module to pwm[7] to iomux*/
        uint32_t  reserved0                               :8; /*[31:24], RO, 8'h0, */
    }b;
}sys_ctrl_pwm_remap_t;


//bt_clk_ctrl, offset:0x2c
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  bt_clksel                               :6; /*[5:0], RW, 6'h8, bt_clksel indicates the frequency of bt master clock in Mhz units. Default value is 8Mhz.*/
        uint32_t  reserved0                               :26; /*[31:6], RO, 26'h0, */
    }b;
}sys_ctrl_bt_clk_ctrl_t;


//mem_cfg0, offset:0x30
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  reg_rom0_cfg                            :6; /*[5:0], RW, 6'h1c, [5:0]: MS[3:0], MSE, PSD*/
        uint32_t  reg_rom1_cfg                            :6; /*[11:6], RW, 6'h1c, [5:0]: MS[3:0], MSE, PSD*/
        uint32_t  reserved1                               :6; /*[17:12], RO, 6'h0, */
        uint32_t  mem_ds_auto_en                          :1; /*[18], RW, 1'h1, when mcu switched into sleep mode, memory will enter deep sleep mode automatically. For M31 memory, mem_ls_auto_en needs to be set first before this bit.*/
        uint32_t  mem_ls_auto_en                          :1; /*[19], RW, 1'h1, when mcu switched into sleep mode, memory will enter light sleep mode automatically.*/
        uint32_t  rom_pd_auto_en                          :1; /*[20], RW, 1'h1, when mcu switched into sleep mode, memory will enter power down mode automatically.*/
        uint32_t  reserved0                               :11; /*[31:21], RO, 11'h0, */
    }b;
}sys_ctrl_mem_cfg0_t;


//mem_cfg1, offset:0x34
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  reg_ram0_0_cfg                          :6; /*[5:0], RW, 6'hc, [5:0]: MS[3:0], MSE, PSD*/
        uint32_t  reg_ram0_1_cfg                          :6; /*[11:6], RW, 6'hc, [5:0]: MS[3:0], MSE, PSD*/
        uint32_t  reg_ram1_0_cfg                          :6; /*[17:12], RW, 6'hc, [5:0]: MS[3:0], MSE, PSD*/
        uint32_t  reg_ram1_1_cfg                          :6; /*[23:18], RW, 6'hc, [5:0]: MS[3:0], MSE, PSD*/
        uint32_t  reg_ram1_2_cfg                          :6; /*[29:24], RW, 6'hc, [5:0]: MS[3:0], MSE, PSD*/
        uint32_t  reserved0                               :2; /*[31:30], RO, 2'h0, */
    }b;
}sys_ctrl_mem_cfg1_t;


//mem_cfg2, offset:0x38
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  reg_cache_ram_cfg                       :8; /*[7:0], RW, 8'h30, [7:0]: MS[3:0], MSE, NAP, RET, PSD. Note: all 8 2k cache ram share these settings.*/
        uint32_t  reg_cache_tag_ram_cfg                   :8; /*[15:8], RW, 8'h30, [7:0]: MS[3:0], MSE, NAP, RET, PSD. Note: dirty ram shares these settings with tag rams*/
        uint32_t  reg_bt_ram_cfg                          :8; /*[23:16], RW, 8'h30, [7:0]: MS[3:0], MSE, NAP, RET, PSD. Note: modem ram and fft ram share these settings.*/
        uint32_t  reg_ram4_cfg                            :6; /*[29:24], RW, 6'hc, [5:0]: MS[3:0], MSE, PSD*/
        uint32_t  reserved0                               :2; /*[31:30], RO, 2'h0, */
    }b;
}sys_ctrl_mem_cfg2_t;


//sys_clkcfg, offset:0x3c
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  sys_clk_auto_switch_en                  :1; /*[0], RW, 1'h0, enable root sys clock to switch to low rtc clock when entering sleep or switch back to fast clock when waking up.*/
        uint32_t  reserved0                               :31; /*[31:1], RO, 31'h0, */
    }b;
}sys_ctrl_sys_clkcfg_t;

typedef struct
{
    volatile    sys_ctrl_wakeup_ctrl_t                  wakeup_ctrl;
    volatile    sys_ctrl_simu_rsvd_t                    simu_rsvd;
    volatile    sys_ctrl_rf_if_ctrl_t                   rf_if_ctrl;
    volatile    reg_rsvd_space_t                        reserved0;
    volatile    sys_ctrl_pmu_wakeup_irq_clear_t         pmu_wakeup_irq_clear;
    volatile    sys_ctrl_pmu_wakeup_irq_status_t        pmu_wakeup_irq_status;
    volatile    sys_ctrl_pmu_wakeup_irq_raw_status_t    pmu_wakeup_irq_raw_status;
    volatile    sys_ctrl_dbg_match_irq_t                dbg_match_irq;
    volatile    sys_ctrl_dbg_match_cfg_t                dbg_match_cfg;
    volatile    sys_ctrl_dbg_mux_ctrl_t                 dbg_mux_ctrl;
    volatile    sys_ctrl_pwm_remap_t                    pwm_remap;
    volatile    sys_ctrl_bt_clk_ctrl_t                  bt_clk_ctrl;
    volatile    sys_ctrl_mem_cfg0_t                     mem_cfg0;
    volatile    sys_ctrl_mem_cfg1_t                     mem_cfg1;
    volatile    sys_ctrl_mem_cfg2_t                     mem_cfg2;
    volatile    sys_ctrl_sys_clkcfg_t                   sys_clkcfg;
}hwp_sys_ctrl_t;

#endif
