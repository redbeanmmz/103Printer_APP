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
 * @file    hal_calendar.h
 *
 * @brief    -
 *
 *****************************************************************************
*/

#ifndef __HAL_CALENDAR_H__
#define __HAL_CALENDAR_H__

/// Calendar Interval mode
enum HAL_CALENDAR_INTERVAL
{
  CALENDAR_INTERVAL_DIS = 0x0,
	CALENDAR_INTERVAL_PER_SEC = 0x01,
	CALENDAR_INTERVAL_PER_MIN = 0x02,
	CALENDAR_INTERVAL_PER_HOUR = 0x03,
} ;

typedef struct
{
    /// weekday
    uint8_t   weekday;

    /// day
    uint8_t   day;
    
    /// year
    uint8_t   year;

    /// month
    uint8_t   mon;
	
    /// hour
    uint8_t   hour;

    /// minute
    uint8_t   minute;

    /// Seconds
    uint8_t   sec;

} hal_calendar_time_t;

/**
**************************************************************************************
* @brief  calendar interrupt handler
* @param  
* @return none
**************************************************************************************
*/
void hal_calendar_isr(void);
/**
**************************************************************************************
* @brief  Intial calendar module
* @param  initial time
* @return none
**************************************************************************************
*/
void hal_calendar_init(const hal_calendar_time_t *cfg);
/**
**************************************************************************************
* @brief  Set current calendar interval mode
* @param  mode 
* @return none
**************************************************************************************
*/
void hal_calendar_set_interval(uint8_t cfg);
/**
**************************************************************************************
* @brief  Set calendar interval irq mask
* @param  
* @return none
**************************************************************************************
*/
void hal_calendar_irq_enable(void);
/**
**************************************************************************************
* @brief  set the current calendar time value
* @param  cfg: new time value
* @return none
**************************************************************************************
*/
void hal_calendar_set_curvalue(const hal_calendar_time_t *cfg);
/**
**************************************************************************************
* @brief  set the alarm calendar time value
* @param  cfg: alarm calendar time value
* @return none
**************************************************************************************
*/
void hal_calendar_set_alarmvalue(const hal_calendar_time_t *cfg);
/**
 ****************************************************************************************
 * @brief set calendar calibration value and enable 
 * @param[in] calibration value
 * @param[in] 
 * @
 * @return none
 ****************************************************************************************
 */
void hal_calendar_cal_init(uint32_t init_cal);
/**
**************************************************************************************
* @brief  set the load calendar time value
* @param  cfg: load calendar time value
* @return none
**************************************************************************************
*/
void hal_calendar_set_loadvalue(hal_calendar_time_t *cfg);
/**
**************************************************************************************
* @brief  get the load_alarm_status
* @param  none
* @return status
**************************************************************************************
*/
uint32_t load_alarm_status(void);
/**
**************************************************************************************
* @brief  get the load_calendar_status
* @param  none
* @return status
**************************************************************************************
*/
uint32_t load_calendar_status(void);
/**
**************************************************************************************
* @brief  enable alarm
* @param  none
* @return none
**************************************************************************************
*/
void alarm_enable_set(void);
/**
**************************************************************************************
* @brief  enable force wakeup
* @param  none
* @return none
**************************************************************************************
*/
void hal_calendar_clk_enable(uint8_t en);
void hal_calendar_get_curt_value(void);
void force_wakeup_set(void);
#endif

/**
 * @}
 * @}
 */
