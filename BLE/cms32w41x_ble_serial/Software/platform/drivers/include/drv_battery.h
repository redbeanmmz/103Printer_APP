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
 * @file    drv_battery.h
 *
 * @brief    -
 *
 *****************************************************************************
*/

#ifndef __DRV_BATTERY_H__
#define __DRV_BATTERY_H__

enum DRV_BATTERY_LEVEL
{
    BATTERY_LEVEL_FULL      = 0,
    BATTERY_LEVEL_MEDIUM    = 1,
    BATTERY_LEVEL_LOW       = 2,
    BATTERY_LEVEL_ULTRALOW  = 3,
};

// Button cell battery level thresholds in mV. 
#define BUTTON_BATTERY_FULL_BOTTOM          2850
#define BUTTON_BATTERY_MEDIUM_BOTTOM        2450
#define BUTTON_BATTERY_LOW_BOTTOM           2200


// Li-cell battery level thresholds in mV.
#define LI_BATTERY_FULL_BOTTOM              3600
#define LI_BATTERY_MEDIUM_BOTTOM            2800
#define LI_BATTERY_LOW_BOTTOM               2400


/**
 **************************************************************************************
 * @brief  This function is used to query the level of the current battery status. 
 *
 * @return  see @enum DRV_BATTERY_LEVEL
 *************************************************************************************
 */
uint8_t drv_battery_get_level(void);

/**
 **************************************************************************************
 * @brief  This function is used to query the actual battery value.
 *
 * @return  XXXX mV of the battery.
 *************************************************************************************
 */
uint32_t drv_battery_get_value(void);


#endif

