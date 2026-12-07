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
 * @file     _reg_pwm.h
 *
 * @brief    -
 *
 *****************************************************************************
 */

#ifndef __REG_PWM_H__
#define __REG_PWM_H__



//MACROS of register pwm_rev_id
#define PWM_PWM_REV_ID_MAJOR_REV_ID_MASK                                      (0xF0UL)
#define PWM_PWM_REV_ID_MAJOR_REV_ID(N)                                        (((N)<<4)&0xF0UL)
#define PWM_PWM_REV_ID_MINOR_REV_ID_MASK                                      (0xFUL)
#define PWM_PWM_REV_ID_MINOR_REV_ID(N)                                        (((N)<<0)&0xFUL)


//MACROS of register pwm_clk_div
#define PWM_PWM_CLK_DIV_CLK_SEL                                               (1<<17)
#define PWM_PWM_CLK_DIV_CLK_DIV_LD                                            (1<<16)
#define PWM_PWM_CLK_DIV_CLK_DIV_MASK                                          (0xFFFFUL)
#define PWM_PWM_CLK_DIV_CLK_DIV(N)                                            (((N)<<0)&0xFFFFUL)


//MACROS of register pwm_ctrl1
#define PWM_PWM_CTRL1_DEAD_TIME_WIDTH_MASK                                    (0x1FF000UL)
#define PWM_PWM_CTRL1_DEAD_TIME_WIDTH(N)                                      (((N)<<12)&0x1FF000UL)
#define PWM_CTRL1_PWM_GP_DT_EN_MASK                                           (0xF00UL)
#define PWM_CTRL1_PWM_GP_DT_EN(N)                                             (((N)<<8)&0xF00UL)
#define PWM_CTRL1_PWM_GP_TYPE_MASK                                            (0xF0UL)
#define PWM_CTRL1_PWM_GP_TYPE(N)                                              (((N)<<4)&0xF0UL)
#define PWM_CTRL1_PWM_GP_MODE_MASK                                            (0xFUL)
#define PWM_CTRL1_PWM_GP_MODE(N)                                              (((N)<<0)&0xFUL)


//MACROS of register pwm_ctrl2
#define PWM_CTRL2_PWM7_OEN_MODE_MASK                                          (0xC00000UL)
#define PWM_CTRL2_PWM7_OEN_MODE(N)                                            (((N)<<22)&0xC00000UL)
#define PWM_CTRL2_PWM6_OEN_MODE_MASK                                          (0x300000UL)
#define PWM_CTRL2_PWM6_OEN_MODE(N)                                            (((N)<<20)&0x300000UL)
#define PWM_CTRL2_PWM5_OEN_MODE_MASK                                          (0xC0000UL)
#define PWM_CTRL2_PWM5_OEN_MODE(N)                                            (((N)<<18)&0xC0000UL)
#define PWM_CTRL2_PWM4_OEN_MODE_MASK                                          (0x30000UL)
#define PWM_CTRL2_PWM4_OEN_MODE(N)                                            (((N)<<16)&0x30000UL)
#define PWM_CTRL2_PWM3_OEN_MODE_MASK                                          (0xC000UL)
#define PWM_CTRL2_PWM3_OEN_MODE(N)                                            (((N)<<14)&0xC000UL)
#define PWM_CTRL2_PWM2_OEN_MODE_MASK                                          (0x3000UL)
#define PWM_CTRL2_PWM2_OEN_MODE(N)                                            (((N)<<12)&0x3000UL)
#define PWM_CTRL2_PWM1_OEN_MODE_MASK                                          (0xC00UL)
#define PWM_CTRL2_PWM1_OEN_MODE(N)                                            (((N)<<10)&0xC00UL)
#define PWM_CTRL2_PWM0_OEN_MODE_MASK                                          (0x300UL)
#define PWM_CTRL2_PWM0_OEN_MODE(N)                                            (((N)<<8)&0x300UL)
#define PWM_CTRL2_PWM_INVERT_MASK                                             (0xFFUL)
#define PWM_CTRL2_PWM_INVERT(N)                                               (((N)<<0)&0xFFUL)


//MACROS of register pwm_ctrl3
#define PWM_CTRL3_PWM_LOAD_MASK                                               (0xFUL)
#define PWM_CTRL3_PWM_LOAD(N)                                                 (((N)<<0)&0xFUL)


//MACROS of register pwm_ctrl4
#define PWM_CTRL4_PWM_EN_MASK                                                 (0xFFUL)
#define PWM_CTRL4_PWM_EN(N)                                                   (((N)<<0)&0xFFUL)


//MACROS of register pwm_ramp_cfg1
#define PWM_RAMP_CFG1_PWM_RAMP_DOWN_STEP_MASK                                 (0xFF000000UL)
#define PWM_RAMP_CFG1_PWM_RAMP_DOWN_STEP(N)                                   (((N)<<24)&0xFF000000UL)
#define PWM_RAMP_CFG1_PWM_RAMP_UP_STEP_MASK                                   (0xFF0000UL)
#define PWM_RAMP_CFG1_PWM_RAMP_UP_STEP(N)                                     (((N)<<16)&0xFF0000UL)
#define PWM_RAMP_CFG1_PWM_DUTY_LOW_TIME_MASK                                  (0xFF00UL)
#define PWM_RAMP_CFG1_PWM_DUTY_LOW_TIME(N)                                    (((N)<<8)&0xFF00UL)
#define PWM_RAMP_CFG1_PWM_DUTY_HIGH_TIME_MASK                                 (0xFFUL)
#define PWM_RAMP_CFG1_PWM_DUTY_HIGH_TIME(N)                                   (((N)<<0)&0xFFUL)


//MACROS of register pwm_ramp_cfg2
#define PWM_RAMP_CFG2_PWM0_RAMP_STOP                                          (1<<8)
#define PWM_RAMP_CFG2_PWM_RAMP_EN_MASK                                        (0xFFUL)
#define PWM_RAMP_CFG2_PWM_RAMP_EN(N)                                          (((N)<<0)&0xFFUL)


//MACROS of register misc_cfg
#define MISC_CFG_PWM0_RAMP_MODE                                               (1<<1)
#define PWM_MISC_CFG_SYNC_MODE                                                (1<<0)


//MACROS of register pwm_status
#define PWM_STATUS_MASK                                                       (0xFFUL)
#define PWM_STATUS(N)                                                         (((N)<<0)&0xFFUL)


//MACROS of register pwm_period_cfg0
#define PWM_PERIOD_CFG0_PWM_GP_PERIOD_MASK                                    (0xFFFFUL)
#define PWM_PERIOD_CFG0_PWM_GP_PERIOD(N)                                      (((N)<<0)&0xFFFFUL)


//MACROS of register pwm_period_cfg1
#define PWM_PERIOD_CFG1_PWM_GP_PERIOD_MASK                                    (0xFFFFUL)
#define PWM_PERIOD_CFG1_PWM_GP_PERIOD(N)                                      (((N)<<0)&0xFFFFUL)


//MACROS of register pwm_period_cfg2
#define PWM_PERIOD_CFG2_PWM_GP_PERIOD_MASK                                    (0xFFFFUL)
#define PWM_PERIOD_CFG2_PWM_GP_PERIOD(N)                                      (((N)<<0)&0xFFFFUL)


//MACROS of register pwm_period_cfg3
#define PWM_PERIOD_CFG3_PWM_GP_PERIOD_MASK                                    (0xFFFFUL)
#define PWM_PERIOD_CFG3_PWM_GP_PERIOD(N)                                      (((N)<<0)&0xFFFFUL)


//MACROS of register pwm_duty_cfg0
#define PWM_DUTY_CFG0_PWM_DUTY_1_MASK                                         (0xFFFF0000UL)
#define PWM_DUTY_CFG0_PWM_DUTY_1(N)                                           (((N)<<16)&0xFFFF0000UL)
#define PWM_DUTY_CFG0_PWM_DUTY_0_MASK                                         (0xFFFFUL)
#define PWM_DUTY_CFG0_PWM_DUTY_0(N)                                           (((N)<<0)&0xFFFFUL)


//MACROS of register pwm_duty_cfg1
#define PWM_DUTY_CFG1_PWM_DUTY_1_MASK                                         (0xFFFF0000UL)
#define PWM_DUTY_CFG1_PWM_DUTY_1(N)                                           (((N)<<16)&0xFFFF0000UL)
#define PWM_DUTY_CFG1_PWM_DUTY_0_MASK                                         (0xFFFFUL)
#define PWM_DUTY_CFG1_PWM_DUTY_0(N)                                           (((N)<<0)&0xFFFFUL)


//MACROS of register pwm_duty_cfg2
#define PWM_DUTY_CFG2_PWM_DUTY_1_MASK                                         (0xFFFF0000UL)
#define PWM_DUTY_CFG2_PWM_DUTY_1(N)                                           (((N)<<16)&0xFFFF0000UL)
#define PWM_DUTY_CFG2_PWM_DUTY_0_MASK                                         (0xFFFFUL)
#define PWM_DUTY_CFG2_PWM_DUTY_0(N)                                           (((N)<<0)&0xFFFFUL)


//MACROS of register pwm_duty_cfg3
#define PWM_DUTY_CFG3_PWM_DUTY_1_MASK                                         (0xFFFF0000UL)
#define PWM_DUTY_CFG3_PWM_DUTY_1(N)                                           (((N)<<16)&0xFFFF0000UL)
#define PWM_DUTY_CFG3_PWM_DUTY_0_MASK                                         (0xFFFFUL)
#define PWM_DUTY_CFG3_PWM_DUTY_0(N)                                           (((N)<<0)&0xFFFFUL)


//MACROS of register pwm_isr
#define PWM_PWM_ISR_DUTY_RAMP_END_MASK                                        (0xFF000000UL)
#define PWM_PWM_ISR_DUTY_RAMP_END(N)                                          (((N)<<24)&0xFF000000UL)
#define PWM_ISR_PWM_END_POINT_MASK                                            (0xF00000UL)
#define PWM_ISR_PWM_END_POINT(N)                                              (((N)<<20)&0xF00000UL)
#define PWM_ISR_PWM_CENTER_POINT_MASK                                         (0xF0000UL)
#define PWM_ISR_PWM_CENTER_POINT(N)                                           (((N)<<16)&0xF0000UL)
#define PWM_ISR_PWM_FALLING_EDGE_MASK                                         (0xFF00UL)
#define PWM_ISR_PWM_FALLING_EDGE(N)                                           (((N)<<8)&0xFF00UL)
#define PWM_ISR_PWM_RISING_EDGE_MASK                                          (0xFFUL)
#define PWM_ISR_PWM_RISING_EDGE(N)                                            (((N)<<0)&0xFFUL)


//MACROS of register pwm_imr
#define PWM_PWM_IMR_DUTY_RAMP_END_MASK                                        (0xFF000000UL)
#define PWM_PWM_IMR_DUTY_RAMP_END(N)                                          (((N)<<24)&0xFF000000UL)
#define PWM_IMR_PWM_END_POINT_MASK                                            (0xF00000UL)
#define PWM_IMR_PWM_END_POINT(N)                                              (((N)<<20)&0xF00000UL)
#define PWM_IMR_PWM_CENTER_POINT_MASK                                         (0xF0000UL)
#define PWM_IMR_PWM_CENTER_POINT(N)                                           (((N)<<16)&0xF0000UL)
#define PWM_IMR_PWM_FALLING_EDGE_MASK                                         (0xFF00UL)
#define PWM_IMR_PWM_FALLING_EDGE(N)                                           (((N)<<8)&0xFF00UL)
#define PWM_IMR_PWM_RISING_EDGE_MASK                                          (0xFFUL)
#define PWM_IMR_PWM_RISING_EDGE(N)                                            (((N)<<0)&0xFFUL)


//MACROS of register pwm_irsr
#define PWM_PWM_IRSR_DUTY_RAMP_END_MASK                                       (0xFF000000UL)
#define PWM_PWM_IRSR_DUTY_RAMP_END(N)                                         (((N)<<24)&0xFF000000UL)
#define PWM_IRSR_PWM_END_POINT_MASK                                           (0xF00000UL)
#define PWM_IRSR_PWM_END_POINT(N)                                             (((N)<<20)&0xF00000UL)
#define PWM_IRSR_PWM_CENTER_POINT_MASK                                        (0xF0000UL)
#define PWM_IRSR_PWM_CENTER_POINT(N)                                          (((N)<<16)&0xF0000UL)
#define PWM_IRSR_PWM_FALLING_EDGE_MASK                                        (0xFF00UL)
#define PWM_IRSR_PWM_FALLING_EDGE(N)                                          (((N)<<8)&0xFF00UL)
#define PWM_IRSR_PWM_RISING_EDGE_MASK                                         (0xFFUL)
#define PWM_IRSR_PWM_RISING_EDGE(N)                                           (((N)<<0)&0xFFUL)


//MACROS of register pwm_icr
#define PWM_PWM_ICR_DUTY_RAMP_END_MASK                                        (0xFF000000UL)
#define PWM_PWM_ICR_DUTY_RAMP_END(N)                                          (((N)<<24)&0xFF000000UL)
#define PWM_ICR_PWM_END_POINT_MASK                                            (0xF00000UL)
#define PWM_ICR_PWM_END_POINT(N)                                              (((N)<<20)&0xF00000UL)
#define PWM_ICR_PWM_CENTER_POINT_MASK                                         (0xF0000UL)
#define PWM_ICR_PWM_CENTER_POINT(N)                                           (((N)<<16)&0xF0000UL)
#define PWM_ICR_PWM_FALLING_EDGE_MASK                                         (0xFF00UL)
#define PWM_ICR_PWM_FALLING_EDGE(N)                                           (((N)<<8)&0xFF00UL)
#define PWM_ICR_PWM_RISING_EDGE_MASK                                          (0xFFUL)
#define PWM_ICR_PWM_RISING_EDGE(N)                                            (((N)<<0)&0xFFUL)


//MACROS of register pwm_count0
#define PWM_PWM_COUNT0_COUNT_VALUE_MASK                                       (0xFFFFUL)
#define PWM_PWM_COUNT0_COUNT_VALUE(N)                                         (((N)<<0)&0xFFFFUL)


//MACROS of register pwm_count1
#define PWM_PWM_COUNT1_COUNT_VALUE_MASK                                       (0xFFFFUL)
#define PWM_PWM_COUNT1_COUNT_VALUE(N)                                         (((N)<<0)&0xFFFFUL)


//MACROS of register pwm_count2
#define PWM_PWM_COUNT2_COUNT_VALUE_MASK                                       (0xFFFFUL)
#define PWM_PWM_COUNT2_COUNT_VALUE(N)                                         (((N)<<0)&0xFFFFUL)


//MACROS of register pwm_count3
#define PWM_PWM_COUNT3_COUNT_VALUE_MASK                                       (0xFFFFUL)
#define PWM_PWM_COUNT3_COUNT_VALUE(N)                                         (((N)<<0)&0xFFFFUL)



//pwm_rev_id, offset:0x0
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  minor_rev_id                            :4; /*[3:0], RO, 4'h0, Minor Revision ID*/
        uint32_t  major_rev_id                            :4; /*[7:4], RO, 4'h1, Major Revision ID*/
        uint32_t  reserved0                               :24; /*[31:8], RO, 24'h0, */
    }b;
}pwm_rev_id_t;


//pwm_clk_div, offset:0x4
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  clk_div                                 :16; /*[15:0], RW, 16'h0, Frequency of PWM counter clock is Fpwm_clk/(clk_div). Pwm_clk is either xtal clock or pclk. And clk_div=0 is treated as clk_div = 1.*/
        uint32_t  clk_div_ld                              :1; /*[16], W1S, 1'h0, Load clk_div*/
        uint32_t  clk_sel                                 :1; /*[17], RW, 1'b0, 1'b1: select xtal clock
                                                          1'b0: select pclk */
        uint32_t  reserved0                               :14; /*[31:18], RO, 14'h0, */
    }b;
}pwm_clk_div_t;


//pwm_ctrl1, offset:0x8
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  pwm_gp_mode                             :4; /*[3:0], RW, 4'h0, PWM group mode, 1'h0: Complementary mode, 1'h1: Synchronized mode
                                                          [0]pwm04_gp_mode, pwm0_duty is used for both PWM0 and PWM4 in complementary mode.
                                                          [1]pwm15_gp_mode, pwm1_duty is used for both PWM1 and PWM5 in complementary mode.
                                                          [2]pwm26_gp_mode, pwm2_duty is used for both PWM2 and PWM6 in complementary mode.
                                                          [3]pwm37_gp_mode, pwm3_duty is used for both PWM3 and PWM7 in complementary mode.*/
        uint32_t  pwm_gp_type                             :4; /*[7:4], RW, 4'h0, PMW type, 1'h0: Edge aligned,1'h1: Center aligned;
                                                          [7]: PWM3/7's type
                                                          [6]: PWM2/6's type
                                                          [5]: PWM1/5's type
                                                          [4]: PWM0/4's type*/
        uint32_t  pwm_gp_dt_en                            :4; /*[11:8], RW, 4'h0, [  8] PWM dead-time insertion enable for PWM0 and PWM4.
                                                          [  9] PWM dead-time insertion enable for PWM1 and PWM5.
                                                          [10] PWM dead-time insertion enable for PWM2 and PWM6.
                                                          [11] PWM dead-time insertion enable for PWM3 and PWM7.
                                                          Only valid for complementary mode*/
        uint32_t  dead_time_width                         :9; /*[20:12], RW, 9'h0, The inserted dead time is dead_time_width cycles*/
        uint32_t  reserved0                               :11; /*[31:21], RO, 11'h0, */
    }b;
}pwm_ctrl1_t;


//pwm_ctrl2, offset:0xc
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  pwm_invert                              :8; /*[7:0], RW, 8'h0, [7]: PWM7 Invert output
                                                          [6]: PWM6 Invert output
                                                          [5]: PWM5 Invert output
                                                          [4]: PWM4 Invert output
                                                          [3]: PWM3 Invert output
                                                          [2]: PWM2 Invert output
                                                          [1]: PWM1 Invert output
                                                          [0]: PWM0 Invert output*/
        uint32_t  pwm0_oen_mode                           :2; /*[9:8], RW, 2'h0, */
        uint32_t  pwm1_oen_mode                           :2; /*[11:10], RW, 2'h0, */
        uint32_t  pwm2_oen_mode                           :2; /*[13:12], RW, 2'h0, */
        uint32_t  pwm3_oen_mode                           :2; /*[15:14], RW, 2'h0, */
        uint32_t  pwm4_oen_mode                           :2; /*[17:16], RW, 2'h0, */
        uint32_t  pwm5_oen_mode                           :2; /*[19:18], RW, 2'h0, */
        uint32_t  pwm6_oen_mode                           :2; /*[21:20], RW, 2'h0, */
        uint32_t  pwm7_oen_mode                           :2; /*[23:22], RW, 2'h0, 0: always output, 1:output pwm high, 2: output pwm low, 3: highz*/
        uint32_t  reserved0                               :8; /*[31:24], RO, 8'h0, */
    }b;
}pwm_ctrl2_t;


//pwm_ctrl3, offset:0x10
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  pwm_load                                :4; /*[3:0], W1S, 4'h0, [3]:PWM3/7 load
                                                          [2]:PWM2/6 load
                                                          [1]:PWM1/5 load
                                                          [0]:PWM0/4 load*/
        uint32_t  reserved0                               :28; /*[31:4], RO, 28'h0, */
    }b;
}pwm_ctrl3_t;


//pwm_ctrl4, offset:0x14
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  pwm_en                                  :8; /*[7:0], RW, 8'h0, [7]: PWM7 output enable
                                                          [6]: PWM6 output enable
                                                          [5]: PWM5 output enable
                                                          [4]: PWM4 output enable
                                                          [3]: PWM3 output enable
                                                          [2]: PWM2 output enable
                                                          [1]: PWM1 output enable
                                                          [0]: PWM0 output enable*/
        uint32_t  reserved0                               :24; /*[31:8], RO, 24'h0, */
    }b;
}pwm_ctrl4_t;


//pwm_ramp_cfg1, offset:0x18
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  pwm_duty_high_time                      :8; /*[7:0], RW, 8'h0, the time of the biggest duty value in breathing lamp mode for pwm0*/
        uint32_t  pwm_duty_low_time                       :8; /*[15:8], RW, 8'h0, the time of duty value - 0 in breathing lamp mode for pwm0*/
        uint32_t  pwm_ramp_up_step                        :8; /*[23:16], RW, 8'h0, PWM ramp up step*/
        uint32_t  pwm_ramp_down_step                      :8; /*[31:24], RW, 8'h0, PWM ramp down step*/
    }b;
}pwm_ramp_cfg1_t;


//pwm_ramp_cfg2, offset:0x1c
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  pwm_ramp_en                             :8; /*[7:0], W1S, 8'h0, [7]:PWM7 ramp enable
                                                          [6]:PWM6 ramp enable
                                                          [5]:PWM5 ramp enable
                                                          [4]:PWM4 ramp enable
                                                          [3]:PWM3 ramp enable
                                                          [2]:PWM2 ramp enable
                                                          [1]:PWM1 ramp enable
                                                          [0]:PWM0 ramp enable*/
        uint32_t  pwm0_ramp_stop                          :1; /*[8], W1S, 1'b0, In breathing lamp mode, to stop pwm0*/
        uint32_t  reserved0                               :23; /*[31:9], RO, 23'h0, */
    }b;
}pwm_ramp_cfg2_t;


//misc_cfg, offset:0x20
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  sync_mode                               :1; /*[0], RW, 1'b0, register sync mode,1: immediately udpate, 0: update at the current pwm period end*/
        uint32_t  pwm0_ramp_mode                          :1; /*[1], RW, 1'b0, 0: simple ramp
                                                          1: breathing lamp*/
        uint32_t  reserved0                               :30; /*[31:2], RO, 30'h0, */
    }b;
}pwm_misc_cfg_t;


//pwm_status, offset:0x24
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  pwm_status                              :8; /*[7:0], RO, 8'h0, PWM status, 0: idle, 1:runing
                                                          [7]:PWM7 status
                                                          [6]:PWM6 status
                                                          [5]:PWM5 status
                                                          [4]:PWM4 status
                                                          [3]:PWM3 status
                                                          [2]:PWM2 stauts
                                                          [1]:PWM1 status
                                                          [0]:PWM0 status*/
        uint32_t  reserved0                               :24; /*[31:8], RO, 24'h0, */
    }b;
}pwm_status_t;


//pwm_period_cfg0, offset:0x30
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  pwm_gp_period                           :16; /*[15:0], RW, 16'h0, PWM group period cycles. When pwm_gp_type is 0, i.e. edge-aligned type, the real pwm period is (pwm_gp_period+1) cycles;When pwm_gp_type is 1, i.e. center-aligned type, the real centered pwm period is 2*pwm_gp_period cycles*/
        uint32_t  reserved0                               :16; /*[31:16], RO, 16'h0, */
    }b;
}pwm_period_cfg0_t;


//pwm_period_cfg1, offset:0x34
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  pwm_gp_period                           :16; /*[15:0], RW, 16'h0, PWM group period cycles. When pwm_gp_type is 0, i.e. edge-aligned type, the real pwm period is (pwm_gp_period+1) cycles;When pwm_gp_type is 1, i.e. center-aligned type, the real centered pwm period is 2*pwm_gp_period cycles*/
        uint32_t  reserved0                               :16; /*[31:16], RO, 16'h0, */
    }b;
}pwm_period_cfg1_t;


//pwm_period_cfg2, offset:0x38
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  pwm_gp_period                           :16; /*[15:0], RW, 16'h0, PWM group period cycles. When pwm_gp_type is 0, i.e. edge-aligned type, the real pwm period is (pwm_gp_period+1) cycles;When pwm_gp_type is 1, i.e. center-aligned type, the real centered pwm period is 2*pwm_gp_period cycles*/
        uint32_t  reserved0                               :16; /*[31:16], RO, 16'h0, */
    }b;
}pwm_period_cfg2_t;


//pwm_period_cfg3, offset:0x3c
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  pwm_gp_period                           :16; /*[15:0], RW, 16'h0, PWM group period cycles. When pwm_gp_type is 0, i.e. edge-aligned type, the real pwm period is (pwm_gp_period+1) cycles;When pwm_gp_type is 1, i.e. center-aligned type, the real centered pwm period is 2*pwm_gp_period cycles*/
        uint32_t  reserved0                               :16; /*[31:16], RO, 16'h0, */
    }b;
}pwm_period_cfg3_t;


//pwm_duty_cfg0, offset:0x40
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  pwm_duty_0                              :16; /*[15:0], RW, 16'h0, PWM 0 duty cycles*/
        uint32_t  pwm_duty_1                              :16; /*[31:16], RW, 16'h0, PWM 4 duty cycles*/
    }b;
}pwm_duty_cfg0_t;


//pwm_duty_cfg1, offset:0x44
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  pwm_duty_0                              :16; /*[15:0], RW, 16'h0, PWM 1 duty cycles*/
        uint32_t  pwm_duty_1                              :16; /*[31:16], RW, 16'h0, PWM 5 duty cycles*/
    }b;
}pwm_duty_cfg1_t;


//pwm_duty_cfg2, offset:0x48
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  pwm_duty_0                              :16; /*[15:0], RW, 16'h0, PWM 2 duty cycles*/
        uint32_t  pwm_duty_1                              :16; /*[31:16], RW, 16'h0, PWM 6 duty cycles*/
    }b;
}pwm_duty_cfg2_t;


//pwm_duty_cfg3, offset:0x4c
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  pwm_duty_0                              :16; /*[15:0], RW, 16'h0, PWM 3 duty cycles*/
        uint32_t  pwm_duty_1                              :16; /*[31:16], RW, 16'h0, PWM 7 duty cycles*/
    }b;
}pwm_duty_cfg3_t;


//pwm_isr, offset:0x50
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  pwm_rising_edge                         :8; /*[7:0], RO, 8'h0, [7]: PWM7 rising edge
                                                          [6]: PWM6 rising edge
                                                          [5]: PWM5 rising edge
                                                          [4]: PWM4 rising edge
                                                          [3]: PWM3 rising edge
                                                          [2]: PWM2 rising edge
                                                          [1]: PWM1 rising edge
                                                          [0]: PWM0 rising edge*/
        uint32_t  pwm_falling_edge                        :8; /*[15:8], RO, 8'h0, [7]: PWM7 falling edge
                                                          [6]: PWM6 falling edge
                                                          [5]: PWM5 falling edge
                                                          [4]: PWM4 falling edge
                                                          [3]: PWM3 falling edge
                                                          [2]: PWM2 falling edge
                                                          [1]: PWM1 falling edge
                                                          [0]: PWM0 falling edge*/
        uint32_t  pwm_center_point                        :4; /*[19:16], RO, 4'h0, [3]: PWM group37 center point
                                                          [2]: PWM group26 center point
                                                          [1]: PWM group15 center point
                                                          [0]: PWM group04 center point*/
        uint32_t  pwm_end_point                           :4; /*[23:20], RO, 4'h0, [3]: PWM group37 end point
                                                          [2]: PWM group26 end point
                                                          [1]: PWM group15 end point
                                                          [0]: PWM group04 end point*/
        uint32_t  duty_ramp_end                           :8; /*[31:24], RO, 8'h0, [7]: PWM7 duty ramp end point
                                                          [6]: PWM6 duty ramp end point
                                                          [5]: PWM5 duty ramp end point
                                                          [4]: PWM4 duty ramp end point
                                                          [3]: PWM3 duty ramp end point
                                                          [2]: PWM2 duty ramp end point
                                                          [1]: PWM1 duty ramp end point
                                                          [0]: PWM0 duty ramp end point*/
    }b;
}pwm_isr_t;


//pwm_imr, offset:0x54
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  pwm_rising_edge                         :8; /*[7:0], RW, 8'h0, [7]: PWM7 rising edge
                                                          [6]: PWM6 rising edge
                                                          [5]: PWM5 rising edge
                                                          [4]: PWM4 rising edge
                                                          [3]: PWM3 rising edge
                                                          [2]: PWM2 rising edge
                                                          [1]: PWM1 rising edge
                                                          [0]: PWM0 rising edge*/
        uint32_t  pwm_falling_edge                        :8; /*[15:8], RW, 8'h0, [7]: PWM7 falling edge
                                                          [6]: PWM6 falling edge
                                                          [5]: PWM5 falling edge
                                                          [4]: PWM4 falling edge
                                                          [3]: PWM3 falling edge
                                                          [2]: PWM2 falling edge
                                                          [1]: PWM1 falling edge
                                                          [0]: PWM0 falling edge*/
        uint32_t  pwm_center_point                        :4; /*[19:16], RW, 4'h0, [3]: PWM group37 center point
                                                          [2]: PWM group26 center point
                                                          [1]: PWM group15 center point
                                                          [0]: PWM group04 center point*/
        uint32_t  pwm_end_point                           :4; /*[23:20], RW, 4'h0, [3]: PWM group37 end point
                                                          [2]: PWM group26 end point
                                                          [1]: PWM group15 end point
                                                          [0]: PWM group04 end point*/
        uint32_t  duty_ramp_end                           :8; /*[31:24], RW, 8'h0, [7]: PWM7 duty ramp end point
                                                          [6]: PWM6 duty ramp end point
                                                          [5]: PWM5 duty ramp end point
                                                          [4]: PWM4 duty ramp end point
                                                          [3]: PWM3 duty ramp end point
                                                          [2]: PWM2 duty ramp end point
                                                          [1]: PWM1 duty ramp end point
                                                          [0]: PWM0 duty ramp end point*/
    }b;
}pwm_imr_t;


//pwm_irsr, offset:0x58
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  pwm_rising_edge                         :8; /*[7:0], RO, 8'h0, [7]: PWM7 rising edge
                                                          [6]: PWM6 rising edge
                                                          [5]: PWM5 rising edge
                                                          [4]: PWM4 rising edge
                                                          [3]: PWM3 rising edge
                                                          [2]: PWM2 rising edge
                                                          [1]: PWM1 rising edge
                                                          [0]: PWM0 rising edge*/
        uint32_t  pwm_falling_edge                        :8; /*[15:8], RO, 8'h0, [7]: PWM7 falling edge
                                                          [6]: PWM6 falling edge
                                                          [5]: PWM5 falling edge
                                                          [4]: PWM4 falling edge
                                                          [3]: PWM3 falling edge
                                                          [2]: PWM2 falling edge
                                                          [1]: PWM1 falling edge
                                                          [0]: PWM0 falling edge*/
        uint32_t  pwm_center_point                        :4; /*[19:16], RO, 4'h0, [3]: PWM group37 center point
                                                          [2]: PWM group26 center point
                                                          [1]: PWM group15 center point
                                                          [0]: PWM group04 center point*/
        uint32_t  pwm_end_point                           :4; /*[23:20], RO, 4'h0, [3]: PWM group37 end point
                                                          [2]: PWM group26 end point
                                                          [1]: PWM group15 end point
                                                          [0]: PWM group04 end point*/
        uint32_t  duty_ramp_end                           :8; /*[31:24], RO, 8'h0, [7]: PWM7 duty ramp end point
                                                          [6]: PWM6 duty ramp end point
                                                          [5]: PWM5 duty ramp end point
                                                          [4]: PWM4 duty ramp end point
                                                          [3]: PWM3 duty ramp end point
                                                          [2]: PWM2 duty ramp end point
                                                          [1]: PWM1 duty ramp end point
                                                          [0]: PWM0 duty ramp end point*/
    }b;
}pwm_irsr_t;


//pwm_icr, offset:0x5c
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  pwm_rising_edge                         :8; /*[7:0], W1S, 8'h0, [7]: PWM7 rising edge
                                                          [6]: PWM6 rising edge
                                                          [5]: PWM5 rising edge
                                                          [4]: PWM4 rising edge
                                                          [3]: PWM3 rising edge
                                                          [2]: PWM2 rising edge
                                                          [1]: PWM1 rising edge
                                                          [0]: PWM0 rising edge*/
        uint32_t  pwm_falling_edge                        :8; /*[15:8], W1S, 8'h0, [7]: PWM7 falling edge
                                                          [6]: PWM6 falling edge
                                                          [5]: PWM5 falling edge
                                                          [4]: PWM4 falling edge
                                                          [3]: PWM3 falling edge
                                                          [2]: PWM2 falling edge
                                                          [1]: PWM1 falling edge
                                                          [0]: PWM0 falling edge*/
        uint32_t  pwm_center_point                        :4; /*[19:16], W1S, 4'h0, [3]: PWM group37 center point
                                                          [2]: PWM group26 center point
                                                          [1]: PWM group15 center point
                                                          [0]: PWM group04 center point*/
        uint32_t  pwm_end_point                           :4; /*[23:20], W1S, 4'h0, [3]: PWM group37 end point
                                                          [2]: PWM group26 end point
                                                          [1]: PWM group15 end point
                                                          [0]: PWM group04 end point*/
        uint32_t  duty_ramp_end                           :8; /*[31:24], W1S, 8'h0, [7]: PWM7 duty ramp end point
                                                          [6]: PWM6 duty ramp end point
                                                          [5]: PWM5 duty ramp end point
                                                          [4]: PWM4 duty ramp end point
                                                          [3]: PWM3 duty ramp end point
                                                          [2]: PWM2 duty ramp end point
                                                          [1]: PWM1 duty ramp end point
                                                          [0]: PWM0 duty ramp end point*/
    }b;
}pwm_icr_t;


//pwm_count0, offset:0x60
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  count_value                             :16; /*[15:0], RO, 16'h0, pwm group0 timer count value*/
        uint32_t  reserved0                               :16; /*[31:16], RO, 16'h0, */
    }b;
}pwm_count0_t;


//pwm_count1, offset:0x64
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  count_value                             :16; /*[15:0], RO, 16'h0, pwm group1 timer count value*/
        uint32_t  reserved0                               :16; /*[31:16], RO, 16'h0, */
    }b;
}pwm_count1_t;


//pwm_count2, offset:0x68
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  count_value                             :16; /*[15:0], RO, 16'h0, pwm group2 timer count value*/
        uint32_t  reserved0                               :16; /*[31:16], RO, 16'h0, */
    }b;
}pwm_count2_t;


//pwm_count3, offset:0x6c
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  count_value                             :16; /*[15:0], RO, 16'h0, pwm group3 timer count value*/
        uint32_t  reserved0                               :16; /*[31:16], RO, 16'h0, */
    }b;
}pwm_count3_t;

typedef struct
{
    volatile    pwm_rev_id_t                            pwm_rev_id;
    volatile    pwm_clk_div_t                           pwm_clk_div;
    volatile    pwm_ctrl1_t                             pwm_ctrl1;
    volatile    pwm_ctrl2_t                             pwm_ctrl2;
    volatile    pwm_ctrl3_t                             pwm_ctrl3;
    volatile    pwm_ctrl4_t                             pwm_ctrl4;
    volatile    pwm_ramp_cfg1_t                         pwm_ramp_cfg1;
    volatile    pwm_ramp_cfg2_t                         pwm_ramp_cfg2;
    volatile    pwm_misc_cfg_t                          misc_cfg;
    volatile    pwm_status_t                            pwm_status;
    volatile    reg_rsvd_space_t                        reserved0[2];
    volatile    pwm_period_cfg0_t                       pwm_period_cfg[4];
	volatile 	pwm_duty_cfg0_t                         pwm_duty_cfg[4];
    volatile    pwm_isr_t                               pwm_isr;
    volatile    pwm_imr_t                               pwm_imr;
    volatile    pwm_irsr_t                              pwm_irsr;
    volatile    pwm_icr_t                               pwm_icr;
	volatile    pwm_count0_t                            pwm_count[4];

}hwp_pwm_t;

#endif
