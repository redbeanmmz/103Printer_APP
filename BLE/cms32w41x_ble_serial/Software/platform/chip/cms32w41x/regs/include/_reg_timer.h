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
 * @file     _reg_timer.h
 *
 * @brief    -
 *
 *****************************************************************************
 */

#ifndef __REG_TIMER_H__
#define __REG_TIMER_H__



//MACROS of register hwtimer_ctrl
#define TIMER_HWTIMER_CTRL_INTERVAL_EN                                        (1<<8)
#define TIMER_HWTIMER_CTRL_INTERVAL_MASK                                      (0x3UL)
#define TIMER_HWTIMER_CTRL_INTERVAL(N)                                        (((N)<<0)&0x3UL)


//MACROS of register hwtimer_curval
#define TIMER_HWTIMER_CURVAL_CURVAL_MASK                                      (0xFFFFFFFFUL)
#define TIMER_HWTIMER_CURVAL_CURVAL(N)                                        (((N)<<0)&0xFFFFFFFFUL)


//MACROS of register syswdtimer_ctrl
#define TIMER_SYSWDTIMER_CTRL_LOAD_PROTECTED                                  (1<<8)
#define TIMER_SYSWDTIMER_CTRL_STOP_PROTECTED                                  (1<<7)
#define TIMER_SYSWDTIMER_CTRL_START_PROTECTED                                 (1<<6)
#define TIMER_SYSWDTIMER_CTRL_WDENABLED                                       (1<<5)
#define TIMER_SYSWDTIMER_CTRL_RELOAD                                          (1<<4)
#define TIMER_SYSWDTIMER_CTRL_WDT_MODE                                        (1<<3)
#define TIMER_SYSWDTIMER_CTRL_STOP                                            (1<<2)
#define TIMER_SYSWDTIMER_CTRL_START                                           (1<<0)


//MACROS of register stop_protect
#define TIMER_STOP_PROTECT_STOP_LOCK                                          (1<<0)


//MACROS of register other_protect
#define TIMER_OTHER_PROTECT_START_LOAD_LOCK                                   (1<<0)


//MACROS of register share_reload_en
#define TIMER_SHARE_RELOAD_EN_RELOAD_SHARED                                   (1<<0)


//MACROS of register syswdtimer_loadval
#define TIMER_SYSWDTIMER_LOADVAL_LOADVAL_MASK                                 (0xFFFFFFUL)
#define TIMER_SYSWDTIMER_LOADVAL_LOADVAL(N)                                   (((N)<<0)&0xFFFFFFUL)


//MACROS of register timer_irq_mask
#define TIMER_IRQ_MASK_WDTIMER_MASK                                           (1<<2)
#define TIMER_IRQ_MASK_HWTIMER_WRAP_MASK                                      (1<<1)
#define TIMER_IRQ_MASK_HWTIMER_ITV_MASK                                       (1<<0)


//MACROS of register timer_irq_clr
#define TIMER_IRQ_CLR_WDTIMER_CLR                                             (1<<2)
#define TIMER_IRQ_CLR_HWTIMER_ITV_CLR                                         (1<<1)
#define TIMER_IRQ_CLR_HWTIMER_WRAP_CLR                                        (1<<0)


//MACROS of register timer_irq_cause
#define TIMER_IRQ_CAUSE_WDTIMER_STATUS                                        (1<<18)
#define TIMER_IRQ_CAUSE_HWTIMER_ITV_STATUS                                    (1<<17)
#define TIMER_IRQ_CAUSE_HWTIMER_WRAP_STATUS                                   (1<<16)
#define TIMER_IRQ_CAUSE_WDTIMER_CAUSE                                         (1<<2)
#define TIMER_IRQ_CAUSE_HWTIMER_ITV_CAUSE                                     (1<<1)
#define TIMER_IRQ_CAUSE_HWTIMER_WRAP_CAUSE                                    (1<<0)



//hwtimer_ctrl, offset:0x0
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  interval                                :2; /*[1:0], RW, 2'h0, interval of generating an HwTimer IRQ. 
                                                          
                                                          2'b00:: one_eighth: Interval of 1/8 second. 
                                                          2'b01:: one_quarter: Interval of 1/4 second. 
                                                          2'b10:: half_Interval: of 1/2 second. 
                                                          2'b11:: one_Interval: of 1 second.*/
        uint32_t  reserved1                               :6; /*[7:2], RO, 6'h0, */
        uint32_t  interval_en                             :1; /*[8], RW, 1'h0, This bit enables interval IRQ mode. 
                                                          
                                                          0:: Disable: HW delay timer does not generate interval IRQ. 
                                                          1:: Enable: HW delay timer generate an IRQ each interval.*/
        uint32_t  reserved0                               :23; /*[31:9], RO, 23'h0, */
    }b;
}timer_hwtimer_ctrl_t;


//hwtimer_curval, offset:0x4
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  curval                                  :32; /*[31:0], RO, 32'h0, Current value of the hardware delay timer. The value is incremented every 61 us. This timer is running all the time and wrap at value 0xFFFFFFFF.*/
    }b;
}timer_hwtimer_curval_t;


//syswdtimer_ctrl, offset:0x8
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  start                                   :1; /*[0], W1S, 1'h0, Write '1' to this bit will enable watchdog timer and Load it with wdtimer_loadval.*/
        uint32_t  reserved1                               :1; /*[1], RO, 1'b0, */
        uint32_t  stop                                    :1; /*[2], W1S, 1'h0, Write '1' to this bit will stop watchdog timer.*/
        uint32_t  wdt_mode                                :1; /*[3], RW, 1'b0, 0, generate interrupt at the first time counting to 0, and then generate reset from the second time counting to 0; 1, directly generate reset and don't generate interrupt when counting to 0.*/
        uint32_t  reload                                  :1; /*[4], W1S, 1'h0, Write '1' to this bit will load wdtimer_loadval value to watchdog timer. 
                                                          Use this bit to implement the watchog keep alive.*/
        uint32_t  wdenabled                               :1; /*[5], RO, 1'h0, Read this bit will get the information if watchdog timer is really enabled or not. This bit will change only after the next front of 32 KHz system clock. 
                                                          '1' indicates watchdog timer is enabled, if current watchdog timer value reaches 0, the system will be reseted. 
                                                          '0' indicates watchdog timer is not enabled.*/
        uint32_t  start_protected                         :1; /*[6], RO, 1'h0, When 1, start bit is protected by hardware and can't be writen.*/
        uint32_t  stop_protected                          :1; /*[7], RO, 1'h0, When 1, stop bit is protected by hardware and can't be writen.*/
        uint32_t  load_protected                          :1; /*[8], RO, 1'h0, When 1, load bit is protected by hardware and can't be writen.*/
        uint32_t  reserved0                               :23; /*[31:9], RO, 23'h0, */
    }b;
}timer_syswdtimer_ctrl_t;


//stop_protect, offset:0xc
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  stop_lock                               :1; /*[0], RWE, 1'h0, When lock is 1, writing stop bit won't take effect.*/
        uint32_t  reserved0                               :31; /*[31:1], RO, 31'h0, */
    }b;
}timer_stop_protect_t;


//other_protect, offset:0x10
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  start_load_lock                         :1; /*[0], RWE, 1'h0, When lock is 1, writing start or load bit wont take effect.*/
        uint32_t  reserved0                               :31; /*[31:1], RO, 31'h0, */
    }b;
}timer_other_protect_t;


//share_reload_en, offset:0x14
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  reload_shared                           :1; /*[0], RWE, 1'h0, When 1, reload syswdt will meanwhile reload aonwdt*/
        uint32_t  reserved0                               :31; /*[31:1], RO, 31'h0, */
    }b;
}timer_share_reload_en_t;


//syswdtimer_loadval, offset:0x18
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  loadval                                 :24; /*[23:0], RW, 24'hffffff, Load value of normal watchdog timer. Number of 32kHz Clock before Reset. */
        uint32_t  reserved0                               :8; /*[31:24], RO, 8'h0, */
    }b;
}timer_syswdtimer_loadval_t;


//timer_irq_mask, offset:0x1c
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  hwtimer_itv_mask                        :1; /*[0], RW, 1'h0, Set mask for hw timer itv IRQ.*/
        uint32_t  hwtimer_wrap_mask                       :1; /*[1], RW, 1'h0, Set mask for hw timer wrap IRQ.*/
        uint32_t  wdtimer_mask                            :1; /*[2], RW, 1'h0, Set mask for WD Timer IRQ*/
        uint32_t  reserved0                               :29; /*[31:3], RO, 29'h0, */
    }b;
}timer_irq_mask_t;


//timer_irq_clr, offset:0x20
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  hwtimer_wrap_clr                        :1; /*[0], W1C, 1'h0, Clear hardware delay timer wrap IRQ.*/
        uint32_t  hwtimer_itv_clr                         :1; /*[1], W1C, 1'h0, Clear hardware delay timer interval IRQ.*/
        uint32_t  wdtimer_clr                             :1; /*[2], W1C, 1'h0, Clear WD Timer IRQ*/
        uint32_t  reserved0                               :29; /*[31:3], RO, 29'h0, */
    }b;
}timer_irq_clr_t;


//timer_irq_cause, offset:0x24
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  hwtimer_wrap_cause                      :1; /*[0], RO, 1'h0, hardware delay timer wrap IRQ cause.*/
        uint32_t  hwtimer_itv_cause                       :1; /*[1], RO, 1'h0, hardware delay timer interval IRQ cause.*/
        uint32_t  wdtimer_cause                           :1; /*[2], RO, 1'h0, WD Timer IRQ cause.*/
        uint32_t  reserved1                               :13; /*[15:3], RO, 13'h0, */
        uint32_t  hwtimer_wrap_status                     :1; /*[16], RO, 1'h0, hardware delay timer wrap IRQ status.*/
        uint32_t  hwtimer_itv_status                      :1; /*[17], RO, 1'h0, hardware delay timer interval IRQ status.*/
        uint32_t  wdtimer_status                          :1; /*[18], RO, 1'h0, WDTimer IRQ status.*/
        uint32_t  reserved0                               :13; /*[31:19], RO, 13'h0, */
    }b;
}timer_irq_cause_t;

typedef struct
{
    volatile    timer_hwtimer_ctrl_t                    hwtimer_ctrl;
    volatile    timer_hwtimer_curval_t                  hwtimer_curval;
    volatile    timer_syswdtimer_ctrl_t                 syswdtimer_ctrl;
    volatile    timer_stop_protect_t                    stop_protect;
    volatile    timer_other_protect_t                   other_protect;
    volatile    timer_share_reload_en_t                 share_reload_en;
    volatile    timer_syswdtimer_loadval_t              syswdtimer_loadval;
    volatile    timer_irq_mask_t                        timer_irq_mask;
    volatile    timer_irq_clr_t                         timer_irq_clr;
    volatile    timer_irq_cause_t                       timer_irq_cause;
}hwp_timer_t;

#endif
