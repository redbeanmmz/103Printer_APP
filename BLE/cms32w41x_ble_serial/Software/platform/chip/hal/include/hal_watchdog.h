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
 * @file    hal_watchdog.h
 *
 * @brief    -
 *
 *****************************************************************************
*/

#ifndef __HAL_WATCHDOG_H__
#define __HAL_WATCHDOG_H__

// ticks per Second used by watchdog module.
#define HAL_WD_TICK1S               16384

#define HAL_WD_MS2TICKS(t)          (((t)*HAL_WD_TICK1S)/1000)

/**
**************************************************************************************
* @brief  This function is used to start the watchdog timer.
*
* @param  timeout, a value in 16384 HZ, and it should not larger than 0xFFFFFF.
*
* @return true: success
*          
*         false: either it had been started or the value of timeout is larger than 0xFFFFFF
**************************************************************************************
*/
bool hal_watchdog_open(uint32_t timeout);

/**
**************************************************************************************
* @brief  This function is used to restart the watchdog timer preventing the system 
*            reset from occurring
*
* @param  none
*
* @return true: success
*          
*         false: it is most likely that watchdog has not been started yet.
**************************************************************************************
*/
bool hal_watchdog_reload(void);

/**
**************************************************************************************
* @brief  This function is used to stop the watchdog timer.
*
* @param  none
*
* @return true: success
*          
*         false: it has been protected against switching off.
**************************************************************************************
*/
bool hal_watchdog_close(void);


void hal_watchdog_enable_irq_mode(bool enable);


#endif

