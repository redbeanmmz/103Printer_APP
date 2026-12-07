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
 * @file     _reg_gpio.h
 *
 * @brief    -
 *
 *****************************************************************************
 */

#ifndef __REG_GPIO_H__
#define __REG_GPIO_H__



//MACROS of register DATA_CFG
#define GPIO_DATA_CFG_DATA_MASK                                               (0x3FFFFFUL)
#define GPIO_DATA_CFG_DATA(N)                                                 (((N)<<0)&0x3FFFFFUL)


//MACROS of register DATAOUT_CFG
#define GPIO_DATAOUT_CFG_DATAOUT_MASK                                         (0x3FFFFFUL)
#define GPIO_DATAOUT_CFG_DATAOUT(N)                                           (((N)<<0)&0x3FFFFFUL)


//MACROS of register OUTENSET_CFG
#define GPIO_OUTENSET_CFG_OUTENSET_MASK                                       (0x3FFFFFUL)
#define GPIO_OUTENSET_CFG_OUTENSET(N)                                         (((N)<<0)&0x3FFFFFUL)


//MACROS of register OUTENCLR_CFG
#define GPIO_OUTENCLR_CFG_OUTENCLR_MASK                                       (0x3FFFFFUL)
#define GPIO_OUTENCLR_CFG_OUTENCLR(N)                                         (((N)<<0)&0x3FFFFFUL)


//MACROS of register ALTFUNCSET_CFG
#define GPIO_ALTFUNCSET_CFG_ALTFUNCSET_MASK                                   (0x3FFFFFUL)
#define GPIO_ALTFUNCSET_CFG_ALTFUNCSET(N)                                     (((N)<<0)&0x3FFFFFUL)


//MACROS of register ALTFUNCCLR_CFG
#define GPIO_ALTFUNCCLR_CFG_ALTFUNCCLR_MASK                                   (0x3FFFFFUL)
#define GPIO_ALTFUNCCLR_CFG_ALTFUNCCLR(N)                                     (((N)<<0)&0x3FFFFFUL)


//MACROS of register INTENSET_CFG
#define GPIO_INTENSET_CFG_INTENSET_MASK                                       (0x3FFFFFUL)
#define GPIO_INTENSET_CFG_INTENSET(N)                                         (((N)<<0)&0x3FFFFFUL)


//MACROS of register INTENCLR_CFG
#define GPIO_INTENCLR_CFG_INTENCLR_MASK                                       (0x3FFFFFUL)
#define GPIO_INTENCLR_CFG_INTENCLR(N)                                         (((N)<<0)&0x3FFFFFUL)


//MACROS of register INTTYPESET_CFG
#define GPIO_INTTYPESET_CFG_INTTYPESET_MASK                                   (0x3FFFFFUL)
#define GPIO_INTTYPESET_CFG_INTTYPESET(N)                                     (((N)<<0)&0x3FFFFFUL)


//MACROS of register INTTYPECLR_CFG
#define GPIO_INTTYPECLR_CFG_INTTYPECLR_MASK                                   (0x3FFFFFUL)
#define GPIO_INTTYPECLR_CFG_INTTYPECLR(N)                                     (((N)<<0)&0x3FFFFFUL)


//MACROS of register INTPOLSET_CFG
#define GPIO_INTPOLSET_CFG_INTPOLSET_MASK                                     (0x3FFFFFUL)
#define GPIO_INTPOLSET_CFG_INTPOLSET(N)                                       (((N)<<0)&0x3FFFFFUL)


//MACROS of register INTPOLCLR_CFG
#define GPIO_INTPOLCLR_CFG_INTPOLCLR_MASK                                     (0x3FFFFFUL)
#define GPIO_INTPOLCLR_CFG_INTPOLCLR(N)                                       (((N)<<0)&0x3FFFFFUL)


//MACROS of register INTSTATUS
#define GPIO_INTSTATUS_STATUS_CLEAR_MASK                                      (0x3FFFFFUL)
#define GPIO_INTSTATUS_STATUS_CLEAR(N)                                        (((N)<<0)&0x3FFFFFUL)


//MACROS of register MASKLOWBYTE_CFG
#define GPIO_MASKLOWBYTE_CFG_MASKBYTE2_MASK                                   (0x3F0000UL)
#define GPIO_MASKLOWBYTE_CFG_MASKBYTE2(N)                                     (((N)<<16)&0x3F0000UL)
#define GPIO_MASKLOWBYTE_CFG_MASKBYTE1_MASK                                   (0xFF00UL)
#define GPIO_MASKLOWBYTE_CFG_MASKBYTE1(N)                                     (((N)<<8)&0xFF00UL)
#define GPIO_MASKLOWBYTE_CFG_MASKBYTE0_MASK                                   (0xFFUL)
#define GPIO_MASKLOWBYTE_CFG_MASKBYTE0(N)                                     (((N)<<0)&0xFFUL)


//MACROS of register PID4_STATUS
#define GPIO_PID4_STATUS_PID4_MASK                                            (0xFFUL)
#define GPIO_PID4_STATUS_PID4(N)                                              (((N)<<0)&0xFFUL)


//MACROS of register PID5_STATUS
#define GPIO_PID5_STATUS_PID5_MASK                                            (0xFFUL)
#define GPIO_PID5_STATUS_PID5(N)                                              (((N)<<0)&0xFFUL)


//MACROS of register PID6_STATUS
#define GPIO_PID6_STATUS_PID6_MASK                                            (0xFFUL)
#define GPIO_PID6_STATUS_PID6(N)                                              (((N)<<0)&0xFFUL)


//MACROS of register PID7_STATUS
#define GPIO_PID7_STATUS_PID7_MASK                                            (0xFFUL)
#define GPIO_PID7_STATUS_PID7(N)                                              (((N)<<0)&0xFFUL)


//MACROS of register PID0_STATUS
#define GPIO_PID0_STATUS_PID0_MASK                                            (0xFFUL)
#define GPIO_PID0_STATUS_PID0(N)                                              (((N)<<0)&0xFFUL)


//MACROS of register PID1_STATUS
#define GPIO_PID1_STATUS_PID1_MASK                                            (0xFFUL)
#define GPIO_PID1_STATUS_PID1(N)                                              (((N)<<0)&0xFFUL)


//MACROS of register PID2_STATUS
#define GPIO_PID2_STATUS_PID2_MASK                                            (0xFFUL)
#define GPIO_PID2_STATUS_PID2(N)                                              (((N)<<0)&0xFFUL)


//MACROS of register PID3_STATUS
#define GPIO_PID3_STATUS_PID3_MASK                                            (0xFFUL)
#define GPIO_PID3_STATUS_PID3(N)                                              (((N)<<0)&0xFFUL)


//MACROS of register CID0_STATUS
#define GPIO_CID0_STATUS_CID0_MASK                                            (0xFFUL)
#define GPIO_CID0_STATUS_CID0(N)                                              (((N)<<0)&0xFFUL)


//MACROS of register CID1_STATUS
#define GPIO_CID1_STATUS_CID1_MASK                                            (0xFFUL)
#define GPIO_CID1_STATUS_CID1(N)                                              (((N)<<0)&0xFFUL)


//MACROS of register CID2_STATUS
#define GPIO_CID2_STATUS_CID2_MASK                                            (0xFFUL)
#define GPIO_CID2_STATUS_CID2(N)                                              (((N)<<0)&0xFFUL)


//MACROS of register CID3_STATUS
#define GPIO_CID3_STATUS_CID3_MASK                                            (0xFFUL)
#define GPIO_CID3_STATUS_CID3(N)                                              (((N)<<0)&0xFFUL)



//data_cfg, offset:0x0
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  data                                    :22; /*[21:0], RW, 22'h0, Data value [21:0]:
                                                          Read Sampled at pin.
                                                          Write To data output register.
                                                          Read back value goes through double flip-flop
                                                          synchronization logic with a delay of two cycles.*/
        uint32_t  reserved0                               :10; /*[31:22], RO, 10'h0, */
    }b;
}gpio_data_cfg_t;


//dataout_cfg, offset:0x4
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  dataout                                 :22; /*[21:0], RW, 22'h0, Data output Register value [21:0]:
                                                          Read Current value of data output register.
                                                          Write To data output register*/
        uint32_t  reserved0                               :10; /*[31:22], RO, 10'h0, */
    }b;
}gpio_dataout_cfg_t;


//outenset_cfg, offset:0x10
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  outenset                                :22; /*[21:0], RW, 22'h0, Output enable set [21:0]:
                                                          Write 1 Set the output enable bit.
                                                          0 No effect.
                                                          Read back 0 Indicates the signal
                                                          direction as input.
                                                          1 Indicates the signal
                                                          direction as output.*/
        uint32_t  reserved0                               :10; /*[31:22], RO, 10'h0, */
    }b;
}gpio_outenset_cfg_t;


//outenclr_cfg, offset:0x14
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  outenclr                                :22; /*[21:0], RW, 22'h0, Output enable clear [21:0]:
                                                          Write 1 Clears the output enable
                                                          bit.
                                                          0 No effect.
                                                          Read back 0 Indicates the signal
                                                          direction as input.
                                                          1 Indicates the signal
                                                          direction as output.*/
        uint32_t  reserved0                               :10; /*[31:22], RO, 10'h0, */
    }b;
}gpio_outenclr_cfg_t;


//altfuncset_cfg, offset:0x18
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  altfuncset                              :22; /*[21:0], RW, 22'h0, Alternative function set [15:0]:
                                                          Write 1 Sets the ALTFUNC bit.
                                                          0 No effect.
                                                          Read back 0 For I/O.
                                                          1 For an alternate function.*/
        uint32_t  reserved0                               :10; /*[31:22], RO, 10'h0, */
    }b;
}gpio_altfuncset_cfg_t;


//altfuncclr_cfg, offset:0x1c
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  altfuncclr                              :22; /*[21:0], RW, 22'h0, Output enable clear [21:0]:
                                                          Write 1 Clears the output enable
                                                          bit.
                                                          0 No effect.
                                                          Read back 0 Indicates the signal
                                                          direction as input.
                                                          1 Indicates the signal
                                                          direction as output.*/
        uint32_t  reserved0                               :10; /*[31:22], RO, 10'h0, */
    }b;
}gpio_altfuncclr_cfg_t;


//intenset_cfg, offset:0x20
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  intenset                                :22; /*[21:0], RW, 22'h0, Interrupt enable set [21:0]:
                                                          Write 1 Sets the enable bit.
                                                          0 No effect.
                                                          Read back 0 Interrupt disabled.
                                                          1 Interrupt enabled.*/
        uint32_t  reserved0                               :10; /*[31:22], RO, 10'h0, */
    }b;
}gpio_intenset_cfg_t;


//intenclr_cfg, offset:0x24
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  intenclr                                :22; /*[21:0], RW, 22'h0, Interrupt enable clear [21:0]:
                                                          Write 1 Clear the enable bit.
                                                          0 No effect.
                                                          Read back 0 Interrupt disabled.
                                                          1 Interrupt enabled*/
        uint32_t  reserved0                               :10; /*[31:22], RO, 10'h0, */
    }b;
}gpio_intenclr_cfg_t;


//inttypeset_cfg, offset:0x28
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  inttypeset                              :22; /*[21:0], RW, 22'h0, Interrupt type set [21:0]:
                                                          Write 1 Sets the interrupt type bit.
                                                          0 No effect.
                                                          Read back 0 For LOW or HIGH level.
                                                          1 For falling edge or rising
                                                          edge.*/
        uint32_t  reserved0                               :10; /*[31:22], RO, 10'h0, */
    }b;
}gpio_inttypeset_cfg_t;


//inttypeclr_cfg, offset:0x2c
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  inttypeclr                              :22; /*[21:0], RW, 22'h0, Interrupt type clear [21:0]:
                                                          Write 1 Clears the interrupt type
                                                          bit.
                                                          0 No effect.
                                                          Read back 0 For LOW or HIGH level.
                                                          1 For falling edge or rising
                                                          edge.*/
        uint32_t  reserved0                               :10; /*[31:22], RO, 10'h0, */
    }b;
}gpio_inttypeclr_cfg_t;


//intpolset_cfg, offset:0x30
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  intpolset                               :22; /*[21:0], RW, 22'h0, Polarity-level, edge IRQ configuration [15:0]:
                                                          Write 1 Sets the interrupt polarity
                                                          bit.
                                                          0 No effect.
                                                          Read back 0 For LOW level or falling
                                                          edge.
                                                          1 For HIGH level or rising
                                                          edge.*/
        uint32_t  reserved0                               :10; /*[31:22], RO, 10'h0, */
    }b;
}gpio_intpolset_cfg_t;


//intpolclr_cfg, offset:0x34
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  intpolclr                               :22; /*[21:0], RW, 22'h0, Polarity-level, edge IRQ configuration [21:0]:
                                                          Write 1 Clears the interrupt
                                                          polarity bit.
                                                          0 No effect.
                                                          Read back 0 For LOW level or falling
                                                          edge.
                                                          1 For HIGH level or rising
                                                          edge*/
        uint32_t  reserved0                               :10; /*[31:22], RO, 10'h0, */
    }b;
}gpio_intpolclr_cfg_t;


//intstatus, offset:0x38
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  status_clear                            :22; /*[21:0], RW, 22'h0, Write one to clear interrupt request:
                                                          Write [15:0] IRQ status clear Register. 
                                                          Write:
                                                          1 To clear the interrupt 
                                                          request.
                                                          0 No effect.
                                                          Read back [15:0] IRQ status Register.*/
        uint32_t  reserved0                               :10; /*[31:22], RO, 10'h0, */
    }b;
}gpio_intstatus_t;


//masklowbyte_cfg, offset:0x400
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  maskbyte0                               :8; /*[7:0], RW, 8'h0, Lower eight bits masked access. Bits[9:2] of the
                                                          address value are used as enable bit mask for the
                                                          access:
                                                          [31:24] Not used. RAZ/WI.
                                                          [23:0] Data for lower byte access, with
                                                          bits[9:2] of address value used as
                                                          enable mask for each bit.*/
        uint32_t  maskbyte1                               :8; /*[15:8], RW, 8'h0, */
        uint32_t  maskbyte2                               :6; /*[21:16], RW, 6'h0, */
        uint32_t  reserved0                               :10; /*[31:22], RO, 10'h0, */
    }b;
}gpio_masklowbyte_cfg_t;


//pid4_status, offset:0xfd0
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  pid4                                    :8; /*[7:0], RO, 8'h4, Peripheral ID Register 4:
                                                          [7:4] Block count.
                                                          [3:0] jep106_c_code.*/
        uint32_t  reserved0                               :24; /*[31:8], RO, 24'h0, */
    }b;
}gpio_pid4_status_t;


//pid5_status, offset:0xfd4
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  pid5                                    :8; /*[7:0], RO, 8'h0, Peripheral ID Register 5.*/
        uint32_t  reserved0                               :24; /*[31:8], RO, 24'h0, */
    }b;
}gpio_pid5_status_t;


//pid6_status, offset:0xfd8
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  pid6                                    :8; /*[7:0], RO, 8'h0, Peripheral ID Register 6*/
        uint32_t  reserved0                               :24; /*[31:8], RO, 24'h0, */
    }b;
}gpio_pid6_status_t;


//pid7_status, offset:0xfdc
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  pid7                                    :8; /*[7:0], RO, 8'h0, Peripheral ID Register 7.*/
        uint32_t  reserved0                               :24; /*[31:8], RO, 24'h0, */
    }b;
}gpio_pid7_status_t;


//pid0_status, offset:0xfe0
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  pid0                                    :8; /*[7:0], RO, 8'h20, Peripheral ID Register 0:
                                                          [7:0] Part number[7:0]*/
        uint32_t  reserved0                               :24; /*[31:8], RO, 24'h0, */
    }b;
}gpio_pid0_status_t;


//pid1_status, offset:0xfe4
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  pid1                                    :8; /*[7:0], RO, 8'hB8, Peripheral ID Register 1:
                                                          [7:4] jep106_id_3_0.
                                                          [3:0] Part number[11:8].*/
        uint32_t  reserved0                               :24; /*[31:8], RO, 24'h0, */
    }b;
}gpio_pid1_status_t;


//pid2_status, offset:0xfe8
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  pid2                                    :8; /*[7:0], RO, 8'h1B, Peripheral ID Register 2:
                                                          [7:4] Revision.
                                                          [3] jedec_used.
                                                          [2:0] jep106_id_6_4.*/
        uint32_t  reserved0                               :24; /*[31:8], RO, 24'h0, */
    }b;
}gpio_pid2_status_t;


//pid3_status, offset:0xfec
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  pid3                                    :8; /*[7:0], RO, 8'h00, Peripheral ID Register 3:
                                                          7:4] ECO revision number.
                                                          3:0] Customer modification number*/
        uint32_t  reserved0                               :24; /*[31:8], RO, 24'h0, */
    }b;
}gpio_pid3_status_t;


//cid0_status, offset:0xff0
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  cid0                                    :8; /*[7:0], RO, 8'h0D, Component ID Register 0.*/
        uint32_t  reserved0                               :24; /*[31:8], RO, 24'h0, */
    }b;
}gpio_cid0_status_t;


//cid1_status, offset:0xff4
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  cid1                                    :8; /*[7:0], RO, 8'hF0, Component ID Register 1.*/
        uint32_t  reserved0                               :24; /*[31:8], RO, 24'h0, */
    }b;
}gpio_cid1_status_t;


//cid2_status, offset:0xff8
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  cid2                                    :8; /*[7:0], RO, 8'h05, Component ID Register 2.*/
        uint32_t  reserved0                               :24; /*[31:8], RO, 24'h0, */
    }b;
}gpio_cid2_status_t;


//cid3_status, offset:0xffc
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  cid3                                    :8; /*[7:0], RO, 8'hB1, Component ID Register 3.*/
        uint32_t  reserved0                               :24; /*[31:8], RO, 24'h0, */
    }b;
}gpio_cid3_status_t;

typedef struct
{
    volatile    gpio_data_cfg_t                         data_cfg;
    volatile    gpio_dataout_cfg_t                      dataout_cfg;
    volatile    reg_rsvd_space_t                        reserved0[2];
    volatile    gpio_outenset_cfg_t                     outenset_cfg;
    volatile    gpio_outenclr_cfg_t                     outenclr_cfg;
    volatile    gpio_altfuncset_cfg_t                   altfuncset_cfg;
    volatile    gpio_altfuncclr_cfg_t                   altfuncclr_cfg;
    volatile    gpio_intenset_cfg_t                     intenset_cfg;
    volatile    gpio_intenclr_cfg_t                     intenclr_cfg;
    volatile    gpio_inttypeset_cfg_t                   inttypeset_cfg;
    volatile    gpio_inttypeclr_cfg_t                   inttypeclr_cfg;
    volatile    gpio_intpolset_cfg_t                    intpolset_cfg;
    volatile    gpio_intpolclr_cfg_t                    intpolclr_cfg;
    volatile    gpio_intstatus_t                        intstatus;
    volatile    reg_rsvd_space_t                        reserved1[241];
    volatile    gpio_masklowbyte_cfg_t                  masklowbyte_cfg;
    volatile    reg_rsvd_space_t                        reserved2[755];
    volatile    gpio_pid4_status_t                      pid4_status;
    volatile    gpio_pid5_status_t                      pid5_status;
    volatile    gpio_pid6_status_t                      pid6_status;
    volatile    gpio_pid7_status_t                      pid7_status;
    volatile    gpio_pid0_status_t                      pid0_status;
    volatile    gpio_pid1_status_t                      pid1_status;
    volatile    gpio_pid2_status_t                      pid2_status;
    volatile    gpio_pid3_status_t                      pid3_status;
    volatile    gpio_cid0_status_t                      cid0_status;
    volatile    gpio_cid1_status_t                      cid1_status;
    volatile    gpio_cid2_status_t                      cid2_status;
    volatile    gpio_cid3_status_t                      cid3_status;
}hwp_gpio_t;

#endif
