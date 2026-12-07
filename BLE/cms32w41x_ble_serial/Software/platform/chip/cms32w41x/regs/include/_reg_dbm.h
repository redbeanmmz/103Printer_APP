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
 * @file     _reg_dbm.h
 *
 * @brief    -
 *
 *****************************************************************************
 */

#ifndef __REG_DBM_H__
#define __REG_DBM_H__



//MACROS of register sel
#define DBM_SRC_SEL                                                           (1<<1)
#define SEL_DBM_EN                                                            (1<<0)


//MACROS of register trans
#define DBM_TRANS_WORD_LEN_MASK                                               (0xFFFFF000UL)
#define DBM_TRANS_WORD_LEN(N)                                                 (((N)<<12)&0xFFFFF000UL)
#define DBM_TRANS_DATA_SEL_MASK                                               (0xF00UL)
#define DBM_TRANS_DATA_SEL(N)                                                 (((N)<<8)&0xF00UL)
#define DBM_TRANS_DUMP_TRIG_SEL                                               (1<<7)
#define DBM_TRANS_WRAP_EN                                                     (1<<6)
#define DBM_TRANS_BURST_TYPE_MASK                                             (0x30UL)
#define DBM_TRANS_BURST_TYPE(N)                                               (((N)<<4)&0x30UL)
#define DBM_TRANS_BURST_LEN_MASK                                              (0xFUL)
#define DBM_TRANS_BURST_LEN(N)                                                (((N)<<0)&0xFUL)


//MACROS of register start_addr
#define DBM_START_ADDR_MASK                                                   (0xFFFFFFFFUL)
#define DBM_START_ADDR(N)                                                     (((N)<<0)&0xFFFFFFFFUL)


//MACROS of register mask
#define DBM_MASK_TRANS_ERR                                                    (1<<3)
#define DBM_MASK_OVFL                                                         (1<<2)
#define DBM_MASK_COMP_HALF                                                    (1<<1)
#define DBM_MASK_COMP_END                                                     (1<<0)


//MACROS of register status
#define DBM_INT_TRANS_ERR_STATUS                                              (1<<4)
#define DBM_INT_OVFL_STATUS                                                   (1<<3)
#define DBM_INT_COMP_HALF_STATUS                                              (1<<2)
#define DBM_INT_COMP_END_STATUS                                               (1<<1)
#define DBM_SRST_DONE_STATUS                                                  (1<<0)


//MACROS of register soft_reset
#define DBM_SOFT_RESET_S_RESET                                                (1<<0)


//MACROS of register soft_trig
#define DBM_SOFT_TRIG_S_DP_TRIG                                               (1<<0)



//sel, offset:0x0
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  dbm_en                                  :1; /*[0], RW, 1'h0, debug bus master enable*/
        uint32_t  src_sel                                 :1; /*[1], RW, 1'h0, source selection
                                                          0 : modem
                                                          1 : other*/
        uint32_t  reserved0                               :30; /*[31:2], RO, 30'h0, */
    }b;
}dbm_sel_t;


//trans, offset:0x4
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  burst_len                               :4; /*[3:0], RW, 4'h0, length of burst when incrx
                                                          max incr16*/
        uint32_t  burst_type                              :2; /*[5:4], RW, 2'h0, burst type
                                                          2'h00:: single
                                                          2'h01:: incr4
                                                          2'b10:: incr8
                                                          2'b11:: incrx*/
        uint32_t  wrap_en                                 :1; /*[6], RW, 1'h0, wrap the whole fifo, when EOF, keep on write by the start addr*/
        uint32_t  dump_trig_sel                           :1; /*[7], RW, 1'h0, dump trigger selection
                                                          select trigger from soft or hardware*/
        uint32_t  data_sel                                :4; /*[11:8], RW, 4'h0, data selection*/
        uint32_t  word_len                                :20; /*[31:12], RW, 20'h0, transfer word length*/
    }b;
}dbm_trans_t;


//start_addr, offset:0x8
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  start_addr                              :32; /*[31:0], RW, 32'h0, start address of transfer*/
    }b;
}dbm_start_addr_t;


//mask, offset:0xc
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  mask_comp_end                           :1; /*[0], RW, 1'h0, mask for comp end*/
        uint32_t  mask_comp_half                          :1; /*[1], RW, 1'h0, mask for comp half*/
        uint32_t  mask_ovfl                               :1; /*[2], RW, 1'h0, mask for ovfl */
        uint32_t  mask_trans_err                          :1; /*[3], RW, 1'h0, mask for transfer error*/
        uint32_t  reserved0                               :28; /*[31:4], RO, 28'h0, */
    }b;
}dbm_mask_t;


//status, offset:0x10
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  srst_done_status                        :1; /*[0], RO, 1'h1, data_packer soft reset done*/
        uint32_t  int_comp_end_status                     :1; /*[1], W1C, 1'h0, end interrupt from transfer complete*/
        uint32_t  int_comp_half_status                    :1; /*[2], W1C, 1'h0, half interrupt from transfer complete*/
        uint32_t  int_ovfl_status                         :1; /*[3], W1C, 1'h0, interrupt from fifo overfolw*/
        uint32_t  int_trans_err_status                    :1; /*[4], W1C, 1'h0, interrupt for ahb transfer error*/
        uint32_t  reserved0                               :27; /*[31:5], RO, 27'h0, */
    }b;
}dbm_status_t;


//soft_reset, offset:0x14
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  s_reset                                 :1; /*[0], WOS, 1'h0, soft reset*/
        uint32_t  reserved0                               :31; /*[31:1], RO, 31'h0, */
    }b;
}dbm_soft_reset_t;


//soft_trig, offset:0x18
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  s_dp_trig                               :1; /*[0], WOS, 1'h0, dump trigger from soft*/
        uint32_t  reserved0                               :31; /*[31:1], RO, 31'h0, */
    }b;
}dbm_soft_trig_t;

typedef struct
{
    volatile    dbm_sel_t                               sel;
    volatile    dbm_trans_t                             trans;
    volatile    dbm_start_addr_t                        start_addr;
    volatile    dbm_mask_t                              mask;
    volatile    dbm_status_t                            status;
    volatile    dbm_soft_reset_t                        soft_reset;
    volatile    dbm_soft_trig_t                         soft_trig;
}hwp_dbm_t;

#endif
