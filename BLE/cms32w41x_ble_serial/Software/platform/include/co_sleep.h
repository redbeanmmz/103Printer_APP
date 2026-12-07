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
 * @file    co_sleep.h
 *
 * @brief    -
 *
 *****************************************************************************
*/

#ifndef __CO_SLEEP_H__
#define __CO_SLEEP_H__

enum CO_SLEEP_TYPE
{
    CO_NO_SLEEP         = 0,
    CO_LIGHT_SLEEP      = 1,
    CO_DEEP_SLEEP       = 2,
    CO_HIBERNATION      = 3,
};

enum CO_SLEEP_FLAG_TYPE
{
    CO_PREVENT_SLEEP_BT             = 0x00000001,
    CO_PREVENT_SLEEP_CHARGER        = 0x00000002,
    CO_PREVENT_SLEEP_GPIO_KEY       = 0x00000004,
    CO_PREVENT_SLEEP_USER           = 0x00000008,
};

enum CO_SLEEP_WAKEUP_STATUS
{
    CO_SLEEP_BT_WAKEUP              = 0x0001,
    CO_SLEEP_RTC_WAKEUP             = 0x0002,
    CO_SLEEP_GPIO_WAKEUP            = 0x0004,
    CO_SLEEP_KEYPAD_WAKEUP          = 0x0008,
    CO_SLEEP_AON_TIMER_WAKEUP       = 0x0010,
    CO_SLEEP_AONWDT_WAKEUP          = 0x0020,
    CO_SLEEP_LPCOMP_WAKEUP          = 0x0040,
    CO_SLEEP_FREE_TIMER_WAKEUP      = 0x0080,
};


/**
 **************************************************************************************
 * @brief  This function is used to init sleep module.
 *
 * @return none.
 *************************************************************************************
 */
void co_sleep_init(void);

/**
 **************************************************************************************
 * @brief  This function is used to set/remove a criteria to prevent sleep.
 * 
 * @param  req_module, the requested module, see @enum CO_SLEEP_FLAG_TYPE.
 *
 * @param  set�� true to set a criteria or else remove the criteria
 *
 * @return slept type, see @enum CO_SLEEP_TYPE.
 *************************************************************************************
 */
void co_sleep_prevent_sleep(uint32_t req_module, bool set);

/**
 **************************************************************************************
 * @brief  This function is used to put system into sleep if there is no event need to
 *            be processed, and it would auto choose LIGHT/DEEP sleep mode according by
 *            free time.
 *
 * @return slept type, see @enum CO_SLEEP_TYPE.
 *************************************************************************************
 */
uint8_t co_sleep_enter(void);

/**
 **************************************************************************************
 * @brief  This function is used to put system into hibernate mode. Note that once
 *            system entered hibernation, it can only wake up by GPIO, and software system
 *            would start anew post being awakened.
 *
 * @return none.
 *************************************************************************************
 */
void co_sleep_hibernate(void);



uint32_t co_sleep_get_wakeup_status(void);


uint8_t co_sleep_get_wakeup_gpio(void);


#endif

