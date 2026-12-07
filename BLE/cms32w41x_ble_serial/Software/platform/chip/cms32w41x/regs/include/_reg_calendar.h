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
 * @file     _reg_calendar.h
 *
 * @brief    -
 *
 *****************************************************************************
 */

#ifndef __REG_CALENDAR_H__
#define __REG_CALENDAR_H__



//MACROS of register ctrl
#define CALENDAR_CTRL_INTERVAL_MASK                                           (0x3UL)
#define CALENDAR_CTRL_INTERVAL(N)                                             (((N)<<0)&0x3UL)


//MACROS of register cmd
#define CMD_CALENDAR_NOT_VALID                                                (1<<31)
#define CALENDAR_CMD_ITV_IRQ_MASK_CLR                                         (1<<17)
#define CALENDAR_CMD_ITV_IRQ_MASK_SET                                         (1<<16)
#define CALENDAR_CMD_ITV_IRQ_CLR                                              (1<<9)
#define CALENDAR_CMD_ALARM_CLR                                                (1<<8)
#define CALENDAR_CMD_ALARM_ENABLE_CLR                                         (1<<6)
#define CALENDAR_CMD_ALARM_ENABLE_SET                                         (1<<5)
#define CALENDAR_CMD_ALARM_LOAD                                               (1<<4)
#define CMD_CALENDAR_LOAD                                                     (1<<0)


//MACROS of register status
#define STATUS_CALENDAR_NOT_PROG                                              (1<<31)
#define CALENDAR_STATUS_ALARM_ENABLE                                          (1<<20)
#define CALENDAR_ITV_IRQ_STATUS                                               (1<<16)
#define CALENDAR_STATUS_CHG_MASK                                              (1<<12)
#define CALENDAR_STATUS_FORCE_WAKEUP                                          (1<<8)
#define CALENDAR_STATUS_ALARM_IRQ_CAUSE                                       (1<<1)
#define CALENDAR_STATUS_ITV_IRQ_CAUSE                                         (1<<0)


//MACROS of register calendar_loadval_l
#define CALENDAR_CALENDAR_LOADVAL_L_HOUR_MASK                                 (0x1F0000UL)
#define CALENDAR_CALENDAR_LOADVAL_L_HOUR(N)                                   (((N)<<16)&0x1F0000UL)
#define CALENDAR_CALENDAR_LOADVAL_L_MIN_MASK                                  (0x3F00UL)
#define CALENDAR_CALENDAR_LOADVAL_L_MIN(N)                                    (((N)<<8)&0x3F00UL)
#define CALENDAR_CALENDAR_LOADVAL_L_SEC_MASK                                  (0x3FUL)
#define CALENDAR_CALENDAR_LOADVAL_L_SEC(N)                                    (((N)<<0)&0x3FUL)


//MACROS of register calendar_loadval_h
#define CALENDAR_CALENDAR_LOADVAL_H_WEEKDAY_MASK                              (0x7000000UL)
#define CALENDAR_CALENDAR_LOADVAL_H_WEEKDAY(N)                                (((N)<<24)&0x7000000UL)
#define CALENDAR_CALENDAR_LOADVAL_H_YEAR_MASK                                 (0x7F0000UL)
#define CALENDAR_CALENDAR_LOADVAL_H_YEAR(N)                                   (((N)<<16)&0x7F0000UL)
#define CALENDAR_CALENDAR_LOADVAL_H_MON_MASK                                  (0xF00UL)
#define CALENDAR_CALENDAR_LOADVAL_H_MON(N)                                    (((N)<<8)&0xF00UL)
#define CALENDAR_CALENDAR_LOADVAL_H_DAY_MASK                                  (0x1FUL)
#define CALENDAR_CALENDAR_LOADVAL_H_DAY(N)                                    (((N)<<0)&0x1FUL)


//MACROS of register calendar_curval_l
#define CALENDAR_CALENDAR_CURVAL_L_HOUR_MASK                                  (0x1F0000UL)
#define CALENDAR_CALENDAR_CURVAL_L_HOUR(N)                                    (((N)<<16)&0x1F0000UL)
#define CALENDAR_CALENDAR_CURVAL_L_MIN_MASK                                   (0x3F00UL)
#define CALENDAR_CALENDAR_CURVAL_L_MIN(N)                                     (((N)<<8)&0x3F00UL)
#define CALENDAR_CALENDAR_CURVAL_L_SEC_MASK                                   (0x3FUL)
#define CALENDAR_CALENDAR_CURVAL_L_SEC(N)                                     (((N)<<0)&0x3FUL)


//MACROS of register calendar_curval_h
#define CALENDAR_CALENDAR_CURVAL_H_WEEKDAY_MASK                               (0x7000000UL)
#define CALENDAR_CALENDAR_CURVAL_H_WEEKDAY(N)                                 (((N)<<24)&0x7000000UL)
#define CALENDAR_CALENDAR_CURVAL_H_YEAR_MASK                                  (0x7F0000UL)
#define CALENDAR_CALENDAR_CURVAL_H_YEAR(N)                                    (((N)<<16)&0x7F0000UL)
#define CALENDAR_CALENDAR_CURVAL_H_MON_MASK                                   (0xF00UL)
#define CALENDAR_CALENDAR_CURVAL_H_MON(N)                                     (((N)<<8)&0xF00UL)
#define CALENDAR_CALENDAR_CURVAL_H_DAY_MASK                                   (0x1FUL)
#define CALENDAR_CALENDAR_CURVAL_H_DAY(N)                                     (((N)<<0)&0x1FUL)


//MACROS of register alarmval_l
#define CALENDAR_ALARMVAL_L_HOUR_MASK                                         (0x1F0000UL)
#define CALENDAR_ALARMVAL_L_HOUR(N)                                           (((N)<<16)&0x1F0000UL)
#define CALENDAR_ALARMVAL_L_MIN_MASK                                          (0x3F00UL)
#define CALENDAR_ALARMVAL_L_MIN(N)                                            (((N)<<8)&0x3F00UL)
#define CALENDAR_ALARMVAL_L_SEC_MASK                                          (0x3FUL)
#define CALENDAR_ALARMVAL_L_SEC(N)                                            (((N)<<0)&0x3FUL)


//MACROS of register alarmval_h
#define CALENDAR_ALARMVAL_H_YEAR_MASK                                         (0x7F0000UL)
#define CALENDAR_ALARMVAL_H_YEAR(N)                                           (((N)<<16)&0x7F0000UL)
#define CALENDAR_ALARMVAL_H_MON_MASK                                          (0xF00UL)
#define CALENDAR_ALARMVAL_H_MON(N)                                            (((N)<<8)&0xF00UL)
#define CALENDAR_ALARMVAL_H_DAY_MASK                                          (0x1FUL)
#define CALENDAR_ALARMVAL_H_DAY(N)                                            (((N)<<0)&0x1FUL)


//MACROS of register cal
#define CALENDAR_INIT_CAL_LOAD                                                (1<<31)
#define CALENDAR_INIT_CAL_MASK                                                (0x7FFFFFFUL)
#define CALENDAR_INIT_CAL(N)                                                  (((N)<<0)&0x7FFFFFFUL)



//ctrl, offset:0x0
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  interval                                :2; /*[1:0], RW, 2'b00, These 2 bits configure the interval of generating an IRQ status.
                                                          0:: DISABLE
                                                          1:: PER_SEC
                                                          2:: PER_MIN
                                                          3:: PER_HOUR
                                                          */
        uint32_t  reserved0                               :30; /*[31:2], RO, 30'h0, */
    }b;
}calendar_ctrl_t;


//cmd, offset:0x4
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  calendar_load                           :1; /*[0], RS, 1'b0, When write, command to program calendar with a new value (sec, min, hour, day, month, year, day of week) previously written in registers Calendar_LoadVal_H and Calendar_LoadVal_L. This bit is auto cleared. 
                                                          '1' = load calendar timer. 
                                                          
                                                          When read, Calendar timer load status. 
                                                          '1' = Calendar load has not finished. 
                                                          '0' = Calendar load has finished.*/
        uint32_t  reserved3                               :3; /*[3:1], RO, 3'h0, */
        uint32_t  alarm_load                              :1; /*[4], RS, 1'b0, When write, command to program alarm with a new value (sec, min, hour, day, month, year, day of week) prviously written in registers AlarmVal_H and AlarmVal_L. This bit is auto cleared. 
                                                          '1' = load alarm. 
                                                          
                                                          When read, alarm load status. 
                                                          '1' = alarm load has not finished. 
                                                          '0' = alarm load has finished.*/
        uint32_t  alarm_enable_set                        :1; /*[5], RS, 1'b0, command to enable alarm. When alarm is triggered, it will generate a wakup. 
                                                          '1' = enable alarm. 
                                                          
                                                          When read, alarm enable status. 
                                                          '1' = alarm enable operation is on going, not finished. 
                                                          '0' = alarm is enabled.*/
        uint32_t  alarm_enable_clr                        :1; /*[6], RC, 1'b0, command to disable alarm. 
                                                          '1' = disable alarm. 
                                                          
                                                          When read, alarm enable status. 
                                                          '1' = alarm disable operation is on going, not finished. 
                                                          '0' = alarm is disabled.*/
        uint32_t  reserved2                               :1; /*[7], RO, 1'b0, */
        uint32_t  alarm_clr                               :1; /*[8], RC, 1'b0, writing '1', clear Alarm triggered signal (connect to wakeup) and alarm triggered IRQ. 
                                                          
                                                          When read, get alarm clear status. 
                                                          '1' = alarm clear operation is on going, not finished. 
                                                          '0' = alarm is cleared.*/
        uint32_t  itv_irq_clr                             :1; /*[9], RC, 1'b0, writing '1', clear interval IRQ.*/
        uint32_t  reserved1                               :6; /*[15:10], RO, 6'h0, */
        uint32_t  itv_irq_mask_set                        :1; /*[16], W1S, 1'b0, When write '1', Set interval Irq Mask. 
                                                          When read, get interval Irq mask.*/
        uint32_t  itv_irq_mask_clr                        :1; /*[17], W1C, 1'b0, When write '1', Clear interval Irq Mask. 
                                                          When read, get inteval Irq mask.*/
        uint32_t  reserved0                               :13; /*[30:18], RO, 13'h0, */
        uint32_t  calendar_not_valid                      :1; /*[31], RS, 1'b1, When write '1', mark calendar value to be not valid. 
                                                          
                                                          When read, Indicate if the Calendar value is valid or not. 
                                                          The calendar value is not valid in case of mismatch between the calendar counter and the APB register, which is the case of wakeup the phone after shut down. This mismatch disappear after one RTC cycle or after re-porgramming a new calendar value. 
                                                          '1' = not valid.*/
    }b;
}calendar_cmd_t;


//status, offset:0x8
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  itv_irq_cause                           :1; /*[0], RO, 1'b0, Interval Irq Cause.*/
        uint32_t  alarm_irq_cause                         :1; /*[1], RO, 1'b0, Alarm Irq Cause.*/
        uint32_t  reserved4                               :6; /*[7:2], RO, 6'h0, */
        uint32_t  force_wakeup                            :1; /*[8], RO, 1'b0, Force Wakeup status. After set "Force_Wakeup" to '1' in sys_ctrl, the real force_wakeup is not set immediatly, this bit indicates when the force wakeup is really set. This bits also indicates if the interface between Calendar domain and Core domain is enabled. 
                                                          '1': force wakeup set.*/
        uint32_t  reserved3                               :3; /*[11:9], RO, 3'h0, */
        uint32_t  chg_mask                                :1; /*[12], RO, 1'b0, Charger Mask status. After set "Chg_Mask" to '1' in sys_ctrl, the real Chg_Mask line is not set immediatly, this bit indicates when the Chg_Mask line is really set. 
                                                          '1': Chg_Mask line set.*/
        uint32_t  reserved2                               :3; /*[15:13], RO, 3'h0, */
        uint32_t  itv_irq_status                          :1; /*[16], RO, 1'b0, Interval Irq Status.*/
        uint32_t  reserved1                               :3; /*[19:17], RO, 3'h0, */
        uint32_t  alarm_enable                            :1; /*[20], RO, 1'b0, Alarm Enable Status. 
                                                          Note: When calendar is not programmed, Alarm can be enabled or not. 
                                                          It is suggested to clear Alarm Enable when program RTC.*/
        uint32_t  reserved0                               :10; /*[30:21], RO, 10'h0, */
        uint32_t  calendar_not_prog                       :1; /*[31], RO, 1'b0, 1' = Calendar has not been programmed. 
                                                          This bit keep value '0' after the calendar is programmed once.*/
    }b;
}calendar_status_t;


//calendar_loadval_l, offset:0xc
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  sec                                     :6; /*[5:0], RW, 6'b0, Second value loaded to calendar, ranged from 0 to 59.*/
        uint32_t  reserved2                               :2; /*[7:6], RO, 2'h0, */
        uint32_t  min                                     :6; /*[13:8], RW, 6'b0, Minute value loaded to calendar, ranged from 0 to 59.*/
        uint32_t  reserved1                               :2; /*[15:14], RO, 2'h0, */
        uint32_t  hour                                    :5; /*[20:16], RW, 5'b0, Hour value loaded to calendar, ranged from 0 to 23.*/
        uint32_t  reserved0                               :11; /*[31:21], RO, 11'h0, */
    }b;
}calendar_loadval_l_t;


//calendar_loadval_h, offset:0x10
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  day                                     :5; /*[4:0], RW, 5'b0, Day value loaded to calendar, ranged from 1 to 31.*/
        uint32_t  reserved3                               :3; /*[7:5], RO, 3'h0, */
        uint32_t  mon                                     :4; /*[11:8], RW, 4'b0, Month value loaded to calendar, ranged from 1 to 12.*/
        uint32_t  reserved2                               :4; /*[15:12], RO, 4'h0, */
        uint32_t  year                                    :7; /*[22:16], RW, 7'b0, Year value loaded to calendar, ranged from 0 to 127. 
                                                          Represent year 2000 to 2127.*/
        uint32_t  reserved1                               :1; /*[23], RO, 1'b0, */
        uint32_t  weekday                                 :3; /*[26:24], RW, 3'b0, Day of the week value loaded to calendar, ranged from 1 to 7. 
                                                          Represent Monday, Tuesday etc.*/
        uint32_t  reserved0                               :5; /*[31:27], RO, 5'h0, */
    }b;
}calendar_loadval_h_t;


//calendar_curval_l, offset:0x14
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  sec                                     :6; /*[5:0], RO, 6'b0, Current Second value of calendar, ranged from 0 to 59.*/
        uint32_t  reserved2                               :2; /*[7:6], RO, 2'h0, */
        uint32_t  min                                     :6; /*[13:8], RO, 6'b0, Current Minute value of calendar, ranged from 0 to 59.*/
        uint32_t  reserved1                               :2; /*[15:14], RO, 2'h0, */
        uint32_t  hour                                    :5; /*[20:16], RO, 5'b0, Current Hour value of calendar, ranged from 0 to 23.*/
        uint32_t  reserved0                               :11; /*[31:21], RO, 11'h0, */
    }b;
}calendar_curval_l_t;


//calendar_curval_h, offset:0x18
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  day                                     :5; /*[4:0], RO, 5'b0, Current Day value of calendar, ranged from 1 to 31. 
                                                          Maximum number of days in each month are stored in the module, and leap year is supported, so February can have 28 or 29 days.*/
        uint32_t  reserved3                               :3; /*[7:5], RO, 3'h0, */
        uint32_t  mon                                     :4; /*[11:8], RO, 4'b0, Current Month value of calendar, ranged from 1 to 12.*/
        uint32_t  reserved2                               :4; /*[15:12], RO, 4'h0, */
        uint32_t  year                                    :7; /*[22:16], RO, 7'b0, Current Year value of calendar, ranged from 0 to 127. 
                                                          Represent year 2000 to 2127.*/
        uint32_t  reserved1                               :1; /*[23], RO, 1'b0, */
        uint32_t  weekday                                 :3; /*[26:24], RO, 3'b0, Current Day of the week value of calendar, ranged from 1 to 7. 
                                                          Represent Monday, Tuesday etc.*/
        uint32_t  reserved0                               :5; /*[31:27], RO, 5'h0, */
    }b;
}calendar_curval_h_t;


//alarmval_l, offset:0x1c
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  sec                                     :6; /*[5:0], RW, 6'b0, Second value loaded to alarm, ranged from 0 to 59.*/
        uint32_t  reserved2                               :2; /*[7:6], RO, 2'h0, */
        uint32_t  min                                     :6; /*[13:8], RW, 6'b0, Minute value loaded to alarm, ranged from 0 to 59.*/
        uint32_t  reserved1                               :2; /*[15:14], RO, 2'h0, */
        uint32_t  hour                                    :5; /*[20:16], RW, 5'b0, Hour value loaded to alarm, ranged from 0 to 23.*/
        uint32_t  reserved0                               :11; /*[31:21], RO, 11'h0, */
    }b;
}calendar_alarmval_l_t;


//alarmval_h, offset:0x20
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  day                                     :5; /*[4:0], RW, 5'b0, Day value loaded to alarm, ranged from 1 to 31.*/
        uint32_t  reserved2                               :3; /*[7:5], RO, 3'h0, */
        uint32_t  mon                                     :4; /*[11:8], RW, 4'b0, Month value loaded to alarm, ranged from 1 to 12.*/
        uint32_t  reserved1                               :4; /*[15:12], RO, 4'h0, */
        uint32_t  year                                    :7; /*[22:16], RW, 7'b0, Year value loaded to alarm, ranged from 0 to 127. 
                                                          Represent year 2000 to 2127.*/
        uint32_t  reserved0                               :9; /*[31:23], RO, 9'h0, */
    }b;
}calendar_alarmval_h_t;


//cal, offset:0x24
typedef union
{
    uint32_t v;
    struct
    {
        uint32_t  init_cal                                :27; /*[26:0], RW, 27'd0, Initial calibration value. */
        uint32_t  reserved0                               :4; /*[30:27], RO, 4'd0, */
        uint32_t  init_cal_load                           :1; /*[31], W1S, 1'h0, Load initial calibration value*/
    }b;
}calendar_cal_t;

typedef struct
{
    volatile    calendar_ctrl_t                         ctrl;
    volatile    calendar_cmd_t                          cmd;
    volatile    calendar_status_t                       status;
    volatile    calendar_loadval_l_t                    calendar_loadval_l;
    volatile    calendar_loadval_h_t                    calendar_loadval_h;
    volatile    calendar_curval_l_t                     calendar_curval_l;
    volatile    calendar_curval_h_t                     calendar_curval_h;
    volatile    calendar_alarmval_l_t                   alarmval_l;
    volatile    calendar_alarmval_h_t                   alarmval_h;
    volatile    calendar_cal_t                          cal;
}hwp_calendar_t;

#endif
