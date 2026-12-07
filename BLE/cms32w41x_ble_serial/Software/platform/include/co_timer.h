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
 * @file    co_timer.h
 *
 * @brief    -
 *
 *****************************************************************************
*/

#ifndef __CO_TIMER_H__
#define __CO_TIMER_H__


#define CO_TIMER_MAX_NUM            ( 6 )
#define CO_TIMER_INVALID_ID         ( 0 )


enum CO_TIMER_PERIODIC_TYPE
{
    /*timer would be delete once it was expired, and timer's ID would be recycled,
        DO NOT call co_timer_delete to delete this type of timer post expired.*/
    CO_TIMER_ONE_SHOT               = 0,

    /*periodic timer. */
    CO_TIMER_PERIODICALLY           = 1,
};


enum CO_LPTIMER_FLAG_TYPE
{
    /*timer would be delete once it was expired, and timer's ID would be recycled,
        DO NOT call co_lptimer_delete to delete this type of timer post expired.*/
    CO_LPTIMER_ONE_SHOT             = 0,

    /*timer's callback funtion would be called in IRQ if the following flag was set
    when the timer created by API co_lptimer_create*/
    CO_LPTIMER_HARDWARE_TIMER       = 0x01,

    /*timer's callback funtion would be called periodically if the following flag was set
    when the timer created by API co_lptimer_create*/
    CO_LPTIMER_PERIODICALLY         = 0x02,
};


/**
 **************************************************************************************
 * @brief  This function is used to init timer module.
 *
 * @return none.
 *************************************************************************************
 */
void co_timer_init(void);

/**
 **************************************************************************************
 * @brief  This function is used to create a timer, and it would be started immediately.
 *
 * @param  ms , milliseconds to be set.
 *
 * @param  arg, would be as the argument for callback function.
 *
 * @param  periodic, set to 0 use single shot mode or else periodic shot mode.
 *
 * @param  timeout_cb, a callback function would be called when timer is expired.
 *
 * @return timer's id, and 0 indicates failed to create timer.
 *************************************************************************************
 */
uint8_t co_timer_create(uint32_t ms, void* arg, uint8_t periodic, void(*timeout_cb)(void* arg));

/**
 **************************************************************************************
 * @brief  This function is used to change timer's period
 *
 * @param  timer_id, timer's id.
 *
 * @param  ms, the new period to be set.
 *
 * @return see @enum COMMON_ERR_CODES
 *************************************************************************************
 */
uint8_t co_timer_change(uint8_t timer_id, uint32_t ms);

/**
 **************************************************************************************
 * @brief  This function is used to delete a timer, note that those single mode timers, after
 *              expired, should not call this function.
 *
 * @param  timer_id, timer's id.
 *
 * @return see @enum COMMON_ERR_CODES
 *************************************************************************************
 */
uint8_t co_timer_delete(uint8_t timer_id);

/**
 **************************************************************************************
 * @brief  This function is used to query whether any timer is active.
 *
 * @return true,    there is no active timer
 *         false,   one or more timer is active.
 *************************************************************************************
 */
bool co_timer_is_idle(void);

/**
 **************************************************************************************
 * @brief  This function is used to get the left time of the recent timer in ms. Note
 *               that this function is only used for non-bt mode currently.
 *
 * @return time left in ms.
 *************************************************************************************
 */
uint32_t co_timer_get_left(void);

/**
 **************************************************************************************
 * @brief  This function is used to restart timer module. Note that this function is
 *                only used for non-bt mode currently.
 *
 * @param  left_ms, the left time of the recent timer in ms.
 *
 * @return none.
 *************************************************************************************
 */
void co_timer_wakeup_reload(uint32_t left_ms);

/**
 **************************************************************************************
 * @brief  This function is used to create a timer, and it would be started immediately.
 *                 and this kind of timer would keep active when system entered deep sleep.
 *                Note that don't not call this function before msg BLE_STACK_SETUP_COMPLETE_MSG
 *                   receieved.
 *
 * @param  ms , milli-seconds to be set.
 *
 * @param  arg, would be as the argument for callback function.
 *
 * @param  flag, see @enum CO_LPTIMER_FLAG_TYPE.
 *
 * @param  cb, a callback function would be called when timer is expired.
 *
 * @return timer's id, and 0 indicates failed to create timer.
 *************************************************************************************
 */
uint8_t co_lptimer_create(uint32_t ms, void* arg, uint8_t flag, void(*cb)(void*));

/**
 **************************************************************************************
 * @brief  This function is used to delete a timer,
 *
 * @param  timer_id, timer's id.
 *
 * @return see @enum COMMON_ERR_CODES
 *************************************************************************************
 */
uint8_t co_lptimer_delete(uint8_t timer_id);

/**
 **************************************************************************************
 * @brief  This function is used to change timer's period
 *
 * @param  timer_id, timer's id.
 *
 * @param  ms, the new period to be set.
 *
 * @return see @enum COMMON_ERR_CODES
 *************************************************************************************
 */
uint8_t co_lptimer_change(uint8_t timer_id, uint32_t ms);

uint32_t co_lptimer_get_left(uint8_t timer_id);

/**
 **************************************************************************************
 * @brief  This function would be called post waked up from deep sleep, and it used to
 *                  re-init timer list.
 * @return none
 *************************************************************************************
 */
void co_timer_wakeup_init(void);

bool co_lptimer_is_running(uint8_t timer_id, void(*cb)(void*));
bool co_lptimer_is_coming(void);


#endif

