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
 * @file    hal_audio.h
 *
 * @brief    -
 *
 *****************************************************************************
*/

#ifndef __HAL_AUDIO_H__
#define __HAL_AUDIO_H__

enum HAL_AUDIO_RECORD_INTERRUPT_TRIGGER_LEVEL
{
    HAL_AUDIO_REC_INT_TRIGGER_LEVEL_END         = 0x01,
    HAL_AUDIO_REC_INT_TRIGGER_LEVEL_HALF        = 0x02,
    HAL_AUDIO_REC_INT_TRIGGER_LEVEL_QUARTER     = 0x04,
    HAL_AUDIO_REC_INT_TRIGGER_LEVEL_3_QUARTER   = 0x08
};

typedef void(*hal_audio_rec_user_irq_t)(uint8_t trigger_level);

typedef struct
{
    uint8_t  *                  mem_addr;
    uint32_t                    mem_size;
    uint8_t                     trigger_level;
    uint8_t                     source_type;
    uint8_t                     samp_rate_type;
    uint8_t                     volume;
    uint8_t                     gain;
    hal_audio_rec_user_irq_t    user_irq;
}hal_audio_rec_cfg_t;

void hal_audio_record_open(hal_audio_rec_cfg_t * cfg);

void hal_audio_record_start(uint8_t enable);

void hal_audio_extend_config(uint8_t inva_clk, uint8_t hpf_bw_ctrl, uint8_t lpf_bypass, uint8_t hpf_bypass);

void hal_audio_record_calib(void);

/**
 **************************************************************************************
 * @brief  This function is used to audio config. 
 *
 * @param  gain:0(800mv),1(400mv),2(140mv~200mv),3(110mv),4(65mv),5(33mv),6(17mv),7(7mv).
 * @param  volume, defalut = 7
 *
 * @return none.
 *************************************************************************************
 */
void audio_config(uint8_t gain, uint8_t volume);

#endif


