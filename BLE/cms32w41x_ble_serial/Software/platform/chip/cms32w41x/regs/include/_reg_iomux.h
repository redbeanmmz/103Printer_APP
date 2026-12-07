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
 * @file    _reg_iomux.h
 *
 * @brief    -
 *
 *****************************************************************************
*/

#ifndef __REG_IOMUX_H__
#define __REG_IOMUX_H__


//MACROS of register cfg
#define IOMUX_CFG_PDN                                                         (1<<22)
#define IOMUX_CFG_DRV_MASK                                                    (0x300000UL)
#define IOMUX_CFG_DRV(N)                                                      (((N)<<20)&0x300000UL)
#define IOMUX_CFG_RSEL_MASK                                                   (0x30000UL)
#define IOMUX_CFG_RSEL(N)                                                     (((N)<<16)&0x30000UL)
#define IOMUX_CFG_PULL_FORCE                                                  (1<<14)
#define IOMUX_CFG_PD_REG                                                      (1<<13)
#define IOMUX_CFG_PU_REG                                                      (1<<12)
#define IOMUX_CFG_OEN_FORCE                                                   (1<<11)
#define IOMUX_CFG_OEN_REG                                                     (1<<10)
#define IOMUX_CFG_OUT_FORCE                                                   (1<<9)
#define IOMUX_CFG_OUT_REG                                                     (1<<8)
#define IOMUX_CFG_FUNC_SEL_MASK                                               (0x1FUL)
#define IOMUX_CFG_FUNC_SEL(N)                                                 (((N)<<0)&0x1FUL)



//cfg, offset:0x0
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  func_sel                                :5; /*[4:0], RW, 5'h0, pad functional selection*/
        uint32_t  reserved3                               :3; /*[7:5], RO, 3'h0, */
        uint32_t  out_reg                                 :1; /*[8], RW, 1'h0, out force value*/
        uint32_t  out_force                               :1; /*[9], RW, 1'h0, out value force selection
                                                          1'b1: use out_reg
                                                          1'b0: use functional out*/
        uint32_t  oen_reg                                 :1; /*[10], RW, 1'h0, oen force value
                                                          1: Input
                                                          0: Ouptut*/
        uint32_t  oen_force                               :1; /*[11], RW, 1'h0, oen value force selection
                                                          1'b1: use oen_reg
                                                          1'b0: use functional oen*/
        uint32_t  pu_reg                                  :1; /*[12], RW, 1'h0, pu force value*/
        uint32_t  pd_reg                                  :1; /*[13], RW, 1'h0, pd force value*/
        uint32_t  pull_force                              :1; /*[14], RW, 1'h0, pull up/down value force selection
                                                          1'b1: use pu_reg/pd_reg
                                                          1'b0: use functional pu/pd*/
        uint32_t  reserved2                               :1; /*[15], RO, 1'h0, */
        uint32_t  rsel                                    :2; /*[17:16], RW, 2'h0, resistor adjust control bits, 00:167K, 11:12K*/
        uint32_t  reserved1                               :2; /*[19:18], RO, 2'h0, */
        uint32_t  drv                                     :2; /*[21:20], RW, 2'h2, drive strength*/
        uint32_t  pdn                                     :1; /*[22], RW, 1'h1, power up*/
        uint32_t  reserved0                               :9; /*[31:23], RO, 9'h0, */
    }b;
}iomux_cfg_t;

typedef struct
{
    volatile    iomux_cfg_t                             cfg[22];
}hwp_iomux_t;

#endif
