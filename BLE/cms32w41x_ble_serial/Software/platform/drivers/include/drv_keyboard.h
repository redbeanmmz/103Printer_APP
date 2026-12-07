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
 * @file    drv_keyboard.h
 *
 * @brief    -
 *
 *****************************************************************************
*/

#ifndef __DRV_KEYBOARD_H__
#define __DRV_KEYBOARD_H__

#define KEY_OUT_NUM         6
#define KEY_IN_NUM          9

#define KEY_PRESS_VALUE (hal_keyboard_get_in_polarity())
#define KEY_RELEASE_VALUE (!(hal_keyboard_get_in_polarity()))

enum KEYBOARD_OUT
{
	KPIO_OUT_0 = 0x01,
	KPIO_OUT_1 = 0x02,
	KPIO_OUT_2 = 0x04,
	KPIO_OUT_3 = 0x08,
	KPIO_OUT_4 = 0x10,
	KPIO_OUT_5 = 0x20,
};

enum KEYBOARD_IN
{
	KPIO_IN_0 = 0x01,
	KPIO_IN_1 = 0x02,
	KPIO_IN_2 = 0x04,
	KPIO_IN_3 = 0x08,
	KPIO_IN_4 = 0x10,
	KPIO_IN_5 = 0x20,
	KPIO_IN_6 = 0x40,
	KPIO_IN_7 = 0x80,
	KPIO_IN_8 = 0x100,
};

enum KEY_EVENT
{
    KEY_PRESS       = 0x01,
    KEY_RELEASE     = 0x02,
    KEY_LONG_PRESS  = 0x04,
    KEY_ALL_RELEASE = 0x08,
    KEY_EVENT_REVD  = 0xFF,
};


typedef struct
{
    uint16_t                    out_mask;
    uint16_t                    in_mask;
    
    /*how many key values would be output through value_ind callback function.*/
    uint8_t                     num_out_value;

    /*debounce time.*/
    uint8_t                     db_time;

    uint8_t                     in_polarity;

    uint8_t                     out_polarity;
    
    /*each uint16_t type data was contain a out-in pair info,
      low byte was the out number, and high byte was the in number.*/
    void(*value_ind)(uint16_t out_value[]);
}keyboard_cfg_t;

void drv_keyboard_open(keyboard_cfg_t *cfg);

void drv_keyboard_close(void);

#endif

